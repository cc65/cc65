;
; unsigned char __fastcall__ _sysremove (const char* name);
;
; Deletes a file, or an empty directory. Returns a firmware error code.
;

        .export         __sysremove
        .importzp       ptr2

        .include        "neo6502.inc"
        .include        "neofile.inc"

.proc   __sysremove

        ldy     #<neo_namebuf
        sty     ptr2
        ldy     #>neo_namebuf
        sty     ptr2+1
        jsr     neo_pstr
        bcc     :+
        lda     #NEO_FIOERR_INVALID_NAME
        rts

:       neo_wait
        lda     #<neo_namebuf
        sta     NEO_PARAMETERS
        lda     #>neo_namebuf
        sta     NEO_PARAMETERS+1
        neo_call NEO_GROUP_FILEIO, NEO_FIO_DELETE
        neo_wait
        lda     NEO_ERROR
        rts

.endproc
