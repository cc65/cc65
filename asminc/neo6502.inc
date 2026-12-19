;
; Olimex Neo6502 (Morpheus firmware) definitions
;
; The Neo6502 has no I/O registers; all hardware access goes through a
; message block at $FF00. Fill in the function and parameters, then write the
; group number to NEO_COMMAND to start the call. NEO_COMMAND reads back zero
; once the call has completed.
;

; ---------------------------------------------------------------------------
; API message block

NEO_COMMAND     := $FF00        ; Group; writing non-zero starts the call
NEO_FUNCTION    := $FF01        ; Function within the group
NEO_ERROR       := $FF02        ; Error code, 0 = none
NEO_STATUS      := $FF03        ; Bit 7 set when ESC has been pressed
NEO_PARAMETERS  := $FF04        ; Params[0..7]

; ---------------------------------------------------------------------------
; Kernel entry points (in RAM at $FC00-$FEFF, vectored from $FFxx)

NEO_KERNELSTART           := $FC00 ; Power-on code: reloads and starts BASIC
NEO_CHAINBASICONLYPROGRAM := $FFDF
NEO_CHAINBASICPROGRAM     := $FFE2
NEO_WRITECHARACTERINLINE  := $FFE5
NEO_LOADEXTENDED          := $FFE8
NEO_READLINE              := $FFEB
NEO_READCHARACTER         := $FFEE
NEO_WRITECHARACTER        := $FFF1
NEO_WAITMESSAGE           := $FFF4
NEO_SENDMESSAGE           := $FFF7 ; jsr, then .byte group, function

; ---------------------------------------------------------------------------
; API groups

NEO_GROUP_SYSTEM     = 1
NEO_GROUP_CONSOLE    = 2
NEO_GROUP_FILEIO     = 3
NEO_GROUP_MATH       = 4
NEO_GROUP_GRAPHICS   = 5
NEO_GROUP_SPRITES    = 6
NEO_GROUP_CONTROLLER = 7
NEO_GROUP_SOUND      = 8
NEO_GROUP_TURTLE     = 9
NEO_GROUP_UEXT       = 10
NEO_GROUP_MOUSE      = 11
NEO_GROUP_BLITTER    = 12
NEO_GROUP_EDITOR     = 13

; Group 1: System
NEO_SYS_TIMER        = 1        ; 100 Hz timer -> Params[0..3]
NEO_SYS_KEYSTATUS    = 2
NEO_SYS_BASIC        = 3        ; Reload BASIC; start it with jmp ($0000)
NEO_SYS_CREDITS      = 4
NEO_SYS_SERIALSTATUS = 5
NEO_SYS_LOCALE       = 6
NEO_SYS_RESET        = 7
NEO_SYS_MOS          = 8
NEO_SYS_DEBUGCHAR    = 10
NEO_SYS_VERSION      = 11

; Group 2: Console
NEO_CON_READCHAR     = 1        ; Params[0] = key, 0 if none
NEO_CON_STATUS       = 2        ; Params[0] = $FF if a key is waiting
NEO_CON_READLINE     = 3
NEO_CON_DEFINEHOTKEY = 4
NEO_CON_DEFINECHAR   = 5
NEO_CON_WRITECHAR    = 6        ; Params[0] = character
NEO_CON_SETCURSOR    = 7        ; Params[0] = x, Params[1] = y
NEO_CON_LISTHOTKEYS  = 8
NEO_CON_SCREENSIZE   = 9        ; Params[0] = height, Params[1] = width
NEO_CON_CLEARSCREEN  = 12
NEO_CON_GETCURSOR    = 13       ; Params[0] = x, Params[1] = y
NEO_CON_CLEARREGION  = 14
NEO_CON_SETCOLOR     = 15       ; Params[0] = ink, Params[1] = paper
NEO_CON_GETCOLOR     = 18       ; Params[0] = ink, Params[1] = paper
NEO_CON_CURSORVIS    = 19

; Group 3: File I/O. Names are length-prefixed strings.
NEO_FIO_OPEN         = 4        ; P0 = channel, P1,2 = name, P3 = mode
NEO_FIO_CLOSE        = 5        ; P0 = channel ($FF = all)
NEO_FIO_SEEK         = 6        ; P0 = channel, P1..4 = position
NEO_FIO_TELL         = 7        ; P0 = channel -> P1..4 = position
NEO_FIO_READ         = 8        ; P0 = channel, P1,2 = addr, P3,4 = count
NEO_FIO_WRITE        = 9        ; P0 = channel, P1,2 = addr, P3,4 = count
NEO_FIO_SIZE         = 10       ; P0 = channel -> P1..4 = size
NEO_FIO_RENAME       = 12       ; P0,1 = old name, P2,3 = new name
NEO_FIO_DELETE       = 13       ; P0,1 = name
NEO_FIO_MKDIR        = 14       ; P0,1 = name
NEO_FIO_CHDIR        = 15       ; P0,1 = name
NEO_FIO_STAT         = 16       ; P0,1 = name -> P0..3 = size, P4 = attr
NEO_FIO_OPENDIR      = 17       ; P0,1 = name
NEO_FIO_READDIR      = 18       ; P0,1 = name buffer -> P2..5 = size, P6 = attr
NEO_FIO_CLOSEDIR     = 19
NEO_FIO_GETCWD       = 23       ; P0,1 = buffer, P2 = size

; File attributes
NEO_ATTR_DIR         = $01
NEO_ATTR_SYSTEM      = $02
NEO_ATTR_ARCHIVE     = $04
NEO_ATTR_READONLY    = $08
NEO_ATTR_HIDDEN      = $10

NEO_FIO_CHANNELS     = 8        ; Number of file channels

; Open modes
NEO_FIOMODE_RDONLY   = 0
NEO_FIOMODE_WRONLY   = 1        ; File must exist
NEO_FIOMODE_RDWR     = 2        ; File must exist
NEO_FIOMODE_CREATE   = 3        ; Read/write, created or truncated

; File I/O error codes (in NEO_ERROR)
NEO_FIOERR_UNKNOWN        = $01
NEO_FIOERR_EOF            = $02
NEO_FIOERR_UNIMPLEMENTED  = $03
NEO_FIOERR_NO_FILE        = $11
NEO_FIOERR_NO_PATH        = $12
NEO_FIOERR_INVALID_DRIVE  = $13
NEO_FIOERR_INVALID_NAME   = $14
NEO_FIOERR_INVALID_PARAM  = $15
NEO_FIOERR_DENIED         = $21
NEO_FIOERR_EXIST          = $22
NEO_FIOERR_INVALID_OBJECT = $23
NEO_FIOERR_WRITE_PROTECT  = $24
NEO_FIOERR_LOCKED         = $25
NEO_FIOERR_DISK_ERR       = $31
NEO_FIOERR_INT_ERR        = $32
NEO_FIOERR_NOT_READY      = $33
NEO_FIOERR_NOT_ENABLED    = $34
NEO_FIOERR_NO_FILESYSTEM  = $35
NEO_FIOERR_NOT_ENOUGH_CORE = $43
NEO_FIOERR_TOO_MANY_FILES = $44

; Group 5: Graphics
NEO_GFX_SETDEFAULTS  = 1        ; P0 = and, P1 = or, P2 = fill, P3 = extent, P4 = flip
NEO_GFX_LINE         = 2        ; P0..3 = x1,y1, P4..7 = x2,y2
NEO_GFX_RECT         = 3        ; P0..3 = x1,y1, P4..7 = x2,y2
NEO_GFX_ELLIPSE      = 4        ; P0..3 = x1,y1, P4..7 = x2,y2
NEO_GFX_PIXEL        = 5        ; P0..3 = x,y
NEO_GFX_TEXT         = 6        ; P0..3 = x,y, P4,5 = length-prefixed string
NEO_GFX_SETPALETTE   = 32       ; P0 = index, P1..3 = r,g,b
NEO_GFX_READPIXEL    = 33       ; P0..3 = x,y -> P0 = colour
NEO_GFX_RESETPALETTE = 34
NEO_GFX_FRAMECOUNT   = 37       ; -> P0..3 = frames since power on
NEO_GFX_GETPALETTE   = 38       ; P0 = index -> P1..3 = r,g,b
NEO_GFX_SETCOLOR     = 64       ; P0 = colour
NEO_GFX_SETSOLID     = 65       ; P0 = 1 to fill shapes
NEO_GFX_SETDRAWSIZE  = 66       ; P0 = scale for text and images

; Group 7: Controller
NEO_CTL_READDEFAULT  = 1        ; -> P0 = buttons (keyboard and all pads)
NEO_CTL_COUNT        = 2        ; -> P0 = number of gamepads
NEO_CTL_READ         = 3        ; P0 = controller (0 = keyboard) -> P0..3

; Controller buttons
NEO_CTL_LEFT         = $01
NEO_CTL_RIGHT        = $02
NEO_CTL_UP           = $04
NEO_CTL_DOWN         = $08
NEO_CTL_A            = $10
NEO_CTL_B            = $20
NEO_CTL_X            = $40
NEO_CTL_Y            = $80

; Group 11: Mouse
NEO_MSE_SETPOS       = 1        ; P0,1 = x, P2,3 = y
NEO_MSE_SHOWCURSOR   = 2        ; P0 = 0 to hide, else show
NEO_MSE_STATE        = 3        ; -> P0,1 = x, P2,3 = y, P4 = buttons, P5 = wheel
NEO_MSE_PRESENT      = 4        ; -> P0 = non-zero if there is a mouse
NEO_MSE_SELECTCURSOR = 5        ; P0 = cursor

; ---------------------------------------------------------------------------
; Console control codes

NEO_CH_LEFT          = 1
NEO_CH_RIGHT         = 4
NEO_CH_INSERT        = 5
NEO_CH_PAGEDOWN      = 6
NEO_CH_END           = 7
NEO_CH_BACKSPACE     = 8
NEO_CH_TAB           = 9
NEO_CH_LF            = 10       ; Cursor down (scrolls)
NEO_CH_CLS           = 12
NEO_CH_ENTER         = 13       ; Start of next line (scrolls)
NEO_CH_PAGEUP        = 18
NEO_CH_DOWN          = 19
NEO_CH_HOME          = 20
NEO_CH_UP            = 23
NEO_CH_REVERSE       = 24
NEO_CH_DELETE        = 26
NEO_CH_ESC           = 27
NEO_CH_INK           = $80      ; $80-$8F set ink colour
NEO_CH_PAPER         = $90      ; $90-$9F set paper colour

; ---------------------------------------------------------------------------
; Colours

NEO_COLOR_BLACK       = 0       ; Transparent for sprites
NEO_COLOR_RED         = 1
NEO_COLOR_GREEN       = 2
NEO_COLOR_YELLOW      = 3
NEO_COLOR_BLUE        = 4
NEO_COLOR_MAGENTA     = 5
NEO_COLOR_CYAN        = 6
NEO_COLOR_WHITE       = 7
NEO_COLOR_SOLIDBLACK  = 8
NEO_COLOR_DARKGREY    = 9
NEO_COLOR_DARKGREEN   = 10
NEO_COLOR_ORANGE      = 11
NEO_COLOR_DARKORANGE  = 12
NEO_COLOR_BROWN       = 13
NEO_COLOR_PINK        = 14
NEO_COLOR_LIGHTGREY   = 15

; ---------------------------------------------------------------------------
; Wait for the current API call to finish

.macro  neo_wait
        .local  @wait
@wait:  lda     NEO_COMMAND
        bne     @wait
.endmacro

; Start an API call: neo_call group, function
; Does not wait. Use neo_wait before writing the parameters (so the previous
; call has finished with them), then neo_call, then neo_wait again before
; reading any results. Clobbers A.

.macro  neo_call group, function
        lda     #function
        sta     NEO_FUNCTION
        lda     #group
        sta     NEO_COMMAND
.endmacro
