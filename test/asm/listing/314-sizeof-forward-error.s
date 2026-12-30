; Sizes cannot be imported, even implicitly. A qualified name must
; not fall back to a symbol in the parent scope.
        .autoimport on
        .word   .sizeof(missing)
        .word   .sizeof(inner::item)
.scope  inner
.endscope
item:   .byte   0
