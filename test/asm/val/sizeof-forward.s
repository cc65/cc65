; #478: A caller can use the size of a procedure defined alongside it.
        .export _main

.proc   _main
        ldy     #.sizeof(packet)
        cpy     #2
        bne     failed
        dey
        lda     packet,y
        eor     #$43
        ldx     #0
        rts
failed: lda     #1
        ldx     #0
        rts
.endproc

size    = .sizeof(packet)
.proc   packet
        .byte   $42
        .byte   $43
.endproc
        .if size <> 2
        .error  "procedure size should be known after .endproc"
        .endif

; A member reference creates a scope before its definition. The scope
; size takes precedence over the zero-byte label on the preceding line.
        .assert .sizeof(::table::item) = 2, error, "wrong member size"
length  = .sizeof(table)
table:
.scope  table
item:   .word   0
.endscope
        .assert length = .sizeof(table), error, "inconsistent scope size"

; The size lookup must not hide an existing reference in the parent.
        .word   data
.scope  inner
        .assert .referenced(data), error, "missing parent reference"
count   = .sizeof(data)
        .assert .referenced(data), error, "size lookup hid parent reference"
data:   .byte   0
        .assert count = 1, error, "wrong local size"
.endscope
data:   .word   0

; A zero-page declaration is no indication of the size of a local label.
        .globalzp block
.scope  code
        lda     .sizeof(block)
block:  .res    $102
.endscope
