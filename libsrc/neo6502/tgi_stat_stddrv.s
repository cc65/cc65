;
; Address of the static standard TGI driver
;
; const void tgi_static_stddrv[];
;

        .export         _tgi_static_stddrv
        .import         _neo320_16_tgi

_tgi_static_stddrv := _neo320_16_tgi
