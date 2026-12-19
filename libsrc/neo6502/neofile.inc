;
; Internal definitions for the Neo6502 file functions (see neofile.s)
;

        .import         neo_fdtab, neo_namebuf, neo_chan, neo_pstr
        .import         neo_namecall, _neo_setname

; Flags in neo_fdtab
NEO_FD_OPEN     = $80
NEO_FD_APPEND   = $40

; First file descriptor that is a file (0-2 are the console)
NEO_FD_FIRST    = 3
