#include <limine.h>
#include "phys/phys_generic.h"

void early_mm_init(struct limine_memmap_response * m, struct limine_hhdm_response *hhdm){

	phys_init(m, hhdm);
}
