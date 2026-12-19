;
; void __fastcall__ chlinexy (unsigned char x, unsigned char y, unsigned char length);
; void __fastcall__ chline (unsigned char length);
;

        .export         _chlinexy, _chline
        .import         gotoxy, neo_putc
        .importzp       tmp1

_chlinexy:
        pha                     ; Save the length
        jsr     gotoxy          ; Set cursor, pops x and y
        pla

_chline:
        cmp     #0
        beq     done
        sta     tmp1
:       lda     #'-'
        jsr     neo_putc
        dec     tmp1
        bne     :-
done:   rts
