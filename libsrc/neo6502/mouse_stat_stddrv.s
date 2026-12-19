;
; Address of the static standard mouse driver
;
; const void mouse_static_stddrv[];
;

        .export         _mouse_static_stddrv
        .import         _neo6502_std_mou

_mouse_static_stddrv := _neo6502_std_mou
