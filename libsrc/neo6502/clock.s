;
; clock_t clock (void);
;
; Returns the firmware's 100 Hz timer (CLOCKS_PER_SEC is 100).
;

        .export         _clock
        .importzp       sreg

        .include        "neo6502.inc"

.proc   _clock

        neo_wait
        neo_call NEO_GROUP_SYSTEM, NEO_SYS_TIMER
        neo_wait
        lda     NEO_PARAMETERS+3
        sta     sreg+1
        lda     NEO_PARAMETERS+2
        sta     sreg
        ldx     NEO_PARAMETERS+1
        lda     NEO_PARAMETERS+0
        rts

.endproc
