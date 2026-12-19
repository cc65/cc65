;
; initcwd - Copy the firmware's current directory into __cwd
;
; Called at startup (as a constructor) and by chdir(). The firmware writes a
; length-prefixed string, so it is read into __cwd and then moved down a byte.
;

        .export         initcwd
        .import         __cwd, __cwd_buf_size

        .include        "neo6502.inc"

.code

.proc   initcwd

        neo_wait
        lda     #<__cwd
        sta     NEO_PARAMETERS
        lda     #>__cwd
        sta     NEO_PARAMETERS+1
        lda     #<(__cwd_buf_size - 1)
        sta     NEO_PARAMETERS+2
        neo_call NEO_GROUP_FILEIO, NEO_FIO_GETCWD
        neo_wait
        ldy     #0
        lda     NEO_ERROR
        bne     done            ; No directory: leave it empty

loop:   lda     __cwd+1,y
        beq     done
        sta     __cwd,y
        iny
        cpy     #<(__cwd_buf_size - 1)
        bne     loop

done:   lda     #0
        sta     __cwd,y
        rts

.endproc
