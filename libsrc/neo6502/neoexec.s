;
; unsigned char neo_exec (void);
;
; Helper for exec(): runs the destructors, closes all files, and loads and
; runs the program named in neo_namebuf with the kernel's loader. Only
; returns if loading fails, with the firmware error code in A.
;

        .export         _neo_exec
        .import         donelib, neo_closeall

        .include        "neo6502.inc"
        .include        "neofile.inc"

.proc   _neo_exec

        jsr     donelib
        jsr     neo_closeall
        neo_wait
        lda     #<neo_namebuf
        sta     NEO_PARAMETERS
        lda     #>neo_namebuf
        sta     NEO_PARAMETERS+1
        lda     #$FF            ; Load address for files without a NEO
        sta     NEO_PARAMETERS+2 ; header: graphics memory
        sta     NEO_PARAMETERS+3
        jsr     NEO_LOADEXTENDED ; Loads, then runs the program
        neo_wait
        lda     NEO_ERROR
        ldx     #0
        rts

.endproc
