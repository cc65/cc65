; Same as 314-div-mod-overflow.s, but with values that are only known at the
; end of the assembly, which uses another code path.

        .byte   <(num / den)
        .byte   <(num .mod den)

num = ~(~0 >> 1)
den = -1
