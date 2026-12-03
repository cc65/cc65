;
; Low-level console helpers for the Neo6502
;
; neo_putc - Write the character in A to the console (API 2,6).
;            Preserves A, X and Y.
; neo_getc - Wait for a key and return it in A (API 2,1). No echo.
;            Preserves X and Y.
;

        .export         neo_putc, neo_getc

        .include        "neo6502.inc"

.proc   neo_putc

        pha
        neo_wait
        pla
        sta     NEO_PARAMETERS
        pha
        neo_call NEO_GROUP_CONSOLE, NEO_CON_WRITECHAR
        pla
        rts

.endproc

.proc   neo_getc

        neo_wait
        neo_call NEO_GROUP_CONSOLE, NEO_CON_READCHAR
        neo_wait
        lda     NEO_PARAMETERS
        beq     neo_getc        ; No key yet
        rts

.endproc
