#include <dej/kernel.h>
#include <dej/log.h>
#include <dej/cpu.h>

static const char mod[] = "Irq handler";

struct page_fault_frame {
    // Saved by PUSH_REGS (lowest address at top of stack frame)
    uint64_t r15;
    uint64_t r14;
    uint64_t r13;
    uint64_t r12;
    uint64_t r11;
    uint64_t r10;
    uint64_t r9;
    uint64_t r8;
    uint64_t rbp;
    uint64_t rdi;
    uint64_t rsi;
    uint64_t rdx;
    uint64_t rcx;
    uint64_t rbx;
    uint64_t rax;

    // Pushed by CPU before invoking #PF handler
    uint64_t err_code;
    uint64_t rip;
    uint64_t cs;
    uint64_t rflags;
    uint64_t rsp;
    uint64_t ss;
};

void page_fault_handler(struct page_fault_frame *f){
	uint64_t cr2;
	__asm__ volatile ("mov %%cr2, %0" : "=r"(cr2));

	bool present = (f->err_code & (1ULL << 0)) != 0;
    	bool write   = (f->err_code & (1ULL << 1)) != 0;
     	bool user    = (f->err_code & (1ULL << 2)) != 0;
      	bool rsvd    = (f->err_code & (1ULL << 3)) != 0;
      	bool fetch   = (f->err_code & (1ULL << 4)) != 0;

       early_pr_info("#PF CR2=%p RIP=%p ERR=0x%llu (P=%d W=%d U=%d RSVD=%d I/D=%d)",
               (void *)cr2,
               (void *)f->rip,
               (unsigned long long)f->err_code,
               present, write, user, rsvd, fetch);

       cpu_stop();
}
