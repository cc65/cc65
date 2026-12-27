; A forward .sizeof must agree with the size at .endproc (#478).

        .export _main
_main:
        ldy     #.sizeof(packet)
        tya
        eor     #2
        ldx     #0
        rts

.proc   packet
        .byte   $42, $43
.endproc

; A reference to the label can precede the size query.
        .word   routine
length = .sizeof(routine)
.proc   routine
        rts
.endproc
        .assert length = .sizeof(routine), error, "wrong procedure size"

; Referencing a member first creates a scope for the future procedure.
        .word   outer::member
count = .sizeof(outer)
.proc   outer
member: .byte   .sizeof(data)
data:   .word   0
.endproc
        .assert count = 3, error, "wrong size after member reference"

; A visible scope still takes precedence over a label of the same name.
both:   .byte   0
.scope  both
        .word   0
.endscope
        .assert .sizeof(both) = 2, error, "scope lost precedence"

; An unresolved outer symbol must not capture a local forward reference.
        .word   pending
.scope  inner
localSize = .sizeof(pending)
pending: .byte  0
        .assert localSize = 1, error, "wrong local size"
.endscope
pending: .word  0
