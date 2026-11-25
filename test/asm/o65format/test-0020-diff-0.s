        .import IMPORTED
        .export EXPORTED, start, end

        jmp EXPORTED
start:
        ldx #>(EXPORTED+$89AB)
        ldy #<(EXPORTED+$89AB)

EXPORTED:
        jmp IMPORTED

end:
