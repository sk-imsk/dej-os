#include "lock.h"
#include <dej/cpu.h>


static inline uint64_t read_rflags(void){
	uint64_t rflags;
	__asm__ volatile ("pushf; pop %0" : "=r" (rflags));
	return rflags;
}

void aquire_spinlock(spinlock_t *l){
	int curr_cpu = 0;

	while (atomic_exchange_explicit(&l->held, true, memory_order_acquire)){
		yeild_cpu();
	}

	l->holding_cpu = curr_cpu;
}


void release_spinlock(spinlock_t *l){
	l->holding_cpu = -1;
	atomic_store_explicit(&l->held, false, memory_order_release);
}

void AquireSpinlockIrqsave(spinlock_t *l, uint64_t *flags){
	int curr_cpu = 0;
	*flags = read_rflags();

	cpu_stop_interrupts();

	while (atomic_exchange_explicit(&l->held, true, memory_order_acquire)){
		yeild_cpu();
	}

	l->holding_cpu = curr_cpu;
}
void ReleaseSpinlockIrqrestore(spinlock_t *l, uint64_t flags){
	l->holding_cpu = -1;
	atomic_store_explicit(&l->held, false, memory_order_release);

	if (flags & (1 << 9)){
		cpu_enable_interrupts();
	}
}
