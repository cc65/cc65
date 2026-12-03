;
; void __fastcall__ cvlinexy (unsigned char x, unsigned char y, unsigned char length);
; void __fastcall__ cvline (unsigned char length);
;

        .export         _cvlinexy, _cvline
        .import         gotoxy, neo_putc
        .importzp       tmp1

        .include        "neo6502.inc"

_cvlinexy:
        pha                     ; Save the length
        jsr     gotoxy          ; Set cursor, pops x and y
        pla

_cvline:
        cmp     #0
        beq     done
        sta     tmp1
:       lda     #'|'
        jsr     neo_putc
        lda     #NEO_CH_LEFT    ; Back over it, then down a line
        jsr     neo_putc
        lda     #NEO_CH_DOWN
        jsr     neo_putc
        dec     tmp1
        bne     :-
done:   rts
