#include <limine.h>
#include <dej/kernel.h>
#include <dej/log.h>
#include <dej/string.h>
#include <dej/size.h>
#include <hal/mm.h>
#include <hal/recover.h>
#include "../phys/phys_alloc.h"

extern char __kernel_start[];
extern char __kernel_end[];

static const char mod[] = "memory";
static uintptr_t hhd = 0;

// Basically like the main one for the kernel
static address_space_t kernel_as = {0};

static void make_kernel_as(struct limine_hhdm_response *hhdm, address_space_t *as){
	as->phys = AllocPage();
	as->virt = (void *)(as->phys + hhdm->offset);

	memset(as->virt, 0, KiB(4));
}

void virtual_init(struct limine_hhdm_response * hhdm, struct limine_executable_address_response *kaddr, struct limine_memmap_response *memmap){

	hhd = hhdm->offset;
	HaMemoryInit(hhdm);
	make_kernel_as(hhdm, &kernel_as);

	uint64_t kernel_size = __kernel_end - __kernel_start;
	for (uint64_t offset = 0; offset < kernel_size; offset += KiB(4)){
		if (!HaMapPage(&kernel_as, kaddr->virtual_base + offset, kaddr->physical_base + offset, HAL_MMU_READ | HAL_MMU_WRITE | HAL_MMU_EXEC)){
			early_strlog(mod, "Failed to map kernel into virtual memory");
			HaRecover(NO_MEMORY);
		}
	}


	for (size_t i = 0; i < memmap->entry_count; i++){
			struct limine_memmap_entry *entry = memmap->entries[i];

			// Only map actual RAM, kernel/modules, ACPI, and framebuffer
			if (entry->type != LIMINE_MEMMAP_USABLE &&
			    entry->type != LIMINE_MEMMAP_BOOTLOADER_RECLAIMABLE &&
			    entry->type != LIMINE_MEMMAP_EXECUTABLE_AND_MODULES &&
			    entry->type != LIMINE_MEMMAP_ACPI_RECLAIMABLE &&
			    entry->type != LIMINE_MEMMAP_ACPI_NVS &&
			    entry->type != LIMINE_MEMMAP_FRAMEBUFFER) {
				continue;
			}

			uintptr_t base = entry->base & ~0xFFFULL;
			uintptr_t top  = (entry->base + entry->length + 0xFFFULL) & ~0xFFFULL;

			uint32_t flags = HAL_MMU_READ | HAL_MMU_WRITE;
			if (entry->type == LIMINE_MEMMAP_FRAMEBUFFER) {
				flags |= HAL_MMU_MMIO;
			}

			for (uintptr_t phys = base; phys < top; ) {
				// Use 2 MiB huge pages whenever 2 MiB aligned!
				if ((phys & 0x1FFFFFULL) == 0 && (top - phys) >= 0x200000ULL) {
					if (!HaMapPage(&kernel_as, phys + hhdm->offset, phys, flags | HAL_MMU_HUGE)){
						early_strlog(mod, "Failed to create hhdm");
						HaRecover(NO_MEMORY);
					}
					phys += 0x200000ULL;
				} else {
					if (!HaMapPage(&kernel_as, phys + hhdm->offset, phys, flags)) {
						early_strlog(mod, "Failed to create hhdm");
						HaRecover(NO_MEMORY);
					}
					phys += 0x1000ULL;
				}
			}
		}


	HaSwitchPageTable(kernel_as);
	return;
}


void * phys2virt(PhysicalAddress addr){
	return (void *)addr + hhd;
}
PhysicalAddress virt2phys(void *a){
	return (PhysicalAddress)a - hhd;
}
