;
; void __fastcall__ cclearxy (unsigned char x, unsigned char y, unsigned char length);
; void __fastcall__ cclear (unsigned char length);
;

        .export         _cclearxy, _cclear
        .import         gotoxy, neo_putc
        .importzp       tmp1

_cclearxy:
        pha                     ; Save the length
        jsr     gotoxy          ; Set cursor, pops x and y
        pla

_cclear:
        cmp     #0
        beq     done
        sta     tmp1
:       lda     #' '
        jsr     neo_putc
        dec     tmp1
        bne     :-
done:   rts
