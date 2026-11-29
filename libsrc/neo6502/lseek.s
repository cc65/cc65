;
; off_t __fastcall__ lseek (int fd, off_t offset, int whence);
;

        .export         _lseek
        .import         incsp6
        .import         ___directerrno, ___mappederrno
        .importzp       c_sp, sreg, tmp1

        .include        "errno.inc"
        .include        "stdio.inc"
        .include        "neo6502.inc"
        .include        "neofile.inc"

.proc   _lseek

        cpx     #0
        beq     :+
inval:  lda     #EINVAL
direct: jsr     ___directerrno
        bra     fail
mapped: jsr     ___mappederrno
fail:   sta     sreg            ; Return -1L
        sta     sreg+1
        jmp     incsp6

:       sta     tmp1            ; whence

        ldy     #5              ; fd
        lda     (c_sp),y
        tax
        dey
        lda     (c_sp),y
        cpx     #0
        bne     file
        cmp     #NEO_FD_FIRST
        bcs     file
        lda     #ESPIPE         ; The console can't seek
        bra     direct

file:   jsr     neo_chan
        bcc     :+
        lda     #EBADF
        bra     direct

; Get the base position into Params[1..4]

:       neo_wait
        sty     NEO_PARAMETERS
        lda     tmp1
        cmp     #SEEK_SET
        beq     set
        cmp     #SEEK_CUR
        beq     cur
        cmp     #SEEK_END
        beq     :+
        jmp     inval
:
        lda     #NEO_FIO_SIZE
        bra     call
cur:    lda     #NEO_FIO_TELL
call:   sta     NEO_FUNCTION
        lda     #NEO_GROUP_FILEIO
        sta     NEO_COMMAND
        neo_wait
        lda     NEO_ERROR
        beq     add
        jmp     mapped

set:    stz     NEO_PARAMETERS+1
        stz     NEO_PARAMETERS+2
        stz     NEO_PARAMETERS+3
        stz     NEO_PARAMETERS+4

; Add the offset

add:    clc
        ldy     #0
        lda     NEO_PARAMETERS+1
        adc     (c_sp),y
        sta     NEO_PARAMETERS+1
        iny
        lda     NEO_PARAMETERS+2
        adc     (c_sp),y
        sta     NEO_PARAMETERS+2
        iny
        lda     NEO_PARAMETERS+3
        adc     (c_sp),y
        sta     NEO_PARAMETERS+3
        iny
        lda     NEO_PARAMETERS+4
        adc     (c_sp),y
        sta     NEO_PARAMETERS+4
        bpl     :+
        jmp     inval           ; Before the start of the file
:
; Seek there (Params[0..4] are already set up)

        neo_call NEO_GROUP_FILEIO, NEO_FIO_SEEK
        neo_wait
        lda     NEO_ERROR
        beq     :+
        jmp     mapped
:
        lda     NEO_PARAMETERS+3
        sta     sreg
        lda     NEO_PARAMETERS+4
        sta     sreg+1
        lda     NEO_PARAMETERS+1
        ldx     NEO_PARAMETERS+2
        jmp     incsp6

.endproc
