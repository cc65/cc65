;
; Name of the standard joystick driver
;
; const char joy_stddrv[];
;

        .export         _joy_stddrv

.rodata

_joy_stddrv:    .asciiz "neo6502-std.joy"
