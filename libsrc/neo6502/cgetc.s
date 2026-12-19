;
; char cgetc (void);
;
; Waits for a key without echoing it. If the cursor has been switched on
; with cursor(1), a reversed block is shown at the cursor while waiting.
;

        .export         _cgetc
        .import         neo_getc, neo_putc, cursor

        .include        "neo6502.inc"

.proc   _cgetc

        lda     cursor
        beq     nocur
        lda     #NEO_CH_REVERSE
        jsr     neo_putc
        jsr     neo_getc
        pha
        lda     #NEO_CH_REVERSE
        jsr     neo_putc
        pla
        bra     done

nocur:  jsr     neo_getc
done:   ldx     #0
        rts

.endproc
