; Dividing the most negative value by -1 has no representable result. This
; used to crash ca65 (SIGFPE), now it is an error like a division by zero.
; The most negative value is written so that it doesn't depend on the size
; of a long on the host.

min = ~(~0 >> 1)

        .byte   <(min / -1)
        .byte   <(min .mod -1)

; Values close to the limit are fine
        .byte   <((min + 1) / -1)
        .byte   <((min + 1) .mod -1)
        .byte   <(min / 1)
