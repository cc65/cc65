;
; unsigned char kbhit (void);
;
; Note: the firmware sets Params[0] to $FF when a key IS waiting (the API
; documentation has this the wrong way round).
;

        .export         _kbhit

        .include        "neo6502.inc"

.proc   _kbhit

        neo_wait
        neo_call NEO_GROUP_CONSOLE, NEO_CON_STATUS
        neo_wait
        ldx     #0
        lda     NEO_PARAMETERS
        beq     :+
        lda     #1
:       rts

.endproc
