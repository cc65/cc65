        .import IMPORT1
        .import IMPORT2

        .export LABEL_DATA
        .export LABEL_CODE
        .export LABEL_BSS
        .export LABEL_ZERO

 .zeropage
        .byte 0
        .byte 0

LABEL_ZERO:
        .byte 0

.data
LABEL_DATA:

        sta LABEL_CODE
        lda #<LABEL_CODE
        ldx #>LABEL_CODE

        sta LABEL_CODE+$12
        lda #<(LABEL_CODE+$12)
        ldx #>(LABEL_CODE+$12)

        sta LABEL_CODE+$3400
        lda #<(LABEL_CODE+$3400)
        ldx #>(LABEL_CODE+$3400)

        sta LABEL_CODE+$1234
        lda #<(LABEL_CODE+$1234)
        ldx #>(LABEL_CODE+$1234)

        sta LABEL_CODE+$89AB
        lda #<(LABEL_CODE+$89AB)
        ldx #>(LABEL_CODE+$89AB)

        sta LABEL_CODE-$12
        lda #<(LABEL_CODE-$12)
        ldx #>(LABEL_CODE-$12)

        sta LABEL_CODE-$3400
        lda #<(LABEL_CODE-$3400)
        ldx #>(LABEL_CODE-$3400)

        sta LABEL_CODE-$1234
        lda #<(LABEL_CODE-$1234)
        ldx #>(LABEL_CODE-$1234)

        sta LABEL_CODE-$89AB
        lda #<(LABEL_CODE-$89AB)
        ldx #>(LABEL_CODE-$89AB)


        sta LABEL_DATA
        lda #<LABEL_DATA
        ldx #>LABEL_DATA

        sta LABEL_DATA+$12
        lda #<(LABEL_DATA+$12)
        ldx #>(LABEL_DATA+$12)

        sta LABEL_DATA+$3400
        lda #<(LABEL_DATA+$3400)
        ldx #>(LABEL_DATA+$3400)

        sta LABEL_DATA+$1234
        lda #<(LABEL_DATA+$1234)
        ldx #>(LABEL_DATA+$1234)

        sta LABEL_DATA+$89AB
        lda #<(LABEL_DATA+$89AB)
        ldx #>(LABEL_DATA+$89AB)

        sta LABEL_DATA-$12
        lda #<(LABEL_DATA-$12)
        ldx #>(LABEL_DATA-$12)

        sta LABEL_DATA-$3400
        lda #<(LABEL_DATA-$3400)
        ldx #>(LABEL_DATA-$3400)

        sta LABEL_DATA-$1234
        lda #<(LABEL_DATA-$1234)
        ldx #>(LABEL_DATA-$1234)

        sta LABEL_DATA-$89AB
        lda #<(LABEL_DATA-$89AB)
        ldx #>(LABEL_DATA-$89AB)


        sta LABEL_BSS
        lda #<LABEL_BSS
        ldx #>LABEL_BSS

        sta LABEL_BSS+$12
        lda #<(LABEL_BSS+$12)
        ldx #>(LABEL_BSS+$12)

        sta LABEL_BSS+$3400
        lda #<(LABEL_BSS+$3400)
        ldx #>(LABEL_BSS+$3400)

        sta LABEL_BSS+$1234
        lda #<(LABEL_BSS+$1234)
        ldx #>(LABEL_BSS+$1234)

        sta LABEL_BSS+$89AB
        lda #<(LABEL_BSS+$89AB)
        ldx #>(LABEL_BSS+$89AB)

        sta LABEL_BSS-$12
        lda #<(LABEL_BSS-$12)
        ldx #>(LABEL_BSS-$12)

        sta LABEL_BSS-$3400
        lda #<(LABEL_BSS-$3400)
        ldx #>(LABEL_BSS-$3400)

        sta LABEL_BSS-$1234
        lda #<(LABEL_BSS-$1234)
        ldx #>(LABEL_BSS-$1234)

        sta LABEL_BSS-$89AB
        lda #<(LABEL_BSS-$89AB)
        ldx #>(LABEL_BSS-$89AB)


        sta IMPORT1
        lda #<IMPORT1
        ldx #>IMPORT1

        sta IMPORT1+$12
        lda #<(IMPORT1+$12)
        ldx #>(IMPORT1+$12)

        sta IMPORT1+$3400
        lda #<(IMPORT1+$3400)
        ldx #>(IMPORT1+$3400)

        sta IMPORT1+$1234
        lda #<(IMPORT1+$1234)
        ldx #>(IMPORT1+$1234)

        sta IMPORT1+$89AB
        lda #<(IMPORT1+$89AB)
        ldx #>(IMPORT1+$89AB)

        sta IMPORT1-$12
        lda #<(IMPORT1-$12)
        ldx #>(IMPORT1-$12)

        sta IMPORT1-$3400
        lda #<(IMPORT1-$3400)
        ldx #>(IMPORT1-$3400)

        sta IMPORT1-$1234
        lda #<(IMPORT1-$1234)
        ldx #>(IMPORT1-$1234)

        sta IMPORT1-$89AB
        lda #<(IMPORT1-$89AB)
        ldx #>(IMPORT1-$89AB)


        sta IMPORT2
        lda #<IMPORT2
        ldx #>IMPORT2

        sta IMPORT2+$12
        lda #<(IMPORT2+$12)
        ldx #>(IMPORT2+$12)

        sta IMPORT2+$3400
        lda #<(IMPORT2+$3400)
        ldx #>(IMPORT2+$3400)

        sta IMPORT2+$1234
        lda #<(IMPORT2+$1234)
        ldx #>(IMPORT2+$1234)

        sta IMPORT2+$89AB
        lda #<(IMPORT2+$89AB)
        ldx #>(IMPORT2+$89AB)

        sta IMPORT2-$12
        lda #<(IMPORT2-$12)
        ldx #>(IMPORT2-$12)

        sta IMPORT2-$3400
        lda #<(IMPORT2-$3400)
        ldx #>(IMPORT2-$3400)

        sta IMPORT2-$1234
        lda #<(IMPORT2-$1234)
        ldx #>(IMPORT2-$1234)

        sta IMPORT2-$89AB
        lda #<(IMPORT2-$89AB)
        ldx #>(IMPORT2-$89AB)


 .code
        .byte 0
        .word $1234

LABEL_CODE:
        lda LABEL_BSS
        ldx LABEL_ZERO

.bss
        .byte  0

LABEL_BSS:
        .byte  0
