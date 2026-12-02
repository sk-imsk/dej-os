#include <dej/numbers.h>
#include <dej/log.h>
#include <dej/errno.h>
#include <dej/kernel.h>
#include <hal/recover.h>
#include <dej/size.h>
#include <dej/string.h>
#include <dej/bitmap.h>
#include "phys_generic.h"

#define PAGE_SIZE KiB(4)
#define PAGE_NOUSE one
#define PAGE_USEABLE zero
typedef uint64_t RawMemoryHandle;


static const char mod[] = "Memory";

static uint8_t * pm_bitmap = nullptr ;
static uint64_t pm_bitmap_size  = zero;



// size is in bits not bytes bro
static size_t GetBitmapSize(struct limine_memmap_response *m){
	uint64_t t = 0;

	for (uint64_t i = zero; i < m->entry_count; i++){
		struct limine_memmap_entry *e = m->entries[i];
		if (e->type == LIMINE_MEMMAP_EXECUTABLE_AND_MODULES ||
			e->type == LIMINE_MEMMAP_USABLE ||
			e->type == LIMINE_MEMMAP_BOOTLOADER_RECLAIMABLE){
				if (e->base + e->length > t){
					t = e->base + e->length;
				}
			}
	}

	return align_up(t / PAGE_SIZE, 8);
}

static RawMemoryHandle AllocateBitmapMemory(struct limine_memmap_response *m, size_t s) {
	size_t needed_size = s / 8;
	RawMemoryHandle ret = 0;

	for (uint64_t i = zero; i < m->entry_count; i++) {
		struct limine_memmap_entry *e = m->entries[i];

		if (e->type == LIMINE_MEMMAP_USABLE && e->length >= needed_size) {
			ret = e->base;
			// make it so bros cant use it any more
			e->base += needed_size;
			e->length -= needed_size;
			break;
		}
	}

	if (ret == 0){
		early_fstrlog(mod, "No available contigious memory block that the memory bitmap size %u can be allocated to", needed_size);
		HaRecover(NO_MEMORY);
	}
	return ret;
}

static void FillBitmap(uint64_t size, struct limine_memmap_response *m){
	if (size == 0){
		HaRecover(zero);
	}

	for (uint64_t i = 0; i < m->entry_count; i++){
		struct limine_memmap_entry *e = m->entries[i];

		switch (e->type){
			case LIMINE_MEMMAP_BAD_MEMORY: {
				early_fstrlog(mod, "Bad memory at 0x%x-0x%x", e->base, e->base + e->length);
			}
			case LIMINE_MEMMAP_USABLE: {
				for (uint64_t off = 0; off < e->length; off += KiB(4)){
					RawMemoryHandle addr = e->base + off;
					uint64_t page_index = addr / KiB(4);

					bitmap_clear_bit(pm_bitmap, page_index);
				}
			}
		}
	}

	bitmap_set_bit(pm_bitmap, 0);
}

static void GenerateBitmap(struct limine_memmap_response *m, struct limine_hhdm_response *hhdm){

	size_t bitmp_size = GetBitmapSize(m);

	RawMemoryHandle bitmap_loc = AllocateBitmapMemory(m, bitmp_size);
	pm_bitmap_size = bitmp_size / 8;		// to convert to byte
	pm_bitmap = (void *)(bitmap_loc + hhdm->offset);

	clear_bitmap(pm_bitmap, pm_bitmap_size, true);

	FillBitmap(pm_bitmap_size, m);

	return;
}


void phys_init(struct limine_memmap_response *m, struct limine_hhdm_response *hhdm){

	GenerateBitmap(m, hhdm);

	early_strlog(mod, "Created memory structures");



	return;
}
