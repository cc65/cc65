;
; void __fastcall__ gotoxy (unsigned char x, unsigned char y);
; void __fastcall__ gotox (unsigned char x);
; void __fastcall__ gotoy (unsigned char y);
;
; gotoxy - Internal entry: pops y, then x, from the C stack
; gotox0 - Internal entry: moves to column 0 of the current line
;

        .export         gotoxy, _gotoxy, _gotox, _gotoy, gotox0
        .import         popa, neo_getcursor
        .importzp       tmp1

        .include        "neo6502.inc"

gotoxy: jsr     popa            ; Get y

_gotoxy:
        sta     tmp1            ; Save y
        jsr     popa            ; Get x
        ldx     tmp1
        bra     set             ; A = x, X = y

gotox0: lda     #0

_gotox: pha                     ; Save x
        jsr     neo_getcursor   ; Current y in X
        pla
        bra     set

_gotoy: tax                     ; New y in X
        phx
        jsr     neo_getcursor   ; Current x in A
        plx

; Set the cursor to column A, row X

set:    pha
        neo_wait
        pla
        sta     NEO_PARAMETERS+0
        stx     NEO_PARAMETERS+1
        neo_call NEO_GROUP_CONSOLE, NEO_CON_SETCURSOR
        rts
