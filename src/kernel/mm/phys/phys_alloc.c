#include "phys_alloc.h"
#include "bmp.h"
#include <dej/kernel.h>
#include <dej/lock.h>
#include <dej/bitmap.h>
#include <dej/log.h>
#include <hal/quit.h>

static const char mod[] = "Memory";
static bool handedoutnull = false;
static lock_t mem_lock = {
	.held = false,
	.holding_cpu = negative_one
};

PhysicalAddress AllocPage(void){
_start:
	PhysicalAddress ret = zero;
	uint64_t flags;
	AquireSpinlockIrqsave(&mem_lock, &flags);

	int64_t a = bitmap_get_next(pm_bitmap, pm_bitmap_size * 8, PAGE_USEABLE);
	if (a < zero){
		log_crit(mod, "System is out of memory");	// but lowk this is not the spot to handle errors
		goto exit;
	}
	if (unlikely(a == 0)) {
		if (handedoutnull){
			HaQuit("Memory allocator is cooked ", 0);
		} else {
			handedoutnull = true;
			bitmap_set_bit(pm_bitmap, 0);
			ReleaseSpinlockIrqrestore(&mem_lock, flags);
			goto _start;
		}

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
