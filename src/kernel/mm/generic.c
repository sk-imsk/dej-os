#include <limine.h>
#include <dej/log.h>
#include <dej/slab.h>
#include "phys/phys_generic.h"
#include "virt/init.h"




static const char mod[] = "Memory";

void early_mm_init(struct limine_memmap_response * m, struct limine_hhdm_response *hhdm, struct limine_executable_address_response *kaddr){

	phys_init(m, hhdm);


	virtual_init(hhdm, kaddr, m);

	slab_init();

	early_strlog(mod, "Memory all good");
	return;
}
