;
; Default mouse callbacks for the Neo6502
;
; The firmware draws the mouse cursor itself and moves it with the mouse, so
; the callbacks only show and hide it.
;

        .export         _mouse_def_callbacks

        .include        "neo6502.inc"

.code

hide:   lda     #0
        bra     cursor

show:   lda     #1
cursor: tax
        neo_wait
        stx     NEO_PARAMETERS
        neo_call NEO_GROUP_MOUSE, NEO_MSE_SHOWCURSOR
prep:                           ; Nothing to do: the firmware draws it
draw:
movex:
movey:  rts

.rodata

_mouse_def_callbacks:
        .addr   hide
        .addr   show
        .addr   prep
        .addr   draw
        .addr   movex
        .addr   movey
