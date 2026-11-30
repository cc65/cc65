;
; void waitvsync (void);
;
; Waits for the start of the next frame, using the firmware's frame counter.
;

        .export         _waitvsync
        .importzp       tmp1

        .include        "neo6502.inc"

.proc   _waitvsync

        jsr     frame
        sta     tmp1
:       jsr     frame
        cmp     tmp1
        beq     :-
        rts

; Return the low byte of the frame counter in A

frame:  neo_wait
        neo_call NEO_GROUP_GRAPHICS, NEO_GFX_FRAMECOUNT
        neo_wait
        lda     NEO_PARAMETERS
        rts

.endproc
