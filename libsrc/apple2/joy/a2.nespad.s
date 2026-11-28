;
; Joystick driver for the Apple ][ reading a NES/SNES gamepad connected
; to the game port. May be used multiple times when statically linked
; to the application.
;
; Converted from the cc65 a2.stdjoy.s paddle driver. The controller is
; accessed exactly like in https://github.com/misterblack1/a2nespad:
;
;   LATCH   -> AN0  ($C059 on / $C058 off), both controllers
;   CLOCK   -> AN1  ($C05B on / $C05A off), both controllers
;   DATA 1  -> PB2  ($C063 bit 7, active LOW)
;   DATA 2  -> $C060 bit 7 (cassette input / IIgs pin 9), active LOW
;
; Latching copies the button states into the 4021 shift registers which
; then deliver one button per clock rising edge, in this order:
;
;   NES:   A, B, Select, Start, Up, Down, Left, Right
;   SNES:  B, Y, Select, Start, Up, Down, Left, Right
;
; Two gamepads are supported, exactly like in padtest.asm. Both share
; LATCH and CLOCK, and each drives its own DATA line, so one latch/
; clock sweep reads both pads at once.
;
; Mapping to the cc65 Apple ][ joystick API (include/apple2.h):
;
;   A   (SNES: B) -> JOY_BTN_1
;   B   (SNES: Y) -> JOY_BTN_2
;   Up/Down/Left/Right -> corresponding direction masks
;   Select/Start are ignored
;

        .include        "joy-kernel.inc"
        .include        "joy-error.inc"
        .include        "apple2.inc"

        .macpack        module

; ------------------------------------------------------------------------

; Constants

AN0OFF          =   $C058           ; Game port annunciator 0: LATCH
AN0ON           =   $C059           ; (The annunciators aren't in apple2.inc)
AN1OFF          =   $C05A           ; Game port annunciator 1: CLOCK
AN1ON           =   $C05B

JOY_COUNT       =   2               ; Number of joysticks we support

; ------------------------------------------------------------------------

; Header. Includes jump table.

        .ifdef  __APPLE2ENH__
        module_header   _a2e_nespad_joy
        .else
        module_header   _a2_nespad_joy
        .endif

; Driver signature

        .byte   $6A, $6F, $79   ; "joy"
        .byte   JOY_API_VERSION ; Driver API version number

; Library reference

libref: .addr   $0000

; Jump table

        .addr   INSTALL
        .addr   UNINSTALL
        .addr   COUNT
        .addr   READ

; ------------------------------------------------------------------------

        .bss

ostype: .res    1               ; Machine type from get_ostype
value:  .res    1               ; Raw buttons as delivered by the shift register
temp:   .res    1               ; Scratch

; ------------------------------------------------------------------------

        .data

; INSTALL routine. Is called after the driver is loaded into memory. If
; possible, check if the hardware is present and determine the amount of
; memory available.
; Must return an JOY_ERR_xx code in a/x.
INSTALL:
        lda     libref
        ldx     libref+1
        sta     gettype+1
        stx     gettype+2
gettype:jsr     $0000
        sta     ostype

        ; The //c game connector provides neither AN0 nor AN1, so a
        ; NES/SNES gamepad cannot be connected. Machine types $4x are
        ; the //c family.

        bit     ostype          ; Bit 6 of machine type -> V flag
        bvc     ok              ; Not $4x: Not a //c
        lda     #JOY_ERR_NO_DEVICE
        ldx     #$00
        rts
ok:     lda     #JOY_ERR_OK
        .assert JOY_ERR_OK = 0, error
        tax
        ; Fall through

; UNINSTALL routine. Is called before the driver is removed from memory.
; Can do cleanup or whatever. Must not return anything.
UNINSTALL:
        rts

; ------------------------------------------------------------------------

        .code

; COUNT routine. Return the total number of available joysticks in a/x.
COUNT:
        lda     #JOY_COUNT      ; Two gamepads on the game port
        ldx     #>$0000
        rts

; READ routine. Read a particular joystick passed in A. Returns the
; button state in a/x with all bits set if the corresponding button is
; pressed (see include/apple2.h for the masks).
READ:

        ; Both gamepads share LATCH and CLOCK but drive their own DATA
        ; line. Select the requested one by patching the operand of the
        ; "lda datline" below.

        and     #$01            ; Fix gamepad number
        beq     selok           ; Gamepad 1: BUTN2 stays put
        lda     #<TAPEIN        ; Gamepad 2: Cassette input / PB3
        sta     datline+1
selok:

        ; Latch the button states into the shift registers

        lda     AN0ON           ; LATCH high: Load shift register
        lda     AN0OFF          ; LATCH low

        ; Shift out the eight buttons. The first read is done while
        ; CLOCK is low, every further button is shifted out by the
        ; rising edge of CLOCK.

        ldx     #8
loop:   lda     AN1OFF          ; CLOCK low: Current button on DATA
datline:lda     BUTN2           ; DATA (bit 7, active low)
        eor     #$80            ; Invert bit 7: Set if pressed
        asl                     ; Bit 7 -> carry
        ror     value           ; Insert into result
        lda     AN1ON           ; CLOCK high: Shift to next button
        dex
        bne     loop

        ; value now contains (bit 7 -> bit 0)
        ;
        ;   Right Left Down Up - - B A
        ;
        ; Rearrange to the cc65 Apple ][ layout
        ;
        ;   BTN_2 BTN_1 DOWN UP RIGHT LEFT - -

        lda     value
        and     #%11000000      ; Right/Left at bit 7/6
        lsr
        lsr
        lsr
        lsr                     ; Right/Left at bit 3/2
        sta     temp

        lda     value
        and     #%00110000      ; Down/Up already at bit 5/4
        ora     temp            ; Right/Left/Down/Up complete
        sta     temp

        lda     value
        and     #%00000011      ; B/A at bit 1/0
        asl
        asl
        asl
        asl
        asl
        asl                     ; B/A at bit 7/6
        ora     temp            ; Complete button state
        ldx     #>$0000
        rts
