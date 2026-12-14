.code64
.text
.globl load_gdt

load_gdt:
    lgdt gdt64_ptr(%rip)

    # Reload CS via far return (kernel code selector = 0x08)
    pushq $0x08
    leaq .reload_cs(%rip), %rax
    pushq %rax
    lretq

.reload_cs:
    # Reload data & stack segments (kernel data selector = 0x10)
    movw $0x10, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %fs
    movw %ax, %gs
    movw %ax, %ss
    ret

.section .data
.align 16

gdt64:
    .quad 0x0000000000000000   # 0x00: Null
    .quad 0x00AF9A000000FFFF   # 0x08: Kernel Code (64-bit, Ring 0)
    .quad 0x00CF92000000FFFF   # 0x10: Kernel Data/Stack (Ring 0)
    .quad 0x00CFF2000000FFFF   # 0x18: User Data/Stack (Ring 3)
    .quad 0x00AFFA000000FFFF   # 0x20: User Code (64-bit, Ring 3)
gdt64_end:

.align 8
gdt64_ptr:
    .word (gdt64_end - gdt64) - 1
    .quad gdt64
