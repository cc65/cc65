;
; Name of the standard TGI driver
;
; const char tgi_stddrv[];
;

        .export         _tgi_stddrv

.rodata

_tgi_stddrv:    .asciiz "neo320-16.tgi"
