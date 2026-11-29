;
; int __fastcall__ __osmaperrno (unsigned char oserror);
; /* Map a system specific error into a system independent code */
;
; Nothing in the Neo6502 library reports OS errors yet.
;

        .include        "errno.inc"
        .export         ___osmaperrno

.proc   ___osmaperrno

        lda     #<EUNKNOWN
        ldx     #>EUNKNOWN
        rts

.endproc
