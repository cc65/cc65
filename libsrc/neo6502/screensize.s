;
; screensize - Internal, used by screensize(): returns width in X and
;              height in Y
;

        .export         screensize

        .include        "neo6502.inc"

.proc   screensize

        neo_wait
        neo_call NEO_GROUP_CONSOLE, NEO_CON_SCREENSIZE
        neo_wait
        ldy     NEO_PARAMETERS+0        ; Height
        ldx     NEO_PARAMETERS+1        ; Width
        rts

.endproc
