;
; unsigned char __fastcall__ _syschdir (const char* name);
;
; Changes the current directory, then updates __cwd for getcwd(). Returns a
; firmware error code.
;

        .export         __syschdir
        .import         initcwd

        .include        "neo6502.inc"
        .include        "neofile.inc"

.proc   __syschdir

        ldy     #NEO_FIO_CHDIR
        jsr     neo_namecall
        bne     done
        jsr     initcwd
        lda     #0
done:   rts

.endproc
