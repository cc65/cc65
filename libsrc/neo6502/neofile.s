;
; File handle helpers for the Neo6502
;
; File descriptors 0-2 are the console. Descriptors 3 to 3+NEO_FIO_CHANNELS-1
; are files, using firmware channel fd-3.
;
; neo_fdtab   - One flag byte per channel (NEO_FD_OPEN, NEO_FD_APPEND)
; neo_namebuf - 256 byte buffer for a length-prefixed file name
; neo_chan    - A/X = fd. Returns carry clear and the channel in Y if fd is
;               an open file, otherwise carry set. Clobbers A.
; neo_pstr    - Copy the C string in A/X to a length-prefixed string at ptr2.
;               Returns carry set if it is longer than 255 characters.
;               Uses ptr1 and Y.
; neo_namecall - A/X = C string, Y = File I/O function. Copies the name to
;               neo_namebuf, points Params[0,1] at it and makes the call.
;               Returns the firmware error code in A, with the flags set.
;               Uses ptr1 and ptr2.
;
; unsigned char __fastcall__ neo_setname (const char* name);
;               Copies the name to neo_namebuf for C code. Returns 0, or
;               NEO_FIOERR_INVALID_NAME if it is too long.
;

        .export         neo_fdtab, neo_namebuf, neo_chan, neo_pstr
        .export         neo_namecall, _neo_setname
        .export         _neo_namebuf    ; For C code
        .importzp       ptr1, ptr2

        .include        "neo6502.inc"

NEO_FD_OPEN     = $80           ; Keep in sync with neofile.inc
NEO_FD_FIRST    = 3

.proc   neo_chan

        cpx     #0
        bne     bad
        sec
        sbc     #NEO_FD_FIRST
        bcc     bad             ; fd 0-2 is the console
        cmp     #NEO_FIO_CHANNELS
        bcs     bad
        tay                     ; Carry is clear here
        lda     neo_fdtab,y
        and     #NEO_FD_OPEN
        beq     bad
        rts

bad:    sec
        rts

.endproc

.proc   neo_pstr

        sta     ptr1
        stx     ptr1+1
        ldy     #0
loop:   lda     (ptr1),y
        beq     done
        iny
        sta     (ptr2),y
        bne     loop
        sec                     ; More than 255 characters
        rts

done:   tya
        sta     (ptr2)          ; Length
        clc
        rts

.endproc

.proc   _neo_setname

        ldy     #<neo_namebuf
        sty     ptr2
        ldy     #>neo_namebuf
        sty     ptr2+1
        jsr     neo_pstr
        ldx     #0
        lda     #0
        bcc     :+
        lda     #NEO_FIOERR_INVALID_NAME
:       rts

.endproc

.proc   neo_namecall

        phy
        jsr     _neo_setname
        ply
        cmp     #0
        bne     done
        neo_wait
        lda     #<neo_namebuf
        sta     NEO_PARAMETERS
        lda     #>neo_namebuf
        sta     NEO_PARAMETERS+1
        sty     NEO_FUNCTION
        lda     #NEO_GROUP_FILEIO
        sta     NEO_COMMAND
        neo_wait
        lda     NEO_ERROR
done:   rts

.endproc

.bss

neo_fdtab:      .res    NEO_FIO_CHANNELS
neo_namebuf:
_neo_namebuf:   .res    256
