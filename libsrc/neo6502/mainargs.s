;
; Set up argc and argv for main()
;
; Programs are loaded without a command line, so argc is 1 and argv[0] is
; an empty string.
;

        .constructor    initmainargs, 24
        .import         __argc, __argv

.segment        "ONCE"

.proc   initmainargs

        lda     #1
        sta     __argc
        lda     #<argv
        sta     __argv
        lda     #>argv
        sta     __argv+1
        rts

.endproc

.rodata

argv:   .addr   name
        .addr   $0000
name:   .byte   $00
