#pragma once

#include <stddef.h>
#include <stdint.h>

// Money in the craft shop: Rand with up to two decimals ("581.50"), kept in cents.

/** "R 1 200" or "R 581.50". */
void craft_format_money(int32_t cents, char *text, size_t size);
/** "581.50" or "1200", for a form field. */
void craft_format_amount(int32_t cents, char *text, size_t size);
/** Parse "581.50", "581,5" or "581" to cents; false if it is not an amount of 0 or more. */
bool craft_parse_money(const char *text, int32_t *cents);
