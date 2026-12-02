#pragma  once
#include <dej/kernel.h>
#include <dej/string.h>
/*
 * bitmap.h
 * Functions for bitmaps and stuff
 *
 */


// size in byes
// n means if you want it filled with 1 or 0
static inline void clear_bitmap(uint8_t * bitmap, size_t size, bool n){
    if (n){
        memset(bitmap, 0xff, size);
    } else {
        memset(bitmap, 0, size);
    }
}


static inline void bitmap_set_bit(uint8_t *map, size_t n) {
    map[n / 8] |= (1U << (n % 8));
}

static inline void bitmap_clear_bit(uint8_t *map, size_t n) {
    map[n / 8] &= ~(1U << (n % 8));
}


static inline void bitmap_toggle_bit(uint8_t *map, size_t n) {
    map[n / 8] ^= (1U << (n % 8));
}


static inline bool bitmap_get_bit(const uint8_t *map, size_t n) {
    return (map[n / 8] >> (n % 8)) & 1U;
}
