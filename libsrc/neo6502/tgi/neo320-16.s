;
; Graphics driver for the Neo6502: 320x240 pixels, 16 colours
;
; Drawing goes through the firmware's graphics API (group 5). The console
; shares the same screen, so INIT and DONE clear it.
;
; The TGI palette maps the 16 TGI colours to firmware colour numbers. The
; default palette is the firmware's first 16 colours (see COLOR_xxx in
; neo6502.h).
;

        .include        "zeropage.inc"

        .include        "tgi-kernel.inc"
        .include        "tgi-error.inc"
        .include        "neo6502.inc"

        .macpack        module

; ------------------------------------------------------------------------
; Header. Includes jump table and constants.

        module_header   _neo320_16_tgi

; First part of the header is a structure that has a signature,
; and defines the capabilities of the driver.

        .byte   $74, $67, $69           ; ASCII "tgi"
        .byte   TGI_API_VERSION         ; TGI API version number
        .addr   $0000                   ; Library reference
        .word   320                     ; X resolution
        .word   240                     ; Y resolution
        .byte   16                      ; Number of drawing colors
        .byte   1                       ; Number of screens available
        .byte   6                       ; System font X size
        .byte   8                       ; System font Y size
        .word   $0100                   ; Aspect ratio (square pixels)
        .byte   0                       ; TGI driver flags

; Next comes the jump table. All entries must be valid.

        .addr   INSTALL
        .addr   UNINSTALL
        .addr   INIT
        .addr   DONE
        .addr   GETERROR
        .addr   CONTROL
        .addr   CLEAR
        .addr   SETVIEWPAGE
        .addr   SETDRAWPAGE
        .addr   SETCOLOR
        .addr   SETPALETTE
        .addr   GETPALETTE
        .addr   GETDEFPALETTE
        .addr   SETPIXEL
        .addr   GETPIXEL
        .addr   LINE
        .addr   BAR
        .addr   TEXTSTYLE
        .addr   OUTTEXT

; ------------------------------------------------------------------------
; Data

; Variables mapped to the zero-page segment variables. Some of these are
; used for passing parameters to the driver.

X1              := ptr1
Y1              := ptr2
X2              := ptr3
Y2              := ptr4

TEXT_MAX        = 80            ; Longest text drawn by OUTTEXT

.bss

palette:        .res    16      ; Firmware colour for each TGI colour
color:          .res    1       ; Firmware colour for drawing
text:           .res    TEXT_MAX + 1    ; Length-prefixed copy of the text

.data

error:          .byte   TGI_ERR_OK      ; Error code

.rodata

defpalette:     .byte   $00, $01, $02, $03, $04, $05, $06, $07
                .byte   $08, $09, $0A, $0B, $0C, $0D, $0E, $0F

.code

; ------------------------------------------------------------------------
; INSTALL routine. Is called after the driver is loaded into memory.
; Must set an error code: NO

INSTALL:
        ldx     #15
:       lda     defpalette,x
        sta     palette,x
        dex
        bpl     :-

; ------------------------------------------------------------------------
; UNINSTALL routine. Is called before the driver is removed from memory.
; Must set an error code: NO

UNINSTALL:
        rts

; ------------------------------------------------------------------------
; INIT: Changes an already installed device from text mode to graphics
; mode. The palette is set by the graphics kernel afterwards.
; Must set an error code: YES

INIT:   stz     error           ; TGI_ERR_OK
        stz     color

; ------------------------------------------------------------------------
; DONE: Switches back to text mode. The console shares the screen, so just
; clear it.
; Must set an error code: NO

DONE:   neo_wait
        neo_call NEO_GROUP_CONSOLE, NEO_CON_CLEARSCREEN
        rts

; ------------------------------------------------------------------------
; GETERROR: Return the error code in A, and clear it.

GETERROR:
        lda     error
        stz     error
        rts

; ------------------------------------------------------------------------
; CONTROL: Platform/driver specific entry point.
; Must set an error code: YES

CONTROL:
        lda     #TGI_ERR_INV_FUNC
        sta     error
        rts

; ------------------------------------------------------------------------
; CLEAR: Clear the screen to TGI colour 0.
; Must set an error code: NO

CLEAR:  ldx     palette
        sec                     ; Filled
        jsr     setmode
        stz     NEO_PARAMETERS
        stz     NEO_PARAMETERS+1
        stz     NEO_PARAMETERS+2
        stz     NEO_PARAMETERS+3
        lda     #<319
        sta     NEO_PARAMETERS+4
        lda     #>319
        sta     NEO_PARAMETERS+5
        lda     #239
        sta     NEO_PARAMETERS+6
        stz     NEO_PARAMETERS+7
        lda     #NEO_GFX_RECT
        jmp     gfx

; ------------------------------------------------------------------------
; SETVIEWPAGE, SETDRAWPAGE: There is only one page.
; Must set an error code: NO

SETVIEWPAGE:
SETDRAWPAGE:
        rts

; ------------------------------------------------------------------------
; SETCOLOR: Set the drawing color (in A). The new color already is checked
; to be in a valid range (0..maxcolor).
; Must set an error code: NO

SETCOLOR:
        tax
        lda     palette,x
        sta     color
        rts

; ------------------------------------------------------------------------
; SETPALETTE: Set the palette from the 16 bytes at ptr1: a firmware colour
; for each TGI colour.
; Must set an error code: YES

SETPALETTE:
        ldy     #15
:       lda     (ptr1),y
        sta     palette,y
        dey
        bpl     :-
        stz     error           ; TGI_ERR_OK
        rts

; ------------------------------------------------------------------------
; GETPALETTE: Return the current palette in X/A.
; GETDEFPALETTE: Return the default palette in X/A.
; Must set an error code: NO

GETPALETTE:
        lda     #<palette
        ldx     #>palette
        rts

GETDEFPALETTE:
        lda     #<defpalette
        ldx     #>defpalette
        rts

; ------------------------------------------------------------------------
; SETPIXEL: Draw one pixel at X1/Y1 with the current drawing color. The
; co-ordinates are always on the screen.
; Must set an error code: NO

SETPIXEL:
        jsr     setpoint
        lda     #NEO_GFX_PIXEL
        jmp     gfx

; ------------------------------------------------------------------------
; GETPIXEL: Read the color value of a pixel, and return it in X/A. The
; co-ordinates are always on the screen.

GETPIXEL:
        neo_wait
        jsr     coords1
        lda     #NEO_GFX_READPIXEL
        jsr     gfx
        neo_wait
        lda     NEO_PARAMETERS  ; Firmware colour, map back to a TGI colour
        ldx     #15
:       cmp     palette,x
        beq     found
        dex
        bpl     :-
        ldx     #0              ; Not in the palette: return it as it is
        rts

found:  txa
        ldx     #0
        rts

; ------------------------------------------------------------------------
; LINE: Draw a line from X1/Y1 to X2/Y2 using the current drawing color.
; The firmware doesn't draw the end point, so draw that separately.
; Must set an error code: NO

LINE:   jsr     setpoint
        jsr     coords2
        lda     #NEO_GFX_LINE
        jsr     gfx
        neo_wait
        lda     X2
        sta     NEO_PARAMETERS
        lda     X2+1
        sta     NEO_PARAMETERS+1
        lda     Y2
        sta     NEO_PARAMETERS+2
        lda     Y2+1
        sta     NEO_PARAMETERS+3
        lda     #NEO_GFX_PIXEL
        jmp     gfx

; ------------------------------------------------------------------------
; BAR: Draw a filled rectangle with the corners X1/Y1 and X2/Y2. The
; co-ordinates are always on the screen.
; Must set an error code: NO

BAR:    ldx     color
        sec                     ; Filled
        jsr     setmode
        jsr     coords1
        jsr     coords2
        lda     #NEO_GFX_RECT
        jmp     gfx

; ------------------------------------------------------------------------
; TEXTSTYLE: Not called by the graphics kernel, which handles the text
; style itself. The system font is always drawn unscaled and horizontal.
; Must set an error code: NO

TEXTSTYLE:
        rts

; ------------------------------------------------------------------------
; OUTTEXT: Output text at X1/Y1 (its top left corner) using the current
; color and text style. The text is a zero-terminated string at ptr3.
; Must set an error code: NO

OUTTEXT:
        ldy     #0
:       lda     (ptr3),y
        beq     :+
        sta     text+1,y
        iny
        cpy     #TEXT_MAX
        bne     :-
:       sty     text            ; Length

        ldx     color
        clc                     ; Transparent background
        jsr     setmode
        jsr     coords1
        lda     #<text
        sta     NEO_PARAMETERS+4
        lda     #>text
        sta     NEO_PARAMETERS+5
        lda     #NEO_GFX_TEXT
        jmp     gfx

; ------------------------------------------------------------------------
; Helpers

; Set the drawing colour, and put X1/Y1 into Params[0..3]

setpoint:
        ldx     color
        clc
        jsr     setmode
        bra     coords1

; Set the firmware's drawing mode: colour X, filled if carry is set. Leaves
; the firmware idle, so that the parameters for the next call can be set.

setmode:
        neo_wait
        stz     NEO_PARAMETERS          ; AND mask: replace the pixel
        stx     NEO_PARAMETERS+1        ; XOR mask: the colour
        lda     #0
        bcc     :+
        lda     #$FF
:       sta     NEO_PARAMETERS+2        ; Fill
        lda     #1
        sta     NEO_PARAMETERS+3        ; Text scale
        stz     NEO_PARAMETERS+4        ; No flipping
        neo_call NEO_GROUP_GRAPHICS, NEO_GFX_SETDEFAULTS
        neo_wait
        rts

; Put X1/Y1 into Params[0..3], X2/Y2 into Params[4..7]

coords1:
        lda     X1
        sta     NEO_PARAMETERS
        lda     X1+1
        sta     NEO_PARAMETERS+1
        lda     Y1
        sta     NEO_PARAMETERS+2
        lda     Y1+1
        sta     NEO_PARAMETERS+3
        rts

coords2:
        lda     X2
        sta     NEO_PARAMETERS+4
        lda     X2+1
        sta     NEO_PARAMETERS+5
        lda     Y2
        sta     NEO_PARAMETERS+6
        lda     Y2+1
        sta     NEO_PARAMETERS+7
        rts

; Start graphics function A (the parameters are already set)

gfx:    sta     NEO_FUNCTION
        lda     #NEO_GROUP_GRAPHICS
        sta     NEO_COMMAND
        rts
