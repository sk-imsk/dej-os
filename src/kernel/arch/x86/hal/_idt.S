.code64
.text
.globl load_idt_asm
.globl isr0_default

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
