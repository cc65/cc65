;
; unsigned char __fastcall__ _sysrename (const char* oldname,
;                                         const char* newname);
;
; Renames a file, possibly moving it to another directory. Returns a firmware
; error code.
;

        .export         __sysrename
        .import         popax
        .importzp       ptr2

        .include        "neo6502.inc"
        .include        "neofile.inc"

.proc   __sysrename

        ldy     #<newname
        sty     ptr2
        ldy     #>newname
        sty     ptr2+1
        jsr     neo_pstr
        bcs     toolong

        ldy     #<neo_namebuf
        sty     ptr2
        ldy     #>neo_namebuf
        sty     ptr2+1
        jsr     popax
        jsr     neo_pstr
        bcs     toolong2

        neo_wait
        lda     #<neo_namebuf
        sta     NEO_PARAMETERS
        lda     #>neo_namebuf
        sta     NEO_PARAMETERS+1
        lda     #<newname
        sta     NEO_PARAMETERS+2
        lda     #>newname
        sta     NEO_PARAMETERS+3
        neo_call NEO_GROUP_FILEIO, NEO_FIO_RENAME
        neo_wait
        lda     NEO_ERROR
        rts

toolong:
        jsr     popax           ; Drop oldname
toolong2:
        lda     #NEO_FIOERR_INVALID_NAME
        rts

.endproc

.bss

newname:        .res    256
