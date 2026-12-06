/*
 * hal/mm.h
 * Abstraction for memory interfaces
 */
#include <dej/kernel.h>
#include <limine.h>
#include "../mm/phys/phys_alloc.h"

/*
 * To be converted into actual bits from fake abstraction bits
 */
#define HAL_MMU_READ      (1 << 0)
#define HAL_MMU_WRITE     (1 << 1)
#define HAL_MMU_EXEC      (1 << 2)
#define HAL_MMU_USER      (1 << 3)
#define HAL_MMU_MMIO      (1 << 4)
#define HAL_MMU_HUGE (1 << 5)

typedef uint64_t PhysicalAddress;


typedef struct {
    PhysicalAddress phys;
    void *virt;
}address_space_t;


void HaMemoryInit(struct limine_hhdm_response *hhdm);
bool HaMapPage(address_space_t *as, uintptr_t virt, PhysicalAddress phys, uint32_t flags);
void HaSwitchPageTable(address_space_t space);
address_space_t HaGetCurrentSpaceAddress(void);
void HaInvalidatePage(uintptr_t virt);
