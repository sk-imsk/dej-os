.code64
.text
.globl load_idt_asm
.globl isr0_default


.macro PUSH_REGS
    pushq %rax
    pushq %rbx
    pushq %rcx
    pushq %rdx
    pushq %rsi
    pushq %rdi
    pushq %rbp
    pushq %r8
    pushq %r9
    pushq %r10
    pushq %r11
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
.endm

.macro POP_REGS
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %r11
    popq %r10
    popq %r9
    popq %r8
    popq %rbp
    popq %rdi
    popq %rsi
    popq %rdx
    popq %rcx
    popq %rbx
    popq %rax
.endm

# %rdi = pointer to 10-byte idt_ptr
load_idt_asm:
    cli
    lidt (%rdi)
    ret

# Basic catch-all stub (no error code assumed here; halts cleanly)
isr0_default:
    cli
    call isr0_default_quit
.hang:
    hlt
    jmp .hang




.globl page_fault_stub
.type page_fault_stub, @function
page_fault_stub:
    # CPU has already pushed: ss, rsp, rflags, cs, rip, err_code
    PUSH_REGS

    movq %rsp, %rdi          # arg1: struct page_fault_frame *
    movq %rsp, %rbx          # save exact frame pointer in callee-saved rbx
    andq $-16, %rsp          # 16-byte stack alignment for SysV ABI call
    cld
    call page_fault_handler
    movq %rbx, %rsp          # restore exact frame pointer before POP_REGS

    POP_REGS
    addq $8, %rsp            # pop hardware-pushed err_code
    iretq
