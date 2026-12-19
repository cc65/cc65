;
; unsigned char __fastcall__ revers (unsigned char onoff);
;
; The console has no reverse mode, so reverse video swaps the ink and paper
; colours. Returns the old setting.
;

        .export         _revers

        .include        "neo6502.inc"

.proc   _revers

        cmp     #0              ; Make the new setting 0 or 1
        beq     :+
        lda     #1
:       cmp     reversed
        beq     same

        sta     reversed
        neo_wait
        neo_call NEO_GROUP_CONSOLE, NEO_CON_GETCOLOR
        neo_wait
        ldx     NEO_PARAMETERS          ; Ink
        lda     NEO_PARAMETERS+1        ; Paper
        sta     NEO_PARAMETERS
        stx     NEO_PARAMETERS+1
        neo_call NEO_GROUP_CONSOLE, NEO_CON_SETCOLOR
        lda     reversed                ; Return the old setting
        eor     #1
        ldx     #0
        rts

same:   ldx     #0              ; Unchanged: A is the old setting
        rts

.endproc

.bss

reversed:       .res    1
