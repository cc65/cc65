;
; int __fastcall__ write (int fd, const void* buf, unsigned count);
;
; Files are written with the firmware's File Write call. Files opened with
; O_APPEND are first moved to their end.
;
; The console (fd 0-2) sends '\n' as the console's Enter code (13), which
; moves to the start of the next line.
;

        .export         _write
        .import         popax, popptr1, neo_putc
        .import         ___directerrno, ___mappederrno
        .importzp       ptr1, ptr2, ptr3

        .include        "errno.inc"
        .include        "neo6502.inc"
        .include        "neofile.inc"

.proc   _write

        sta     ptr3            ; Save count for the return value
        stx     ptr3+1
        sta     ptr2            ; Loop counter
        stx     ptr2+1
        jsr     popptr1         ; Buffer address
        jsr     popax           ; fd
        cpx     #0
        bne     file
        cmp     #NEO_FD_FIRST
        bcs     file

; Console

loop:   lda     ptr2
        ora     ptr2+1
        beq     done

        lda     (ptr1)
        cmp     #$0A            ; '\n'?
        bne     out
        lda     #NEO_CH_ENTER
out:    jsr     neo_putc

        inc     ptr1
        bne     :+
        inc     ptr1+1
:       lda     ptr2
        bne     :+
        dec     ptr2+1
:       dec     ptr2
        bra     loop

done:   lda     ptr3
        ldx     ptr3+1
        rts

; File

file:   jsr     neo_chan
        bcc     :+
        lda     #EBADF
        jmp     ___directerrno

:       neo_wait
        sty     NEO_PARAMETERS
        lda     neo_fdtab,y     ; O_APPEND: seek to the end first
        and     #NEO_FD_APPEND
        beq     :+
        neo_call NEO_GROUP_FILEIO, NEO_FIO_SIZE
        neo_wait                ; Params[1..4] = size, Params[0] = channel
        lda     NEO_ERROR
        bne     error
        neo_call NEO_GROUP_FILEIO, NEO_FIO_SEEK
        neo_wait
        lda     NEO_ERROR
        bne     error

:       lda     ptr1
        sta     NEO_PARAMETERS+1
        lda     ptr1+1
        sta     NEO_PARAMETERS+2
        lda     ptr3
        sta     NEO_PARAMETERS+3
        lda     ptr3+1
        sta     NEO_PARAMETERS+4
        neo_call NEO_GROUP_FILEIO, NEO_FIO_WRITE
        neo_wait
        lda     NEO_ERROR
        bne     error
        lda     NEO_PARAMETERS+3
        ldx     NEO_PARAMETERS+4
        rts

error:  jmp     ___mappederrno

.endproc
