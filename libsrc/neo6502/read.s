;
; int __fastcall__ read (int fd, void* buf, unsigned count);
;
; Files are read with the firmware's File Read call.
;
; The console (fd 0-2) reads a line from the keyboard. Characters are echoed,
; Backspace deletes the last one, and Enter ends the line, which is returned
; with a trailing '\n'. Returns early if the buffer fills up.
;

        .export         _read
        .import         popax, popptr1, neo_putc, neo_getc
        .import         ___directerrno, ___mappederrno
        .importzp       ptr1, ptr2, ptr3

        .include        "errno.inc"
        .include        "neo6502.inc"
        .include        "neofile.inc"

.proc   _read

        sta     ptr2            ; Space left in the buffer
        stx     ptr2+1
        jsr     popptr1         ; Buffer address
        jsr     popax           ; fd
        cpx     #0
        bne     file
        cmp     #NEO_FD_FIRST
        bcs     file

; Console

        stz     ptr3            ; Bytes read
        stz     ptr3+1

next:   lda     ptr2            ; Buffer full?
        ora     ptr2+1
        beq     done

        jsr     getkey
        cmp     #NEO_CH_ENTER
        beq     eol
        cmp     #NEO_CH_BACKSPACE
        beq     bs
        cmp     #' '            ; Ignore other control codes
        bcc     next
        cmp     #$7F
        bcs     next
        jsr     neo_putc        ; Echo
        jsr     store
        bra     next

bs:     lda     ptr3            ; Nothing to delete?
        ora     ptr3+1
        beq     next
        lda     ptr1            ; Step back one character
        bne     :+
        dec     ptr1+1
:       dec     ptr1
        lda     ptr3
        bne     :+
        dec     ptr3+1
:       dec     ptr3
        inc     ptr2
        bne     :+
        inc     ptr2+1
:       lda     #NEO_CH_BACKSPACE
        jsr     neo_putc
        bra     next

eol:    jsr     neo_putc        ; A = Enter, moves to the next line
        lda     #$0A            ; Return it as '\n'
        jsr     store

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
        lda     ptr1
        sta     NEO_PARAMETERS+1
        lda     ptr1+1
        sta     NEO_PARAMETERS+2
        lda     ptr2
        sta     NEO_PARAMETERS+3
        lda     ptr2+1
        sta     NEO_PARAMETERS+4
        neo_call NEO_GROUP_FILEIO, NEO_FIO_READ
        neo_wait
        lda     NEO_ERROR
        beq     :+
        cmp     #NEO_FIOERR_EOF ; End of file: return 0
        beq     :+
        jmp     ___mappederrno
:       lda     NEO_PARAMETERS+3
        ldx     NEO_PARAMETERS+4
        rts

; Store A in the buffer and advance

store:  sta     (ptr1)
        inc     ptr1
        bne     :+
        inc     ptr1+1
:       inc     ptr3
        bne     :+
        inc     ptr3+1
:       lda     ptr2
        bne     :+
        dec     ptr2+1
:       dec     ptr2
        rts

; Wait for a key, showing a reversed cursor block meanwhile

getkey: lda     #NEO_CH_REVERSE
        jsr     neo_putc
        jsr     neo_getc
        pha
        lda     #NEO_CH_REVERSE
        jsr     neo_putc
        pla
        rts

.endproc
