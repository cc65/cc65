; #478: A caller can use the size of a procedure defined alongside it.
        .export _main
        .importzp ptr1

; An unknown size must stay nonconstant even inside another expression.
        .assert .const(packet) = 0, error, "forward symbol is constant"
        .assert .const(.sizeof(packet)) = 0, error, "forward size is constant"
        .assert .const(.max(packet, 0) = 0) = 0, error, "constant maximum"
        .assert .const(.max(.sizeof(packet), 0)) = 0, error, "constant size"

; The linker must use the exported size of ptr1, not its address width.
        .assert .sizeof(ptr1) = 2, lderror, "wrong imported size"
        .assert .bank(_main + .sizeof(ptr1)) = $23, lderror, "wrong bank"
.proc   _main
        lda     #.max(.sizeof(ptr1), 1)
        cmp     #2
        bne     failed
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
        .assert .const(.sizeof(packet)), error, "size still unknown"
        .if size <> 2
        .error  "procedure size should be known after .endproc"
        .endif

; A member reference creates a scope before its definition. The scope
; size takes precedence over the zero-byte label on the preceding line.
        .assert .sizeof(::table::item) = 2, error, "wrong member size"
length  = .sizeof(table)
table:
        .assert length = 2, error, "prematurely folded label size"
.scope  table
item:   .word   0
.endscope
        .assert length = .sizeof(table), error, "inconsistent scope size"

; The forward size refers to the local definition, even if there is
; an earlier reference to a symbol in the parent scope.
        .word   data
.scope  inner
count   = .sizeof(data)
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
