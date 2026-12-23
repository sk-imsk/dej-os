#pragma once

#include <dej/kernel.h>

enum kernel_taint_flag {
    TAINT_NONE = 0U,
    TAINT_UNSUPPORTED_HW = (1ull << 0U)
};


void SetKernelTaint(uint64_t f, const char * reason);
bool KernelHasTaint(uint64_t f);
uint64_t KernelTaintMask(void);
const char * TaintReason(void);
