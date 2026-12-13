#include "memory_stats.h"

#include <Arduino.h>
#include <LittleFS.h>
#include <esp_heap_caps.h>
#include <esp_ota_ops.h>

void memory_stats_read(MemoryStats *stats)
{
    // The firmware does not change while it runs, and ESP.getSketchSize() reads the whole
    // image: measure it once.
    static size_t app_used;
    static size_t app_total;
    if (!app_total) {
        app_used = ESP.getSketchSize();
        const esp_partition_t *running = esp_ota_get_running_partition();
        app_total = running ? running->size : 0;
    }

    stats->psram_total = heap_caps_get_total_size(MALLOC_CAP_SPIRAM);
    stats->psram_used = stats->psram_total - heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
    stats->ram_total = heap_caps_get_total_size(MALLOC_CAP_INTERNAL);
    stats->ram_used = stats->ram_total - heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
    stats->app_used = app_used;
    stats->app_total = app_total;
    // Zero when the pictures partition is not mounted (nothing uploaded yet).
    stats->files_total = LittleFS.totalBytes();
    stats->files_used = stats->files_total ? LittleFS.usedBytes() : 0;
}
