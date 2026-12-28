OUTPUT_FORMAT("coff-sh")
OUTPUT_ARCH(sh)
ENTRY(_bright_main)

INCLUDE "link/aaa_syms.ld"

SECTIONS {
    . = 0x06058000;

    .text : {
        *bright_main.o(.text)
        *text_renderer.o(.text)
        *scl_color.o(.text)
        *dma_cpu.o(.text)
        *(.text)
    }

    . = ALIGN(16);

    .data : {
        *bright_main.o(.data)
        *text_renderer.o(.data)
        *scl_color.o(.data)
        *dma_cpu.o(.data)
        *(.data)
    }

    . = ALIGN(16);

    .bss : {
        *bright_main.o(.bss)
        *text_renderer.o(.bss)
        *scl_color.o(.bss)
        *dma_cpu.o(.bss)
        *(.bss)
        *(COMMON)
    }
}
