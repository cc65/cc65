;
; void clrscr (void);
;

        .export         _clrscr

        .include        "neo6502.inc"

.proc   _clrscr

        neo_wait
        neo_call NEO_GROUP_CONSOLE, NEO_CON_CLEARSCREEN
        rts

.endproc
