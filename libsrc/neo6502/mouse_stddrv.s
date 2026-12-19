;
; Name of the standard mouse driver
;
; const char mouse_stddrv[];
;

        .export         _mouse_stddrv

.rodata

_mouse_stddrv:  .asciiz "neo6502-std.mou"
