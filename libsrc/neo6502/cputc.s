;
; void __fastcall__ cputcxy (unsigned char x, unsigned char y, char c);
; void __fastcall__ cputc (char c);
;
; '\n' moves to the start of the next line, '\r' to the start of the
; current one. Other characters, including Neo console control codes, are
; passed to the firmware unchanged.
;

        .export         _cputcxy, _cputc
        .import         gotoxy, gotox0, neo_putc

        .include        "neo6502.inc"

_cputcxy:
        pha                     ; Save c
        jsr     gotoxy          ; Set cursor, pops x and y
        pla

_cputc: cmp     #$0A            ; '\n'
        bne     :+
        lda     #NEO_CH_ENTER
        jmp     neo_putc
:       cmp     #$0D            ; '\r'
        beq     cr
        jmp     neo_putc

cr:     jmp     gotox0
