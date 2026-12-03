;
; NEO executable header for the Neo6502 (Morpheus firmware).
;
; A single load block holding the whole program image, which executes from
; its first byte once loaded. See "NEO Load file format" in the Neo6502
; documentation. The header is written to the output file only; it does not
; occupy Neo6502 memory.
;

        .export         __EXEHDR__ : absolute = 1       ; Linker referenced
        .import         __MAIN_START__, __MAIN_LAST__   ; Linker generated

        .segment        "EXEHDR"

        .byte   $03, "NEO"                      ; Magic
        .byte   $00, $00                        ; Minimum firmware major.minor
        .addr   __MAIN_START__                  ; Execute address
        .byte   $00                             ; Control: no further blocks
        .addr   __MAIN_START__                  ; Load address
        .word   __MAIN_LAST__ - __MAIN_START__  ; Load size
        .asciiz "cc65"                          ; Comment (keep it short, the
                                                ; firmware buffer is 32 bytes)

; neo6502.cfg places BSS over ONCE, so ONCE must exist even in programs
; (e.g. pure assembly) that don't otherwise use it.

        .segment        "ONCE"
