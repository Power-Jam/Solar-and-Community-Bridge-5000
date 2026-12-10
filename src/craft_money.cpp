#include "craft_money.h"

#include <cctype>
#include <cstdio>

void craft_format_money(int32_t cents, char *text, size_t size)
{
    const bool negative = cents < 0;
    const uint32_t value = negative ? static_cast<uint32_t>(-cents) : static_cast<uint32_t>(cents);
    const uint32_t rand = value / 100;
    // Thousands apart with a space, as in "R 6 500".
    char whole[16];
    if (rand >= 1000000) {
        snprintf(whole, sizeof(whole), "%lu %03lu %03lu", static_cast<unsigned long>(rand / 1000000),
                 static_cast<unsigned long>(rand / 1000 % 1000), static_cast<unsigned long>(rand % 1000));
    } else if (rand >= 1000) {
        snprintf(whole, sizeof(whole), "%lu %03lu", static_cast<unsigned long>(rand / 1000),
                 static_cast<unsigned long>(rand % 1000));
    } else {
        snprintf(whole, sizeof(whole), "%lu", static_cast<unsigned long>(rand));
    }
    if (value % 100) {
        snprintf(text, size, "%sR %s.%02lu", negative ? "-" : "", whole, static_cast<unsigned long>(value % 100));
    } else {
        snprintf(text, size, "%sR %s", negative ? "-" : "", whole);
    }
}

void craft_format_amount(int32_t cents, char *text, size_t size)
{
    const long rand = static_cast<long>(cents / 100);
    const long rest = static_cast<long>(cents % 100);
    if (rest) {
        snprintf(text, size, "%ld.%02ld", rand, rest < 0 ? -rest : rest);
    } else {
        snprintf(text, size, "%ld", rand);
    }
}

bool craft_parse_money(const char *text, int32_t *cents)
{
    if (!isdigit(static_cast<unsigned char>(*text))) {
        return false;
    }
    long rand = 0;
    while (isdigit(static_cast<unsigned char>(*text))) {
        rand = rand * 10 + (*text++ - '0');
        if (rand > 10000000) {
            return false;
        }
    }
    long fraction = 0;
    if (*text == '.' || *text == ',') {
        ++text;
        for (int digit = 0; digit < 2; ++digit) {
            fraction *= 10;
            if (isdigit(static_cast<unsigned char>(*text))) {
                fraction += *text++ - '0';
            }
        }
    }
    if (*text) {
        return false;
    }
    *cents = static_cast<int32_t>(rand * 100 + fraction);
    return true;
}
