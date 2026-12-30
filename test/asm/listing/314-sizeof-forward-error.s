; A qualified reference cannot fall back to a symbol in the parent scope.
        .word   .sizeof(inner::item)
.scope  inner
.endscope
item:   .byte   0
