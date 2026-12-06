/*
 * hal/mm/init.c
 * init stuff or sum
 */
#include <hal/mm.h>

uint64_t hhdm_offset; // for arch/x86/hal/memory.c


void HaMemoryInit(struct limine_hhdm_response *hhdm){
	hhdm_offset = hhdm->offset;
	return;
}
