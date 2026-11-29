;
; int __fastcall__ write (int fd, const void* buf, unsigned count);
;
; All file descriptors write to the console. '\n' is sent as the console's
; Enter code (13), which moves to the start of the next line.
;

        .export         _write
        .import         popax, popptr1, neo_putc
        .importzp       ptr1, ptr2, ptr3

        .include        "neo6502.inc"

.proc   _write

        sta     ptr3            ; Save count for the return value
        stx     ptr3+1
        sta     ptr2            ; Loop counter
        stx     ptr2+1
        jsr     popptr1         ; Buffer address
        jsr     popax           ; fd (ignored)

loop:   lda     ptr2
        ora     ptr2+1
        beq     done

        lda     (ptr1)
        cmp     #$0A            ; '\n'?
        bne     out
        lda     #NEO_CH_ENTER
out:    jsr     neo_putc

        inc     ptr1
        bne     :+
        inc     ptr1+1
:       lda     ptr2
        bne     :+
        dec     ptr2+1
:       dec     ptr2
        bra     loop

done:   lda     ptr3
        ldx     ptr3+1
        rts

.endproc
