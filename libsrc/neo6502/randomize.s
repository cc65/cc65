;
; void _randomize (void);
;
; Seeds the random number generator from the 100 Hz timer and the frame
; counter.
;

        .export         ___randomize
        .import         _srand

        .include        "neo6502.inc"

___randomize:
        neo_wait
        neo_call NEO_GROUP_SYSTEM, NEO_SYS_TIMER
        neo_wait
        lda     NEO_PARAMETERS
        pha
        lda     NEO_PARAMETERS+1
        pha
        neo_call NEO_GROUP_GRAPHICS, NEO_GFX_FRAMECOUNT
        neo_wait
        pla
        eor     NEO_PARAMETERS+1
        tax
        pla
        eor     NEO_PARAMETERS
        jmp     _srand          ; Initialize generator
