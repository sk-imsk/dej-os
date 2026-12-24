#include <dej/numbers.h>
#include <dej/log.h>
#include <dej/errno.h>
#include <dej/kernel.h>
#include <hal/recover.h>
#include <dej/size.h>
#include <dej/string.h>
#include <dej/bitmap.h>
#include "phys_generic.h"
#include "bmp.h"
#include <dej/taint.h>
#include <dej/log.h>
typedef uint64_t RawMemoryHandle;


static const char mod[] = "Memory";

uint8_t * pm_bitmap = nullptr ;
uint64_t pm_bitmap_size  = zero; // in bytes



// size is in bits not bytes bro
static size_t GetBitmapSize(struct limine_memmap_response *m){
	uint64_t t = zero;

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

	return align_up(t / PAGE_SIZE, eight);
}

static RawMemoryHandle AllocateBitmapMemory(struct limine_memmap_response *m, size_t s) {
	size_t needed_size = align_up(s / 8, KiB(4));
	RawMemoryHandle ret = zero;

	for (uint64_t i = zero; i < m->entry_count; i++) {
		struct limine_memmap_entry *e = m->entries[i];

		if (e->type == LIMINE_MEMMAP_USABLE && e->length >= needed_size) {
			ret = e->base;
			break;
		}
	}

	if (ret == zero){
		early_fstrlog(mod, "No available contigious memory block that the memory bitmap size %zu can be allocated to", needed_size);
		HaRecover(NO_MEMORY);
	}
	return ret;
}

static void FillBitmap(uint64_t size, struct limine_memmap_response *m, RawMemoryHandle bitmap_loc){
	if (size == zero){
		HaRecover(zero);
	}

	for (uint64_t i = zero; i < m->entry_count; i++){
		struct limine_memmap_entry *e = m->entries[i];

		switch (e->type){
			case LIMINE_MEMMAP_BAD_MEMORY: {
				early_fstrlog(mod, "Bad memory at %lx-%lx", e->base, e->base + e->length);
				break;
			}
			case LIMINE_MEMMAP_USABLE: {
				for (uint64_t off = zero; off < e->length; off += KiB(four)){
					RawMemoryHandle addr = e->base + off;
					uint64_t page_index = addr / KiB(four);

					bitmap_clear_bit(pm_bitmap, page_index);
				}
				break;
			}
		}
        }

	size_t aligned_bitmap_bytes = align_up(size, KiB(4));
	for (uint64_t off = 0; off < aligned_bitmap_bytes; off += KiB(4)) {
		uint64_t page_index = (bitmap_loc + off) / KiB(4);
		bitmap_set_bit(pm_bitmap, page_index);
	}
}

static void GenerateBitmap(struct limine_memmap_response *m, struct limine_hhdm_response *hhdm){

	size_t bitmp_size = GetBitmapSize(m);

	RawMemoryHandle bitmap_loc = AllocateBitmapMemory(m, bitmp_size);
	pm_bitmap_size = bitmp_size / eight;		// to convert to byte
	pm_bitmap = (void *)(bitmap_loc + hhdm->offset);

	clear_bitmap(pm_bitmap, pm_bitmap_size, true);

	FillBitmap(pm_bitmap_size, m, bitmap_loc);

	early_pr_info("Bitmap location is %lx-%lx", bitmap_loc, bitmap_loc + pm_bitmap_size);
	return;
}



static uint64_t CountInstalledRamBytes(struct limine_memmap_response *m) {
	uint64_t total = zero;

	for (uint64_t i = zero; i < m->entry_count; i++) {
		struct limine_memmap_entry *e = m->entries[i];

		switch (e->type) {
			case LIMINE_MEMMAP_USABLE:
			case LIMINE_MEMMAP_BOOTLOADER_RECLAIMABLE:
			case LIMINE_MEMMAP_EXECUTABLE_AND_MODULES:
			case LIMINE_MEMMAP_ACPI_RECLAIMABLE:
				total += e->length;
				break;
			default:
				break;
		}
	}

	return total;
}

void phys_init(struct limine_memmap_response *m, struct limine_hhdm_response *hhdm){

	uint64_t total_ram = CountInstalledRamBytes(m);
	if (total_ram < MB(3508)){
		SetKernelTaint(TAINT_UNSUPPORTED_HW, "Machine has less than 4 GB of ram");
		early_pr_info("Machine has %lu MB of ram less than required 4 GB", total_ram / (1000 * 1000));
	}

	GenerateBitmap(m, hhdm);

	early_strlog(mod, "Created memory structures");



	return;
}
