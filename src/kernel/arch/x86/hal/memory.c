#include <dej/kernel.h>
#include <dej/log.h>
#include <hal/mm.h>

#define PTE_PRESENT   (1ULL << 0)
#define PTE_WRITE     (1ULL << 1)
#define PTE_USER      (1ULL << 2)
#define PTE_PWT       (1ULL << 3) // Page-Level Write-Through
#define PTE_PCD       (1ULL << 4) // Page-Level Cache Disable (for MMIO)
#define PTE_HUGE      (1ULL << 7) // 2 MiB Page (in PD) or 1 GiB (in PDPT)
#define PTE_NX        (1ULL << 63) // No-Execute (requires EFER.NXE = 1)

#define ADDR_MASK     0x000FFFFFFFFFF000ULL

extern uint64_t hhdm_offset; // from hal/mm/init.c (thanks bro)

static uint64_t hal_flags_tox86(uint32_t flags){
	uint64_t x86_flags = PTE_PRESENT;

    	if (flags & HAL_MMU_WRITE) x86_flags |= PTE_WRITE;
     	if (flags & HAL_MMU_USER)  x86_flags |= PTE_USER;
      	if (flags & HAL_MMU_MMIO)  x86_flags |= (PTE_PCD | PTE_PWT);


       	if (!(flags & HAL_MMU_EXEC)) {
        	x86_flags |= PTE_NX;
        }

        return x86_flags;
}

static uint64_t *get_or_alloc_table(uint64_t *table, size_t index, bool user){
	if (table[index] & PTE_PRESENT){

		if (user && !(table[index] & PTE_USER)){
			table[index] |= PTE_USER;
		}
		PhysicalAddress next_phys = table[index] & ADDR_MASK;
		return (uint64_t * )(next_phys + hhdm_offset);
	}

	PhysicalAddress new_phys = (PhysicalAddress)AllocPage();
	if (!new_phys){
		early_strlog("hal", "Failed to get new physical page");
		return nullptr;
	}

	uint64_t *new_virt = (uint64_t *)(new_phys + hhdm_offset);
	for (size_t i = 0; i < 512; i++){
		new_virt[i] = 0;
	}

	uint64_t dir_flags = PTE_PRESENT | PTE_WRITE;
	if (user) dir_flags |= PTE_USER;

	table[index] = new_phys | dir_flags;
	return new_virt;
}
bool HaMapPage(address_space_t *as, uintptr_t virt, PhysicalAddress phys, uint32_t flags){
	uint64_t * pml4 = as->virt;
	bool is_user = (flags & HAL_MMU_USER) != 0;

 	size_t pml4_idx = (virt >> 39) & 0x1FF;
    	size_t pdpt_idx = (virt >> 30) & 0x1FF;
     	size_t pd_idx   = (virt >> 21) & 0x1FF;
      	size_t pt_idx   = (virt >> 12) & 0x1FF;

       	uint64_t *pdpt = get_or_alloc_table(pml4, pml4_idx, is_user);
        if (!pdpt) return false;

        uint64_t *pd = get_or_alloc_table(pdpt, pdpt_idx, is_user);
        if (!pd) return false;

        if (flags & HAL_MMU_HUGE){
       		pd[pd_idx] = (phys & ~0x1FFFFFULL) | hal_flags_tox86(flags) | PTE_HUGE;
         	return true;
       }
        uint64_t *pt = get_or_alloc_table(pd, pd_idx, is_user);
        if (!pt) return false;

        pt[pt_idx] = (phys & ADDR_MASK) | hal_flags_tox86(flags);
        return true;
}

void HaSwitchPageTable(address_space_t space) {
    __asm__ volatile("mov %0, %%cr3" : : "r"(space.phys) : "memory");
}

address_space_t HaGetCurrentSpaceAddress(void) {
    uintptr_t cr3;
    __asm__ volatile("mov %%cr3, %0" : "=r"(cr3));
    address_space_t ret;
    ret.phys = cr3 & ADDR_MASK;
    ret.virt = (void *)cr3 + hhdm_offset;
    return ret;
}

void HaInvalidatePage(uintptr_t virt) {
    __asm__ volatile("invlpg (%0)" : : "r"(virt) : "memory");
}
