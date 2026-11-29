;
; int __fastcall__ __osmaperrno (unsigned char oserror);
;
; Maps a firmware file I/O error code (see NEO_FIOERR_* in neo6502.inc) to
; an errno value.
;

        .include        "errno.inc"
        .include        "neo6502.inc"

        .export         ___osmaperrno

.proc   ___osmaperrno

        ldx     #(maptable_end - maptable - 2)
loop:   cmp     maptable,x
        beq     found
        dex
        dex
        bpl     loop
        lda     #<EUNKNOWN
        bra     done

found:  lda     maptable+1,x
done:   ldx     #0
        rts

.endproc

.rodata

maptable:
        .byte   NEO_FIOERR_EOF,             EIO
        .byte   NEO_FIOERR_UNIMPLEMENTED,   ENOSYS
        .byte   NEO_FIOERR_NO_FILE,         ENOENT
        .byte   NEO_FIOERR_NO_PATH,         ENOENT
        .byte   NEO_FIOERR_INVALID_DRIVE,   ENODEV
        .byte   NEO_FIOERR_INVALID_NAME,    EINVAL
        .byte   NEO_FIOERR_INVALID_PARAM,   EINVAL
        .byte   NEO_FIOERR_DENIED,          EACCES
        .byte   NEO_FIOERR_EXIST,           EEXIST
        .byte   NEO_FIOERR_INVALID_OBJECT,  EINVAL
        .byte   NEO_FIOERR_WRITE_PROTECT,   EACCES
        .byte   NEO_FIOERR_LOCKED,          EBUSY
        .byte   NEO_FIOERR_DISK_ERR,        EIO
        .byte   NEO_FIOERR_INT_ERR,         EIO
        .byte   NEO_FIOERR_NOT_READY,       ENODEV
        .byte   NEO_FIOERR_NOT_ENABLED,     ENODEV
        .byte   NEO_FIOERR_NO_FILESYSTEM,   ENODEV
        .byte   NEO_FIOERR_NOT_ENOUGH_CORE, ENOMEM
        .byte   NEO_FIOERR_TOO_MANY_FILES,  EMFILE
maptable_end:
