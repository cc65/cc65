;
; Startup code for cc65 (Neo6502 version)
;
; The program is entered with a jmp from the firmware loader. It may have
; overwritten NeoBASIC (which lives at $0800), so exit reloads BASIC from
; flash and cold starts it instead of returning.
;

        .export         _exit
        .export         neo_closeall
        .export         __STARTUP__ : absolute = 1      ; Mark as startup

        .import         callmain, initlib, donelib, zerobss
        .import         __MAIN_START__, __MAIN_SIZE__   ; Linker generated
        .import         __STACKSIZE__                   ; Linker generated

        .include        "zeropage.inc"
        .include        "neo6502.inc"

; BSS overlays ONCE, so it is cleared after the constructors in ONCE have run.
; cc65 libraries use priority 7 and up.

        .constructor    clearbss, 6
clearbss        :=      zerobss

; ------------------------------------------------------------------------

.segment        "STARTUP"

        cld
        ldx     #$FF
        txs

        jsr     init

        jsr     callmain

; Back from main() (this is also the _exit entry)

_exit:  jsr     donelib                 ; Run destructors
        jsr     closeall

; Reload NeoBASIC and cold start it. The reload copies BASIC over this code,
; so it can't be done from here; the kernel's start routine does it instead.
; Jump there directly, not through the reset vector, which the emulator
; overwrites with the program's start address when it loads a .neo file.

        neo_wait
        jmp     NEO_KERNELSTART

; ------------------------------------------------------------------------

.segment        "ONCE"

; Set the C stack to the top of free memory, then run the constructors

init:   lda     #<(__MAIN_START__ + __MAIN_SIZE__ + __STACKSIZE__)
        ldx     #>(__MAIN_START__ + __MAIN_SIZE__ + __STACKSIZE__)
        sta     c_sp
        stx     c_sp+1

; Start with a clear screen (a program run from BASIC would otherwise print
; over BASIC's screen)

        neo_wait
        neo_call NEO_GROUP_CONSOLE, NEO_CON_CLEARSCREEN

; Close any files a previous program left open, so all channels are free

        jsr     closeall
        jmp     initlib

; ------------------------------------------------------------------------

.code

; Close all file channels

neo_closeall:
closeall:
        neo_wait
        lda     #$FF
        sta     NEO_PARAMETERS
        neo_call NEO_GROUP_FILEIO, NEO_FIO_CLOSE
        rts
