#include <limine.h>
#include <dej/log.h>
#include <dej/cpu.h>
#include <hal/quit.h>
#include <dej/kernel.h>
#include <hal/recover.h>
#include "mm/generic.h"
#include <hal/init.h>
#include <dej/slab.h>

static const char mod[] = "boot";

#define limine_request __attribute__((used, section(".limine_requests")))

limine_request
volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(6);

limine_request
volatile struct limine_mp_request mp_request = {
    .id = LIMINE_MP_REQUEST_ID,
    .revision = 1
};

limine_request
volatile struct limine_framebuffer_request fb_rq = {
	.id = LIMINE_FRAMEBUFFER_REQUEST_ID,
	.revision = 0
};

limine_request
volatile struct limine_memmap_request memmap_request = {
	.id = LIMINE_MEMMAP_REQUEST_ID,
	.revision = 0
};

limine_request
volatile struct limine_hhdm_request hhdm_request = {
	.id = LIMINE_HHDM_REQUEST_ID,
	.revision = 0
};

limine_request
volatile struct limine_executable_address_request exec_request = {
	.id = LIMINE_EXECUTABLE_ADDRESS_REQUEST_ID,
	.revision = 0,
};

limine_request
volatile struct limine_module_request mod_request = {
	.id = LIMINE_MODULE_REQUEST_ID,
	.revision = 0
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
	if (!exec_request.response){
		HaRecover(LIMINE_RQ_FAILED);
	}
	if (!mod_request.response){
		HaRecover(LIMINE_RQ_FAILED);
	}
}

extern void init(struct limine_module_response *re_response, struct limine_memmap_response * m, struct limine_framebuffer_response * fb);
extern void kmain(void);

void kentry(void) {
	cpu_stop_interrupts();
	if (atomic_flag_test_and_set_explicit(&kernel_entered, memory_order_seq_cst)){
		HaRecover(ENTRY_TWICE);
	}

	check_limine_good();
	init(mod_request.response, memmap_request.response, fb_rq.response);		// DO NOT TOUCH
	early_pr_info("Kernel entered");
	HaCpuSpinup(true); // true because we r bsp
	early_mm_init(memmap_request.response, hhdm_request.response, exec_request.response);
	/*
	 * We will use framebuffer 0 because like the user isnt here to choose
	 * So choose for them lol
	 */
	if (fb_rq.response->framebuffer_count == 0){
		HaRecover(NO_IO);	// bc we need a framebuffer
	}
	HaPrintLoadingScreen(fb_rq.response->framebuffers[0]);




	cpu_enable_interrupts();



	kmain();
}


[[noreturn]] void kmain(void){



	cpu_stop();
}
