;
; Mouse driver for the Neo6502
;
; The firmware tracks a USB mouse in screen pixels and draws the cursor, so
; this driver reads the position from the firmware and keeps it inside the
; bounding box. It doesn't need interrupts.
;

        .include        "zeropage.inc"
        .include        "mouse-kernel.inc"
        .include        "neo6502.inc"

        .macpack        module

; ------------------------------------------------------------------------
; Header. Includes jump table

        module_header   _neo6502_std_mou

HEADER:

; Driver signature

        .byte   $6d, $6f, $75           ; ASCII "mou"
        .byte   MOUSE_API_VERSION       ; Mouse driver API version number

; Library reference

        .addr   $0000

; Jump table

        .addr   INSTALL
        .addr   UNINSTALL
        .addr   HIDE
        .addr   SHOW
        .addr   SETBOX
        .addr   GETBOX
        .addr   MOVE
        .addr   BUTTONS
        .addr   POS
        .addr   INFO
        .addr   IOCTL
        .addr   IRQ

; Mouse driver flags

        .byte   $00                     ; Don't need interrupts

; Callback table, set by the mouse kernel before INSTALL is called

CHIDE:  jmp     $0000                   ; Hide the cursor
CSHOW:  jmp     $0000                   ; Show the cursor
CPREP:  jmp     $0000                   ; Prepare to move the cursor
CDRAW:  jmp     $0000                   ; Draw the cursor
CMOVEX: jmp     $0000                   ; Move the cursor to X coord
CMOVEY: jmp     $0000                   ; Move the cursor to Y coord

; ------------------------------------------------------------------------
; Constants

SCREEN_WIDTH    = 320 - 1               ; (origin is zero)
SCREEN_HEIGHT   = 240 - 1
BOX_SIZE        = 8                     ; Size of a mouse_box struct

; ------------------------------------------------------------------------
; Data

.bss

Box:
XMin:           .res    2               ; Bounding box
YMin:           .res    2
XMax:           .res    2
YMax:           .res    2

XPos:           .res    2               ; Last position read
YPos:           .res    2
Buttons:        .res    1               ; Last buttons read, firmware bits

.rodata

DefBox: .word   0
        .word   0
        .word   SCREEN_WIDTH
        .word   SCREEN_HEIGHT

; Firmware buttons (bit 0 left, bit 1 right, bit 2 middle) to MOUSE_BTN_xxx

ButtMask:
        .byte   %00000000               ; No buttons
        .byte   %00010000               ; Left
        .byte   %00000001               ; Right
        .byte   %00010001               ; Left, right
        .byte   %00000010               ; Middle
        .byte   %00010010               ; Left, middle
        .byte   %00000011               ; Middle, right
        .byte   %00010011               ; Left, middle, right

.code

; ------------------------------------------------------------------------
; INSTALL routine. Is called after the driver is loaded into memory.
; Must return a MOUSE_ERR_xx code in A/X.

INSTALL:
        ldx     #BOX_SIZE - 1
:       lda     DefBox,x
        sta     Box,x
        dex
        bpl     :-

        neo_wait
        neo_call NEO_GROUP_MOUSE, NEO_MSE_PRESENT
        neo_wait
        lda     NEO_PARAMETERS
        bne     :+
        lda     #<MOUSE_ERR_NO_DEVICE
        ldx     #>MOUSE_ERR_NO_DEVICE
        rts

:       jsr     CHIDE           ; Start with the cursor hidden
        lda     #<MOUSE_ERR_OK
        ldx     #>MOUSE_ERR_OK
        rts

; ------------------------------------------------------------------------
; UNINSTALL routine. Is called before the driver is removed from memory.

UNINSTALL:
        jmp     CHIDE

; ------------------------------------------------------------------------
; HIDE and SHOW routines. The mouse kernel counts the calls and only calls
; these when the cursor should change.

HIDE:   jmp     CHIDE

SHOW:   jmp     CSHOW

; ------------------------------------------------------------------------
; SETBOX: Set the mouse bounding box from the mouse_box struct at A/X.
; GETBOX: Copy the bounding box into the mouse_box struct at A/X.

SETBOX: sta     ptr1
        stx     ptr1+1
        ldy     #BOX_SIZE - 1
:       lda     (ptr1),y
        sta     Box,y
        dey
        bpl     :-
        rts

GETBOX: sta     ptr1
        stx     ptr1+1
        ldy     #BOX_SIZE - 1
:       lda     Box,y
        sta     (ptr1),y
        dey
        bpl     :-
        rts

; ------------------------------------------------------------------------
; MOVE: Put the mouse at a new position: X on the stack and Y in A/X. The C
; wrapper removes the stack parameter.

MOVE:   tay
        neo_wait
        sty     NEO_PARAMETERS+2
        stx     NEO_PARAMETERS+3
        ldy     #0
        lda     (c_sp),y
        sta     NEO_PARAMETERS
        iny
        lda     (c_sp),y
        sta     NEO_PARAMETERS+1
        neo_call NEO_GROUP_MOUSE, NEO_MSE_SETPOS
        rts

; ------------------------------------------------------------------------
; BUTTONS: Return the button mask in A/X.

BUTTONS:
        jsr     read
        bra     butmask

; ------------------------------------------------------------------------
; POS: Return the mouse position in the mouse_pos struct at ptr1.

POS:    jsr     read

POS1:   ldy     #MOUSE_POS::XCOORD
        lda     XPos
        sta     (ptr1),y
        iny
        lda     XPos+1
        sta     (ptr1),y
        ldy     #MOUSE_POS::YCOORD
        lda     YPos
        sta     (ptr1),y
        iny
        lda     YPos+1
        sta     (ptr1),y
        rts

; ------------------------------------------------------------------------
; INFO: Return the mouse position and buttons in the mouse_info struct at
; ptr1.

INFO:   jsr     POS
        jsr     butmask
        ldy     #MOUSE_INFO::BUTTONS
        sta     (ptr1),y
        rts

; ------------------------------------------------------------------------
; IOCTL: Driver defined entry point. Returns an error code in A/X.

IOCTL:  lda     #<MOUSE_ERR_INV_IOCTL
        ldx     #>MOUSE_ERR_INV_IOCTL
        rts

; ------------------------------------------------------------------------
; IRQ: Not used (the flags ask for no interrupts).

IRQ:    clc
        rts

; ------------------------------------------------------------------------
; Helpers

; Return the buttons read last as a MOUSE_BTN_xxx mask in A/X

butmask:
        lda     Buttons
        and     #%00000111
        tax
        lda     ButtMask,x
        ldx     #0
        rts

; Read the mouse into XPos, YPos and Buttons, keeping the position inside the
; bounding box

read:   neo_wait
        neo_call NEO_GROUP_MOUSE, NEO_MSE_STATE
        neo_wait
        lda     NEO_PARAMETERS+4
        sta     Buttons
        ldx     #0              ; X: Params[0,1], box at XMin/XMax
        jsr     clamp
        ldx     #2              ; Y: Params[2,3], box at YMin/YMax

; Copy Params[X,X+1] to XPos+X, limited to Box+X .. Box+4+X

clamp:  lda     NEO_PARAMETERS,x
        cmp     Box,x           ; Below the minimum?
        lda     NEO_PARAMETERS+1,x
        sbc     Box+1,x
        bcs     :+
        lda     Box,x
        sta     XPos,x
        lda     Box+1,x
        sta     XPos+1,x
        rts

:       lda     Box+4,x         ; Above the maximum?
        cmp     NEO_PARAMETERS,x
        lda     Box+5,x
        sbc     NEO_PARAMETERS+1,x
        bcs     :+
        lda     Box+4,x
        sta     XPos,x
        lda     Box+5,x
        sta     XPos+1,x
        rts

:       lda     NEO_PARAMETERS,x
        sta     XPos,x
        lda     NEO_PARAMETERS+1,x
        sta     XPos+1,x
        rts
