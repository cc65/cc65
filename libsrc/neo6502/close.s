;
; int __fastcall__ close (int fd);
;

        .export         _close
        .import         ___directerrno, ___mappederrno

        .include        "errno.inc"
        .include        "neo6502.inc"
        .include        "neofile.inc"

.proc   _close

        cpx     #0
        bne     file
        cmp     #NEO_FD_FIRST
        bcs     file
        lda     #0              ; The console is never closed
        tax
        rts

file:   jsr     neo_chan
        bcc     :+
        lda     #EBADF
        jmp     ___directerrno

:       lda     #0
        sta     neo_fdtab,y
        neo_wait
        sty     NEO_PARAMETERS
        neo_call NEO_GROUP_FILEIO, NEO_FIO_CLOSE
        neo_wait
        lda     NEO_ERROR
        jmp     ___mappederrno

.endproc
