;
; unsigned char __cdecl__ _sysmkdir (const char* name, ...);
;
; Creates a directory. The mode argument is ignored. Returns a firmware error
; code.
;

        .export         __sysmkdir
        .import         addysp, popax

        .include        "neo6502.inc"
        .include        "neofile.inc"

.proc   __sysmkdir

        dey                     ; Drop everything but the name
        dey
        jsr     addysp
        jsr     popax
        ldy     #NEO_FIO_MKDIR
        jmp     neo_namecall

.endproc
