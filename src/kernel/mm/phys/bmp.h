#pragma once
#include <stdint.h>
#include <dej/numbers.h>
#include <dej/size.h>

extern uint8_t * pm_bitmap;
extern uint64_t pm_bitmap_size;

#define PAGE_NOUSE one
#define PAGE_USEABLE zero
#define PAGE_SIZE KiB(4)
