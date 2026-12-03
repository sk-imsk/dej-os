#include "phys_alloc.h"
#include "bmp.h"
#include <dej/kernel.h>
#include <dej/lock.h>
#include <dej/bitmap.h>
#include <dej/log.h>


static const char mod[] = "Memory";
static lock_t mem_lock = {
	.held = false,
	.holding_cpu = -1
};

PhysicalAddress AllocPage(void){
	PhysicalAddress ret = 0;
	uint64_t flags;
	AquireSpinlockIrqsave(&mem_lock, &flags);

	int64_t a = bitmap_get_next(pm_bitmap, pm_bitmap_size, PAGE_USEABLE);
	if (a < 0){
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
	if (free == 0) return;
	uint64_t flags;
	AquireSpinlockIrqsave(&mem_lock, &flags);

	bitmap_clear_bit(pm_bitmap, free / PAGE_SIZE);

	ReleaseSpinlockIrqrestore(&mem_lock, flags);

	return;
}
