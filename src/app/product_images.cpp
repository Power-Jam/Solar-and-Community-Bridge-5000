#include "product_images.h"

#include "api_service.h"

#include <Arduino.h>
#include <JPEGDEC.h>
#include <esp_heap_caps.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

#include <algorithm>
#include <cstring>
#include <new>

namespace
{
constexpr size_t PathSize = 96;
constexpr int MaxDecodedPixels = 1024 * 1024;  // 2 MB of PSRAM while one photo is decoded
constexpr uint8_t MaxAttempts = 3;              // per load from the server

struct Entry {
    int32_t id;
    char path[PathSize];
    bool waiting;   // to be downloaded
    uint8_t attempts;
    bool ready;     // card and popup can be drawn
    uint16_t *pixels;  // card then popup, never freed once ready
    lv_image_dsc_t card;
    lv_image_dsc_t popup;
};

Entry *entries = nullptr;  // ApiMaxProducts of them, in PSRAM
size_t entry_count = 0;
volatile uint32_t version = 0;

// Made on first use, by whichever task comes first (a function's static is set up only once).
SemaphoreHandle_t mutex()
{
    static SemaphoreHandle_t lock = xSemaphoreCreateMutex();
    return lock;
}

class Locked
{
public:
    Locked() { xSemaphoreTake(mutex(), portMAX_DELAY); }
    ~Locked() { xSemaphoreGive(mutex()); }
};

Entry *find(int32_t id)
{
    for (size_t i = 0; i < entry_count; ++i) {
        if (entries[i].id == id) {
            return &entries[i];
        }
    }
    return nullptr;
}

// --- Decoding ---

struct Decoded {
    uint16_t *pixels;
    int width;
    int height;
};

int draw_block(JPEGDRAW *block)
{
    auto *image = static_cast<Decoded *>(block->pUser);
    if (block->x < 0 || block->y < 0 || block->x >= image->width || block->y >= image->height) {
        return 1;
    }
    const int width = std::min(block->iWidthUsed, image->width - block->x);
    for (int row = 0; row < block->iHeight && block->y + row < image->height; ++row) {
        memcpy(image->pixels + (block->y + row) * image->width + block->x, block->pPixels + row * block->iWidth,
               static_cast<size_t>(width) * sizeof(uint16_t));
    }
    return 1;
}

// JPEGDEC's ~18 KB of buffers, in PSRAM: only the API task decodes.
JPEGDEC *decoder()
{
    static JPEGDEC *jpeg = nullptr;
    if (!jpeg) {
        void *memory = heap_caps_malloc(sizeof(JPEGDEC), MALLOC_CAP_SPIRAM);
        jpeg = memory ? new (memory) JPEGDEC : nullptr;
    }
    return jpeg;
}

// The photo, scaled to fill width x height with the middle kept (what sticks out is cut off);
// every new pixel is the average of the old pixels it covers.
void cover(const Decoded &source, uint16_t *out, int width, int height)
{
    // The part of the source with the frame's proportions.
    int crop_width = source.width;
    int crop_height = source.width * height / width;
    if (crop_height > source.height) {
        crop_height = source.height;
        crop_width = source.height * width / height;
    }
    const int left = (source.width - crop_width) / 2;
    const int top = (source.height - crop_height) / 2;
    for (int y = 0; y < height; ++y) {
        const int y0 = top + y * crop_height / height;
        const int y1 = std::max(y0 + 1, top + (y + 1) * crop_height / height);
        for (int x = 0; x < width; ++x) {
            const int x0 = left + x * crop_width / width;
            const int x1 = std::max(x0 + 1, left + (x + 1) * crop_width / width);
            uint32_t red = 0, green = 0, blue = 0, count = 0;
            for (int sy = y0; sy < y1; ++sy) {
                const uint16_t *row = source.pixels + sy * source.width;
                for (int sx = x0; sx < x1; ++sx) {
                    const uint16_t pixel = row[sx];
                    red += pixel >> 11;
                    green += (pixel >> 5) & 0x3F;
                    blue += pixel & 0x1F;
                    ++count;
                }
            }
            out[y * width + x] = static_cast<uint16_t>(((red / count) << 11) | ((green / count) << 5) | (blue / count));
        }
    }
}

void describe(lv_image_dsc_t &image, const uint16_t *pixels, int width, int height)
{
    image = lv_image_dsc_t{};
    image.header.magic = LV_IMAGE_HEADER_MAGIC;
    image.header.cf = LV_COLOR_FORMAT_RGB565;
    image.header.w = static_cast<uint32_t>(width);
    image.header.h = static_cast<uint32_t>(height);
    image.header.stride = static_cast<uint32_t>(width * sizeof(uint16_t));
    image.data_size = static_cast<uint32_t>(width * height * sizeof(uint16_t));
    image.data = reinterpret_cast<const uint8_t *>(pixels);
}

// The card and popup photos, one after the other in a new buffer; nullptr if it could not be done.
uint16_t *decode(const uint8_t *jpeg_data, size_t size, int32_t id)
{
    const uint32_t started = millis();
    JPEGDEC *jpeg = decoder();
    if (!jpeg || !jpeg->openRAM(const_cast<uint8_t *>(jpeg_data), static_cast<int>(size), draw_block)) {
        api_warn("Photo of product %ld: not a JPEG", static_cast<long>(id));
        return nullptr;
    }
    if (jpeg->getJPEGType() != JPEG_MODE_BASELINE) {
        api_warn("Photo of product %ld: progressive JPEG, not supported", static_cast<long>(id));
        jpeg->close();
        return nullptr;
    }
    // As small as JPEGDEC can decode it (1/2, 1/4 or 1/8) while still at least the popup's size.
    int scale = 0;
    while (scale < 3 && (jpeg->getWidth() >> (scale + 1)) >= ProductPopupPhotoWidth &&
           (jpeg->getHeight() >> (scale + 1)) >= ProductPopupPhotoHeight) {
        ++scale;
    }
    const int divisor = 1 << scale;
    Decoded image{nullptr, (jpeg->getWidth() + divisor - 1) / divisor, (jpeg->getHeight() + divisor - 1) / divisor};
    if (image.width <= 0 || image.height <= 0 || image.width * image.height > MaxDecodedPixels) {
        api_warn("Photo of product %ld: %dx%d is too large", static_cast<long>(id), jpeg->getWidth(), jpeg->getHeight());
        jpeg->close();
        return nullptr;
    }
    image.pixels = static_cast<uint16_t *>(
        heap_caps_calloc(static_cast<size_t>(image.width) * image.height, sizeof(uint16_t), MALLOC_CAP_SPIRAM));
    bool ok = image.pixels != nullptr;
    if (ok) {
        const int scales[] = {0, JPEG_SCALE_HALF, JPEG_SCALE_QUARTER, JPEG_SCALE_EIGHTH};
        jpeg->setUserPointer(&image);
        jpeg->setPixelType(RGB565_LITTLE_ENDIAN);
        ok = jpeg->decode(0, 0, scales[scale]) != 0;
    }
    jpeg->close();

    constexpr size_t CardPixels = ProductCardPhotoWidth * ProductCardPhotoHeight;
    constexpr size_t PopupPixels = ProductPopupPhotoWidth * ProductPopupPhotoHeight;
    auto *photos = ok ? static_cast<uint16_t *>(
                            heap_caps_malloc((CardPixels + PopupPixels) * sizeof(uint16_t), MALLOC_CAP_SPIRAM))
                      : nullptr;
    if (photos) {
        cover(image, photos, ProductCardPhotoWidth, ProductCardPhotoHeight);
        cover(image, photos + CardPixels, ProductPopupPhotoWidth, ProductPopupPhotoHeight);
        api_log("Photo of product %ld: %dx%d, decoded at 1/%d in %u ms", static_cast<long>(id), jpeg->getWidth(),
                jpeg->getHeight(), divisor, static_cast<unsigned>(millis() - started));
    } else {
        api_error("Photo of product %ld: decoding failed", static_cast<long>(id));
    }
    heap_caps_free(image.pixels);
    return photos;
}
}

void product_images_want(int32_t product_id, const char *path)
{
    if (!path || !*path) {
        return;
    }
    Locked locked;
    if (!entries) {
        entries = static_cast<Entry *>(heap_caps_calloc(ApiMaxProducts, sizeof(Entry), MALLOC_CAP_SPIRAM));
        if (!entries) {
            return;
        }
    }
    Entry *entry = find(product_id);
    if (!entry) {
        if (entry_count == ApiMaxProducts) {
            return;
        }
        entry = &entries[entry_count++];
        entry->id = product_id;
        strlcpy(entry->path, path, sizeof(entry->path));
    }
    if (!entry->ready) {
        // A photo that failed gets new tries with every load from the server.
        strlcpy(entry->path, path, sizeof(entry->path));
        entry->waiting = true;
        entry->attempts = 0;
    }
}

bool product_images_waiting()
{
    int32_t id;
    char path[1];
    return product_images_next(&id, path, sizeof(path));
}

void product_images_progress(size_t *settled, size_t *total)
{
    Locked locked;
    size_t done = 0;
    for (size_t i = 0; i < entry_count; ++i) {
        done += entries[i].waiting ? 0 : 1;
    }
    *settled = done;
    *total = entry_count;
}

bool product_images_next(int32_t *product_id, char *path, size_t path_size)
{
    Locked locked;
    for (size_t i = 0; i < entry_count; ++i) {
        if (entries[i].waiting) {
            *product_id = entries[i].id;
            strlcpy(path, entries[i].path, path_size);
            return true;
        }
    }
    return false;
}

void product_images_failed(int32_t product_id, bool try_again)
{
    Locked locked;
    Entry *entry = find(product_id);
    if (entry && !entry->ready) {
        entry->waiting = try_again && ++entry->attempts < MaxAttempts;
        if (!try_again) {
            api_warn("Photo of product %ld: none on the server", static_cast<long>(product_id));
        } else if (entry->waiting) {
            api_warn("Photo of product %ld: download failed, will try again", static_cast<long>(product_id));
        } else {
            api_error("Photo of product %ld: gave up after %u tries", static_cast<long>(product_id),
                      static_cast<unsigned>(MaxAttempts));
        }
    }
}

void product_images_store(int32_t product_id, const uint8_t *jpeg, size_t size)
{
    uint16_t *photos = decode(jpeg, size, product_id);
    Locked locked;
    Entry *entry = find(product_id);
    if (!entry || entry->ready) {
        heap_caps_free(photos);
        return;
    }
    if (!photos) {
        entry->waiting = false;  // decoding it again would not help
        return;
    }
    entry->pixels = photos;
    describe(entry->card, photos, ProductCardPhotoWidth, ProductCardPhotoHeight);
    describe(entry->popup, photos + ProductCardPhotoWidth * ProductCardPhotoHeight, ProductPopupPhotoWidth,
             ProductPopupPhotoHeight);
    entry->waiting = false;
    entry->ready = true;
    ++version;
    size_t ready = 0;
    for (size_t i = 0; i < entry_count; ++i) {
        ready += entries[i].ready ? 1 : 0;
    }
    api_log("Photos ready: %u of %u", static_cast<unsigned>(ready), static_cast<unsigned>(entry_count));
}

const lv_image_dsc_t *product_image(int32_t product_id, bool card)
{
    Locked locked;
    const Entry *entry = entries ? find(product_id) : nullptr;
    if (!entry || !entry->ready) {
        return nullptr;
    }
    return card ? &entry->card : &entry->popup;
}

uint32_t product_images_version()
{
    return version;
}
