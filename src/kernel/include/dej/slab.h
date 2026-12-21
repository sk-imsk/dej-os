#pragma  once
#include <dej/kernel.h>

void slab_init(void);
void * allock(size_t size, uint16_t flags);
void freek(void * ptr);

#define ALLOC_KERNEL 0
#define ALLOC_ATOMIC (1u << 0)
