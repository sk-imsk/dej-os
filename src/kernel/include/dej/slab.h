#pragma  once
#include <dej/kernel.h>

void slab_init(void);
[[nodiscard("Hey bro do u want the memory or nah?")]] void * allock(size_t size, uint16_t flags);
void freek(void * ptr);

#define ALLOC_KERNEL 0
#define ALLOC_ATOMIC (1u << 0)
