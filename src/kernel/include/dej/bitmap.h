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

// bool is search for a 1 or 0?
static inline int64_t bitmap_get_next(const uint8_t *map, size_t total_bits, bool a) {
    size_t total_bytes = (total_bits + 7) / 8;

    // Skip fully packed bytes (0xFF) when looking for 0,
    // or completely empty bytes (0x00) when looking for 1.
    uint8_t skip_byte_val = a ? 0x00 : 0xFF;

    for (size_t i = 0; i < total_bytes; i++) {
        uint8_t byte = map[i];

        if (byte != skip_byte_val) {
            // If looking for 0, invert bits so 0s become 1s. If looking for 1, use byte as-is.
            uint8_t check_byte = a ? byte : ~byte;
            int bit_offset = __builtin_ctz((unsigned int)check_byte);
            size_t bit_index = (i * 8) + bit_offset;

            if (bit_index < total_bits) {
                return (int64_t)bit_index;
            }
        }
    }

    return -1; // None found
}
