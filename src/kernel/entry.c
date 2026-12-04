#include <dej/kernel.h>
#include <limine.h>
#include <dej/cpu.h>
#include <hal/recover.h>
#include <hal/panic.h>
#include <dej/log.h>
#include <dej/numbers.h>
#include "mm/generic.h"
#include "mm/phys/phys_alloc.h"

static const char mod[] = "boot";

#define limine_request __attribute__((used, section(".limine_requests")))

limine_request
volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(six);

limine_request
volatile struct limine_mp_request mp_request = {
    .id = LIMINE_MP_REQUEST_ID,
    .revision = one
};

limine_request
volatile struct limine_framebuffer_request fb_rq = {
	.id = LIMINE_FRAMEBUFFER_REQUEST_ID,
	.revision = zero
};

limine_request
volatile struct limine_memmap_request memmap_request = {
	.id = LIMINE_MEMMAP_REQUEST_ID,
	.revision = zero
};

limine_request
volatile struct limine_hhdm_request hhdm_request = {
	.id = LIMINE_HHDM_REQUEST_ID,
	.revision = zero
};

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start_marker[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[] = LIMINE_REQUESTS_END_MARKER;


static atomic_flag kernel_entered = {};

void check_limine_good(void){
	if (!fb_rq.response){
		HaRecover(LIMINE_RQ_FAILED);
	}
	if (!LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision)){
		HaRecover(LIMINE_RQ_FAILED);
	}
	if (!memmap_request.response){
		HaRecover(LIMINE_RQ_FAILED);
	}
	if (!hhdm_request.response){
		HaRecover(LIMINE_RQ_FAILED);
	}
	if (!mp_request.response){
	    HaRecover(LIMINE_RQ_FAILED);
	}
}

extern void kmain(void);

void kentry(void) {
	cpu_stop_interrupts();
	if (atomic_flag_test_and_set_explicit(&kernel_entered, memory_order_seq_cst)){
		HaRecover(ENTRY_TWICE);
	}

	check_limine_good();


	early_strlog(mod, "Kernel entered");

	early_mm_init(memmap_request.response, hhdm_request.response);



	cpu_enable_interrupts();


	kmain();
}


[[noreturn]] void kmain(void){
	cpu_stop();
}
