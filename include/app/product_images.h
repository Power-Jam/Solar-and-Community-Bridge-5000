#pragma once

#include <lvgl.h>

#include <stddef.h>
#include <stdint.h>

// The craft shop's product photos, from the shop's web server (GET /api/products/<id>/image).
// The API task downloads each product's JPEG once, in the background while no other request is
// waiting, and decodes it straight to the two sizes the shop page shows: the card photo and the
// popup photo, both cropped to fill their frame. They stay in PSRAM until the device restarts, so a
// photo changed on the server shows after a restart.

constexpr int32_t ProductCardPhotoWidth = 77;
constexpr int32_t ProductCardPhotoHeight = 96;
constexpr int32_t ProductPopupPhotoWidth = 108;
constexpr int32_t ProductPopupPhotoHeight = 133;

// --- API task ---

/** Download this product's photo from path (on the server) unless it is already there. A photo
 * that failed is tried again. */
void product_images_want(int32_t product_id, const char *path);
/** Whether photos are waiting to be downloaded. */
bool product_images_waiting();
/** How many photos are known (total) and how many of them are settled: downloaded, or given up. */
void product_images_progress(size_t *settled, size_t *total);
/** The next photo to download: false when none is waiting. */
bool product_images_next(int32_t *product_id, char *path, size_t path_size);
/** Decode a downloaded JPEG into the card and popup photos. */
void product_images_store(int32_t product_id, const uint8_t *jpeg, size_t size);
/** The download failed; try_again: it is tried again (up to three times). */
void product_images_failed(int32_t product_id, bool try_again);

// --- LVGL task ---

/** The product's card or popup photo, or nullptr while it has not loaded (or there is none). */
const lv_image_dsc_t *product_image(int32_t product_id, bool card);
/** Changes every time a photo is ready, so screens know when to ask product_image() again. */
uint32_t product_images_version();
