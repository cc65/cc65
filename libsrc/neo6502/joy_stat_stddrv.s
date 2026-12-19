;
; Address of the static standard joystick driver
;
; const void joy_static_stddrv[];
;

        .export         _joy_static_stddrv
        .import         _neo6502_std_joy

_joy_static_stddrv := _neo6502_std_joy
