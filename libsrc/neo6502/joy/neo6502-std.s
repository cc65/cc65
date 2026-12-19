;
; Standard joystick driver for the Neo6502
;
; Joystick 0 is the firmware's default controller: the keyboard (cursor keys
; or WASD, with ZXCV or OPKL as buttons) and all gamepads together.
; Joysticks 1-4 are the USB gamepads, one each.
;
; The firmware returns the buttons as Y X B A Down Up Right Left (bit 7 to
; bit 0), with 1 meaning pressed. They are returned unchanged; neo6502.h
; defines the JOY_xxx_MASK values to match.
;

        .include        "joy-kernel.inc"
        .include        "joy-error.inc"
        .include        "neo6502.inc"

        .macpack        module

; ------------------------------------------------------------------------
; Header. Includes jump table

        module_header   _neo6502_std_joy

; Driver signature

        .byte   $6A, $6F, $79           ; ASCII "joy"
        .byte   JOY_API_VERSION         ; Driver API version number

; Library reference

        .addr   $0000

; Jump table.

        .addr   INSTALL
        .addr   UNINSTALL
        .addr   COUNT
        .addr   READ

; ------------------------------------------------------------------------
; Constants

JOY_COUNT       = 5             ; Default controller and 4 gamepads

; ------------------------------------------------------------------------

.code

; INSTALL routine. Is called after the driver is loaded into memory.
; Must return a JOY_ERR_xx code in a/x.

INSTALL:
        lda     #JOY_ERR_OK
        .assert JOY_ERR_OK = 0, error
        tax
;       rts                     ; Run into UNINSTALL instead

; UNINSTALL routine. Is called before the driver is removed from memory.

UNINSTALL:
        rts

; COUNT: Return the total number of possible joysticks in a/x.

COUNT:  lda     #<JOY_COUNT
        ldx     #>JOY_COUNT
        rts

; READ: Read a particular joystick passed in A. Returns the buttons in A,
; and 0 for a gamepad that isn't plugged in.

READ:   tay
        neo_wait
        tya
        bne     pad
        neo_call NEO_GROUP_CONTROLLER, NEO_CTL_READDEFAULT
        bra     result

pad:    sta     NEO_PARAMETERS
        neo_call NEO_GROUP_CONTROLLER, NEO_CTL_READ
result: neo_wait
        lda     NEO_ERROR
        bne     none
        lda     NEO_PARAMETERS
        ldx     #0
        rts

none:   lda     #0
        tax
        rts
