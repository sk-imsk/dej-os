ENTRY(_start)

SECTIONS {
    . = 0x100000;

    .text : {
        */entry.o(.text .text.*)
        *(.text .text.*)
    }

    .rodata : {
        *(.rodata .rodata.*)
    }

    .data : {
        *(.data .data.*)
    }

    .bss (NOLOAD) : {
        *(COMMON)
        *(.bss .bss.*)
    }
}
