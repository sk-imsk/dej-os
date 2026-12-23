#include <dej/taint.h>


static _Atomic(uint64_t) GTaintMask = TAINT_NONE;
static _Atomic(const char *) GTaintReason = nullptr;



void SetKernelTaint(uint64_t f, const char *reason) {
	atomic_fetch_or_explicit(&GTaintMask, f, memory_order_release);

	const char *expected = nullptr;
	if (reason != nullptr) {
		bool swapped = atomic_compare_exchange_strong_explicit(
			&GTaintReason,
			&expected,
			reason,
			memory_order_release,
			memory_order_relaxed
		);
		(void)swapped;
	}
}


bool KernelHasTaint(uint64_t f) {
	return (atomic_load_explicit(&GTaintMask, memory_order_acquire) & f) != TAINT_NONE;
}

uint64_t KernelTaintMask(void) {
	return atomic_load_explicit(&GTaintMask, memory_order_acquire);
}

const char *TaintReason(void) {
	return atomic_load_explicit(&GTaintReason, memory_order_acquire);
}
