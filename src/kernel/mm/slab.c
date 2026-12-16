#include "phys/phys_alloc.h"
#include "virt/virt.h"
#include <dej/slab.h>
#include <dej/size.h>
#include <dej/kernel.h>
#include <dej/lock.h>
#include <dej/bitmap.h>
#include <dej/string.h>
#include <dej/log.h>
#include <hal/recover.h>

static const char mod[] = "Memory";

struct slab_page {
	uint64_t bmp[8];
	uint64_t slabs[504];
};

static struct slab_page * slab[12]; // 8 16 32 64 128 256 x2
static lock_t slab_locks[12];

static_assert(sizeof(struct slab_page) == KiB(4));

void slab_init(void){
	early_pr_info("Creating slab structures");
	for (int i = 0; i < 12; i++){
		auto a = AllocPage();
		if (!a){
			HaRecover(NO_MEMORY);
		}
		slab[i] = phys2virt(a);
		memset(slab[i]->bmp, 0, sizeof(slab[i]->bmp));
	}
	for (int i = 0; i < 12; i++){
		slab_locks[i].held = false;
		slab_locks[i].holding_cpu = -1;
	}
	early_pr_info("Slab good");

}

[[gnu::const]]
size_t slab2siz(int i){
	return 8u << (i % 6);
}
// nerd ahh math
[[gnu::const]]
static inline int size_to_slab_idx(size_t size) {
    if (size <= 8)
        return 0;
    // ceil(log2(size)) - 3 (since 2^3 == 8 is index 0)
    return (64 - __builtin_clzl(size - 1)) - 3;
}


void * allock(size_t size, uint16_t flags){

	if (size > 256){
		// will add warn later
		return nullptr;
	}
	if (flags & ALLOC_ATOMIC){
		early_pr_info("Hey havnt made atomic mode yet");
		return nullptr;
	}

	void * ret = nullptr;
	int i = size_to_slab_idx(size);


	aquire_spinlock(&slab_locks[i]);

	int64_t slot = bitmap_get_next((uint8_t*)slab[i]->bmp, sizeof(slab[i]->slabs) / slab2siz(i), 0);
	if (slot < 0){
		release_spinlock(&slab_locks[i]);
		return ret;
	}
	bitmap_set_bit((uint8_t*)slab[i]->bmp, slot);

	release_spinlock(&slab_locks[i]);

	ret = (uint8_t *)slab[i]->slabs + ((size_t)slot * slab2siz(i));

	return ret;
}


void freek(void * ptr){
	if (!ptr){
		return;
	}

	uint8_t *addr = (uint8_t *)ptr;

		for (int i = 0; i < 12; i++) {
			size_t slot_size = slab2siz(i);
			size_t num_slots = sizeof(slab[i]->slabs) / slot_size;
			uint8_t *base = (uint8_t *)slab[i]->slabs;
			uint8_t *end = base + (num_slots * slot_size);

			if (addr >= base && addr < end) {
				size_t offset = (size_t)(addr - base);

				// Catch unaligned/invalid interior pointers
				if (offset % slot_size != 0) {
					early_pr_info("freek: unaligned pointer %p", ptr);
					return;
				}

				int64_t slot = (int64_t)(offset / slot_size);

				aquire_spinlock(&slab_locks[i]);

				if (!bitmap_get_bit((uint8_t *)slab[i]->bmp, slot)) {
					release_spinlock(&slab_locks[i]);
					early_pr_info("freek: double free at %p (slab %d, slot %lld)", ptr, i, (long long)slot);
					return;
				}

				bitmap_clear_bit((uint8_t *)slab[i]->bmp, slot);

				release_spinlock(&slab_locks[i]);
				return;
			}
		}
}
