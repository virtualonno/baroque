OUTPUT_FORMAT("coff-sh")
OUTPUT_ARCH(sh)

SECTIONS {
    . = 0x25A0B000;
    .data : {
        in_out.o(.data)
    }
}
