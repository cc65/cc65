;
; unsigned char __fastcall__ _sysrmdir (const char* name);
;
; Removes an empty directory. The firmware's delete call also deletes files,
; so check that the name is a directory first. Returns a firmware error code.
;

        .export         __sysrmdir

        .include        "neo6502.inc"
        .include        "neofile.inc"

.proc   __sysrmdir

        ldy     #NEO_FIO_STAT
        jsr     neo_namecall
        bne     done
        lda     NEO_PARAMETERS+4
        and     #NEO_ATTR_DIR
        bne     :+
        lda     #NEO_FIOERR_INVALID_PARAM       ; Not a directory
        rts

:       neo_wait
        lda     #<neo_namebuf   ; The stat call overwrote Params[0,1]
        sta     NEO_PARAMETERS
        lda     #>neo_namebuf
        sta     NEO_PARAMETERS+1
        neo_call NEO_GROUP_FILEIO, NEO_FIO_DELETE
        neo_wait
        lda     NEO_ERROR
done:   rts

.endproc
