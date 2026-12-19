;
; int open (const char* name, int flags, ...);
;
; Opens a file on the first free firmware channel. The firmware has no
; separate create or truncate flags, so they are mapped onto its open modes:
;
;   O_TRUNC (with O_CREAT)      mode 3 (create or truncate, read/write)
;   O_TRUNC (without O_CREAT)   mode 3, if the file exists
;   O_CREAT | O_EXCL            mode 3, if the file does not exist
;   O_CREAT                     the O_RDONLY/O_WRONLY/O_RDWR mode, or mode 3
;                               if the file does not exist
;   otherwise                   the O_RDONLY/O_WRONLY/O_RDWR mode
;
; O_APPEND moves to the end of the file before every write.
;

        .export         _open
        .import         addysp, popax
        .import         ___directerrno, ___mappederrno
        .importzp       ptr2, tmp1, tmp2, tmp3

        .include        "errno.inc"
        .include        "fcntl.inc"
        .include        "neo6502.inc"
        .include        "neofile.inc"

.proc   _open

        dey                     ; Drop the optional mode argument
        dey
        dey
        dey
        jsr     addysp
        jsr     popax
        sta     tmp1            ; flags

; Find a free channel

        ldy     #0
find:   lda     neo_fdtab,y
        beq     found
        iny
        cpy     #NEO_FIO_CHANNELS
        bne     find
        jsr     popax           ; Drop name
        lda     #EMFILE
        jmp     ___directerrno

found:  sty     tmp2            ; channel

; Copy the name into the name buffer

        lda     #<neo_namebuf
        sta     ptr2
        lda     #>neo_namebuf
        sta     ptr2+1
        jsr     popax
        jsr     neo_pstr
        bcc     :+
        lda     #EINVAL         ; Name too long
        jmp     ___directerrno

; Work out the firmware open mode

:       lda     tmp1
        and     #O_RDWR         ; Access mode: 1, 2 or 3
        bne     :+
        lda     #EINVAL
        jmp     ___directerrno
:       sec
        sbc     #1
        sta     tmp3            ; Mode 0, 1 or 2

        lda     tmp1
        and     #O_TRUNC
        beq     notrunc
        lda     tmp1
        and     #O_CREAT
        bne     create
        jsr     stat            ; O_TRUNC alone: the file must exist
        bne     error
        bra     create

notrunc:
        lda     tmp1
        and     #(O_CREAT | O_EXCL)
        cmp     #(O_CREAT | O_EXCL)
        bne     plain
        jsr     stat            ; O_EXCL: the file must not exist
        bne     create
        lda     #EEXIST
        jmp     ___directerrno

plain:  jsr     fopen
        beq     opened
        tax                     ; Save the error
        lda     tmp1
        and     #O_CREAT
        beq     error2
        phx                     ; O_CREAT: create the file if it doesn't
        jsr     stat            ; exist (don't rely on the error code, the
        plx                     ; emulator doesn't report NO_FILE)
        cmp     #0
        beq     error2          ; It exists, so report the open error

create: lda     #NEO_FIOMODE_CREATE
        sta     tmp3
        jsr     fopen
        bne     error

; Mark the channel as open and return its fd

opened: ldy     tmp2
        lda     tmp1
        and     #O_APPEND
        beq     :+
        lda     #NEO_FD_APPEND
:       ora     #NEO_FD_OPEN
        sta     neo_fdtab,y
        tya
        clc
        adc     #NEO_FD_FIRST
        ldx     #0
        rts

error2: txa
error:  jmp     ___mappederrno

; Open channel tmp2 in mode tmp3. Returns the error code in A, flags set.

fopen:  neo_wait
        lda     tmp2
        sta     NEO_PARAMETERS
        lda     #<neo_namebuf
        sta     NEO_PARAMETERS+1
        lda     #>neo_namebuf
        sta     NEO_PARAMETERS+2
        lda     tmp3
        sta     NEO_PARAMETERS+3
        neo_call NEO_GROUP_FILEIO, NEO_FIO_OPEN
        bra     result

; Look up the name. Returns the error code in A, flags set (0 = file exists).

stat:   neo_wait
        lda     #<neo_namebuf
        sta     NEO_PARAMETERS
        lda     #>neo_namebuf
        sta     NEO_PARAMETERS+1
        neo_call NEO_GROUP_FILEIO, NEO_FIO_STAT
result: neo_wait
        lda     NEO_ERROR
        rts

.endproc
