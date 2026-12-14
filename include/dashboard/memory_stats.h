#ifndef MEMORY_STATS_H
#define MEMORY_STATS_H

#include <stddef.h>

// How full the memories are, in bytes. Shown on the device dashboard and sent over LoRa
// (FPort 50). A total of 0 means that memory is not there (no PSRAM, pictures not mounted).
struct MemoryStats {
    size_t psram_used;
    size_t psram_total;
    size_t ram_used;   // internal RAM
    size_t ram_total;
    size_t app_used;   // the running firmware in its flash partition
    size_t app_total;
    size_t files_used; // the LittleFS partition with the pictures
    size_t files_total;
};

// Safe from any task.
void memory_stats_read(MemoryStats *stats);

#endif
