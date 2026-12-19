;
; unsigned char __fastcall__ _sysremove (const char* name);
;
; Deletes a file, or an empty directory. Returns a firmware error code.
;

        .export         __sysremove

        .include        "neo6502.inc"
        .include        "neofile.inc"

.proc   __sysremove

        ldy     #NEO_FIO_DELETE
        jmp     neo_namecall

.endproc
