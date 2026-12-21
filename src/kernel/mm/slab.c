#include "phys/phys_alloc.h"
#include "virt/virt.h"
#include <dej/slab.h>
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

enum {
	SLAB_MIN_SHIFT   = 3, // 8 bytes
	SLAB_MAX_SHIFT   = 8, // 256 bytes
	SLAB_COUNT       = SLAB_MAX_SHIFT - SLAB_MIN_SHIFT + 1, // 6 classes
	SLAB_MAX_SIZE    = 1u << SLAB_MAX_SHIFT,
	SLAB_BMP_WORDS   = 8,
	SLAB_SLOTS_WORDS = (KiB(4) / sizeof(uint64_t)) - SLAB_BMP_WORDS, // 504
};

struct slab_page {
	uint64_t bmp[SLAB_BMP_WORDS];
	uint64_t slabs[SLAB_SLOTS_WORDS];
};

static_assert(sizeof(struct slab_page) == KiB(4));

static struct slab_page *slab[SLAB_COUNT];
static lock_t slab_locks[SLAB_COUNT];

[[gnu::const]]
static inline size_t slab_slot_size(int idx) {
	return (size_t)1u << (SLAB_MIN_SHIFT + idx);
}

[[gnu::const]]
static inline size_t slab_slot_count(int idx) {
	return sizeof(((struct slab_page *)0)->slabs) / slab_slot_size(idx);
}

static inline uint8_t *slab_slot_ptr(struct slab_page *page, size_t slot_size, size_t slot) {
	return (uint8_t *)page->slabs + (slot * slot_size);
}

// Returns ceil(log2(size)) - 3 for size > 8 (8 -> 0, 16 -> 1, ..., 256 -> 5).
[[gnu::const]]
static inline int size_to_slab_idx(size_t size) {
	if (size <= (1u << SLAB_MIN_SHIFT)) {
		return 0;
	}
	return (64 - __builtin_clzl(size - 1)) - SLAB_MIN_SHIFT;
}

void slab_init(void) {
	early_pr_info("Creating slab structures");
	for (int i = 0; i < SLAB_COUNT; i++) {
		auto a = AllocPage();
		if (!a) {
			HaRecover(NO_MEMORY);
		}
		slab[i] = phys2virt(a);
		memset(slab[i]->bmp, 0, sizeof(slab[i]->bmp));
		slab_locks[i].held = false;
		slab_locks[i].holding_cpu = -1;
	}
	early_pr_info("Slab good");
}

void * allock(size_t size, uint16_t flags){
	if (size == 0){
		return nullptr;
	}

	if (size > SLAB_MAX_SIZE){
		// will add warn later
		return nullptr;
	}
	if (flags & ALLOC_ATOMIC){
		// will add warn later
		return nullptr;
	}

	void * ret = nullptr;
	int idx = size_to_slab_idx(size);
	size_t slot_size = slab_slot_size(idx);
	size_t num_slots = slab_slot_count(idx);

	aquire_spinlock(&slab_locks[idx]);

	int64_t slot = bitmap_get_next((uint8_t*)slab[idx]->bmp, num_slots, 0);
	if (slot < 0){
		release_spinlock(&slab_locks[idx]);
		return ret;
	}
	bitmap_set_bit((uint8_t*)slab[idx]->bmp, slot);

	release_spinlock(&slab_locks[idx]);



	return slab_slot_ptr(slab[idx], slot_size, (size_t)slot);
}


void freek(void *ptr) {
	if (!ptr) {
		return;
	}

	uint8_t *addr = (uint8_t *)ptr;

	for (int i = 0; i < SLAB_COUNT; i++) {
		size_t slot_size = slab_slot_size(i);
		size_t num_slots = slab_slot_count(i);
		uint8_t *base = (uint8_t *)slab[i]->slabs;
		uint8_t *end = base + (num_slots * slot_size);

		if (addr >= base && addr < end) {
			size_t offset = (size_t)(addr - base);

			if (offset % slot_size != 0) {
				early_pr_info("freek: unaligned pointer %p", ptr);
				return;
			}

			size_t slot = offset / slot_size;

			aquire_spinlock(&slab_locks[i]);

			if (!bitmap_get_bit((uint8_t *)slab[i]->bmp, slot)) {
				release_spinlock(&slab_locks[i]);
				early_pr_info("freek: double free at %p (slab %d, slot %llu)",
				              ptr, i, (unsigned long long)slot);
				return;
			}

			bitmap_clear_bit((uint8_t *)slab[i]->bmp, slot);
			release_spinlock(&slab_locks[i]);
			return;
		}
	}

	early_fstrlog(mod, "freek: pointer %p outside slab ranges", ptr);
}
