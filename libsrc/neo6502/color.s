;
; unsigned char __fastcall__ textcolor (unsigned char color);
; unsigned char __fastcall__ bgcolor (unsigned char color);
; unsigned char __fastcall__ bordercolor (unsigned char color);
;
; Each returns the previous colour. There is no border; bordercolor() does
; nothing and returns 0.
;

        .export         _textcolor, _bgcolor, _bordercolor
        .importzp       tmp1

        .include        "neo6502.inc"

_textcolor:
        ldx     #0              ; Offset of ink in the parameters
        bra     set

_bgcolor:
        ldx     #1              ; Offset of paper

set:    and     #$0F
        sta     tmp1            ; New colour
        neo_wait
        neo_call NEO_GROUP_CONSOLE, NEO_CON_GETCOLOR
        neo_wait
        lda     NEO_PARAMETERS,x
        pha                     ; Old colour
        lda     tmp1
        sta     NEO_PARAMETERS,x
        neo_call NEO_GROUP_CONSOLE, NEO_CON_SETCOLOR
        pla
        ldx     #0
        rts

_bordercolor:
        lda     #0
        tax
        rts
