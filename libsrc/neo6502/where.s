;
; unsigned char wherex (void);
; unsigned char wherey (void);
;
; neo_getcursor - Internal: returns x in A and y in X
;

        .export         _wherex, _wherey, neo_getcursor

        .include        "neo6502.inc"

neo_getcursor:
        neo_wait
        neo_call NEO_GROUP_CONSOLE, NEO_CON_GETCURSOR
        neo_wait
        lda     NEO_PARAMETERS+0
        ldx     NEO_PARAMETERS+1
        rts

_wherex:
        jsr     neo_getcursor
        ldx     #0
        rts

_wherey:
        jsr     neo_getcursor
        txa
        ldx     #0
        rts
