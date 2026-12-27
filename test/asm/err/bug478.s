; The assembler cannot import an unknown size from the linker.
        .autoimport on
        .word   .sizeof(missing)
