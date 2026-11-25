        .export LABEL_DATA
        .export LABEL_CODE
        .export LABEL_BSS
        .export LABEL_ZERO

 .code
LABEL_CODE:
        jmp LABEL_DATA

.data
        .byte 0
        .word $1234

LABEL_DATA:
        lda LABEL_BSS
        ldx LABEL_ZERO

.bss
        .byte  0

LABEL_BSS:
        .byte  0

 .zeropage
        .byte 0
        .byte 0

LABEL_ZERO:
        .byte 0

 .code
        ldy LABEL_ZERO

