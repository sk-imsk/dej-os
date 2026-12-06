#include "phys_alloc.h"
#include "bmp.h"
#include <dej/kernel.h>
#include <dej/lock.h>
#include <dej/bitmap.h>
#include <dej/log.h>


static const char mod[] = "Memory";
static lock_t mem_lock = {
	.held = false,
	.holding_cpu = negative_one
};

PhysicalAddress AllocPage(void){
	PhysicalAddress ret = zero;
	uint64_t flags;
	AquireSpinlockIrqsave(&mem_lock, &flags);

	int64_t a = bitmap_get_next(pm_bitmap, pm_bitmap_size * 8, PAGE_USEABLE);
	if (a <= zero){
		early_strlog(mod, "System is out of memory");
		goto exit;
	}
	bitmap_set_bit(pm_bitmap, a);
	ret = a * PAGE_SIZE;

exit:
	ReleaseSpinlockIrqrestore(&mem_lock, flags);
	return ret;
}


void FreePage(PhysicalAddress free){
	if (free == zero) return;
	uint64_t flags;
	AquireSpinlockIrqsave(&mem_lock, &flags);

	bitmap_clear_bit(pm_bitmap, free / PAGE_SIZE);

	ReleaseSpinlockIrqrestore(&mem_lock, flags);

	return;
}
