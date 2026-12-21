#include <limine.h>
#include <dej/log.h>
#include <dej/cpu.h>
#include <hal/quit.h>
#include <dej/kernel.h>
#include <hal/recover.h>
#include "mm/generic.h"
#include <dej/numbers.h>
#include <hal/init.h>
#include <dej/slab.h>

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

limine_request
volatile struct limine_executable_address_request exec_request = {
	.id = LIMINE_EXECUTABLE_ADDRESS_REQUEST_ID,
	.revision = zero,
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
}

extern void kmain(void);

void kentry(void) {
	cpu_stop_interrupts();
	if (atomic_flag_test_and_set_explicit(&kernel_entered, memory_order_seq_cst)){
		HaRecover(ENTRY_TWICE);
	}

	check_limine_good();

	early_pr_info("Kernel entered");
	HaCpuSpinup(true); // true because we r bsp
	early_mm_init(memmap_request.response, hhdm_request.response, exec_request.response);



	cpu_enable_interrupts();



	kmain();
}

static uint32_t fb_channel(uint8_t value, uint8_t mask_size, uint8_t mask_shift) {
    uint64_t max = ((uint64_t)1 << mask_size) - 1;
    return (uint32_t)((value * max / 255) << mask_shift);
}

// Build a pixel from 8-bit red, green and blue values following the channel
// layout of the framebuffer.
static uint32_t fb_pixel(struct limine_framebuffer *fb, uint8_t red, uint8_t green, uint8_t blue) {
    return fb_channel(red, fb->red_mask_size, fb->red_mask_shift)
         | fb_channel(green, fb->green_mask_size, fb->green_mask_shift)
         | fb_channel(blue, fb->blue_mask_size, fb->blue_mask_shift);
}

// Print a nice pattern to a framebuffer as an example.
static void fb_pattern(struct limine_framebuffer *fb) {
    volatile uint32_t *fb_ptr = fb->address;
    for (size_t y = 0; y < fb->height; y++) {
        for (size_t x = 0; x < fb->width; x++) {
            uint8_t nX = x * 255 / fb->width;
            uint8_t nY = y * 255 / fb->height;
            fb_ptr[y * (fb->pitch / 4) + x] = fb_pixel(fb, nX, nX, nY);
        }
    }
}


[[noreturn]] void kmain(void){
	fb_pattern(fb_rq.response->framebuffers[0]);


#include <dej/log.h>
	log_warn("Yo bro not working");

	cpu_stop();
}
