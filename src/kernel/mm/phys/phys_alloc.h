#pragma once
#include <dej/kernel.h>

typedef uint64_t PhysicalAddress;


PhysicalAddress AllocPage(void);
void FreePage(PhysicalAddress);
