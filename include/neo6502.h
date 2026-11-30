/*****************************************************************************/
/*                                                                           */
/*                                 neo6502.h                                 */
/*                                                                           */
/*          Olimex Neo6502 (Morpheus firmware) specific definitions          */
/*                                                                           */
/*                                                                           */
/*                                                                           */
/* This software is provided 'as-is', without any expressed or implied       */
/* warranty.  In no event will the authors be held liable for any damages    */
/* arising from the use of this software.                                    */
/*                                                                           */
/* Permission is granted to anyone to use this software for any purpose,     */
/* including commercial applications, and to alter it and redistribute it    */
/* freely, subject to the following restrictions:                            */
/*                                                                           */
/* 1. The origin of this software must not be misrepresented; you must not   */
/*    claim that you wrote the original software. If you use this software   */
/*    in a product, an acknowledgment in the product documentation would be  */
/*    appreciated but is not required.                                       */
/* 2. Altered source versions must be plainly marked as such, and must not   */
/*    be misrepresented as being the original software.                      */
/* 3. This notice may not be removed or altered from any source              */
/*    distribution.                                                          */
/*                                                                           */
/*****************************************************************************/



#ifndef _NEO6502_H
#define _NEO6502_H



/* Check for errors */
#if !defined(__NEO6502__)
#  error This module may only be used when compiling for the Neo6502!
#endif



/*****************************************************************************/
/*                                   Data                                    */
/*****************************************************************************/



/* The API message block at $FF00. The Neo6502 has no I/O registers; all
** hardware access goes through this block:
**
**   NEO_WAIT ();                 wait for any previous call to finish
**   NEO.param[0] = ...;          set up the parameters
**   NEO.function = ...;
**   NEO.command  = group;        start the call
**   NEO_WAIT ();                 wait for it before reading results
*/
struct __neo6502 {
    unsigned char command;          /* Group; writing non-zero starts a call */
    unsigned char function;         /* Function within the group */
    unsigned char error;            /* 0 = no error */
    unsigned char status;           /* Bit 7 set when ESC has been pressed */
    unsigned char param[8];         /* Parameters, Params[0..7] */
};
#define NEO     (*(volatile struct __neo6502*)0xFF00)

/* Wait for the current API call to finish */
#define NEO_WAIT()      while (NEO.command) {}

/* Start an API call (parameters must already be set) */
#define NEO_CALL(group, func)   (NEO.function = (func), NEO.command = (group))

/* Bit in NEO.status */
#define NEO_STATUS_ESC  0x80

/* API groups */
#define NEO_GROUP_SYSTEM        1
#define NEO_GROUP_CONSOLE       2
#define NEO_GROUP_FILEIO        3
#define NEO_GROUP_MATH          4
#define NEO_GROUP_GRAPHICS      5
#define NEO_GROUP_SPRITES       6
#define NEO_GROUP_CONTROLLER    7
#define NEO_GROUP_SOUND         8
#define NEO_GROUP_TURTLE        9
#define NEO_GROUP_UEXT          10
#define NEO_GROUP_MOUSE         11
#define NEO_GROUP_BLITTER       12
#define NEO_GROUP_EDITOR        13

/* Group 1: System */
#define NEO_SYS_TIMER           1   /* 100 Hz timer -> param[0..3] */
#define NEO_SYS_KEYSTATUS       2
#define NEO_SYS_BASIC           3
#define NEO_SYS_CREDITS         4
#define NEO_SYS_SERIALSTATUS    5
#define NEO_SYS_LOCALE          6
#define NEO_SYS_RESET           7
#define NEO_SYS_MOS             8
#define NEO_SYS_DEBUGCHAR       10
#define NEO_SYS_VERSION         11

/* Group 2: Console */
#define NEO_CON_READCHAR        1
#define NEO_CON_STATUS          2   /* param[0] = 0xFF if a key is waiting */
#define NEO_CON_READLINE        3
#define NEO_CON_DEFINEHOTKEY    4
#define NEO_CON_DEFINECHAR      5
#define NEO_CON_WRITECHAR       6
#define NEO_CON_SETCURSOR       7
#define NEO_CON_LISTHOTKEYS     8
#define NEO_CON_SCREENSIZE      9
#define NEO_CON_CLEARSCREEN     12
#define NEO_CON_GETCURSOR       13
#define NEO_CON_CLEARREGION     14
#define NEO_CON_SETCOLOR        15
#define NEO_CON_GETCOLOR        18
#define NEO_CON_CURSORVIS       19

/* Group 3: File I/O (file names are length-prefixed strings) */
#define NEO_FIO_DIRECTORY       1
#define NEO_FIO_LOADFILE        2
#define NEO_FIO_STOREFILE       3
#define NEO_FIO_OPEN            4
#define NEO_FIO_CLOSE           5
#define NEO_FIO_SEEK            6
#define NEO_FIO_TELL            7
#define NEO_FIO_READ            8
#define NEO_FIO_WRITE           9
#define NEO_FIO_SIZE            10
#define NEO_FIO_SETSIZE         11
#define NEO_FIO_RENAME          12
#define NEO_FIO_DELETE          13
#define NEO_FIO_MKDIR           14
#define NEO_FIO_CHDIR           15
#define NEO_FIO_STAT            16
#define NEO_FIO_OPENDIR         17
#define NEO_FIO_READDIR         18
#define NEO_FIO_CLOSEDIR        19
#define NEO_FIO_COPY            20
#define NEO_FIO_SETATTR         21
#define NEO_FIO_EOF             22
#define NEO_FIO_GETCWD          23

/* File I/O error codes (in NEO.error, and in _oserror after a failed call) */
#define NEO_FIOERR_UNKNOWN          0x01
#define NEO_FIOERR_EOF              0x02
#define NEO_FIOERR_UNIMPLEMENTED    0x03
#define NEO_FIOERR_NO_FILE          0x11
#define NEO_FIOERR_NO_PATH          0x12
#define NEO_FIOERR_INVALID_DRIVE    0x13
#define NEO_FIOERR_INVALID_NAME     0x14
#define NEO_FIOERR_INVALID_PARAM    0x15
#define NEO_FIOERR_DENIED           0x21
#define NEO_FIOERR_EXIST            0x22
#define NEO_FIOERR_INVALID_OBJECT   0x23
#define NEO_FIOERR_WRITE_PROTECT    0x24
#define NEO_FIOERR_LOCKED           0x25
#define NEO_FIOERR_DISK_ERR         0x31
#define NEO_FIOERR_INT_ERR          0x32
#define NEO_FIOERR_NOT_READY        0x33
#define NEO_FIOERR_NOT_ENABLED      0x34
#define NEO_FIOERR_NO_FILESYSTEM    0x35
#define NEO_FIOERR_NOT_ENOUGH_CORE  0x43
#define NEO_FIOERR_TOO_MANY_FILES   0x44

/* File attributes (struct stat st_attr, struct dirent d_type) */
#define NEO_ATTR_DIR            0x01
#define NEO_ATTR_SYSTEM         0x02
#define NEO_ATTR_ARCHIVE        0x04
#define NEO_ATTR_READONLY       0x08
#define NEO_ATTR_HIDDEN         0x10

/* Group 7: Controller */
#define NEO_CTL_READDEFAULT     1
#define NEO_CTL_COUNT           2
#define NEO_CTL_READ            3

/* Masks for joy_read (the firmware's controller bits) */
#define JOY_LEFT_MASK           0x01
#define JOY_RIGHT_MASK          0x02
#define JOY_UP_MASK             0x04
#define JOY_DOWN_MASK           0x08
#define JOY_BTN_1_MASK          0x10    /* A */
#define JOY_BTN_2_MASK          0x20    /* B */
#define JOY_BTN_3_MASK          0x40    /* X */
#define JOY_BTN_4_MASK          0x80    /* Y */

#define JOY_BTN_A_MASK          JOY_BTN_1_MASK
#define JOY_BTN_B_MASK          JOY_BTN_2_MASK
#define JOY_BTN_X_MASK          JOY_BTN_3_MASK
#define JOY_BTN_Y_MASK          JOY_BTN_4_MASK

#define JOY_BTN_A(v)            ((v) & JOY_BTN_A_MASK)
#define JOY_BTN_B(v)            ((v) & JOY_BTN_B_MASK)
#define JOY_BTN_X(v)            ((v) & JOY_BTN_X_MASK)
#define JOY_BTN_Y(v)            ((v) & JOY_BTN_Y_MASK)

/* Mouse middle button (MOUSE_BTN_LEFT and MOUSE_BTN_RIGHT are in mouse.h) */
#define MOUSE_BTN_MIDDLE        0x02

/* Group 8: Sound */
#define NEO_SND_RESET           1
#define NEO_SND_RESETCHANNEL    2
#define NEO_SND_BEEP            3
#define NEO_SND_QUEUE           4
#define NEO_SND_PLAYEFFECT      5
#define NEO_SND_STATUS          6
#define NEO_SND_QUEUEEXT        7
#define NEO_SND_CHANNELCOUNT    8

/* Colours */
#define COLOR_BLACK             0x00    /* Transparent for sprites */
#define COLOR_RED               0x01
#define COLOR_GREEN             0x02
#define COLOR_YELLOW            0x03
#define COLOR_BLUE              0x04
#define COLOR_MAGENTA           0x05
#define COLOR_CYAN              0x06
#define COLOR_WHITE             0x07
#define COLOR_SOLIDBLACK        0x08
#define COLOR_DARKGREY          0x09
#define COLOR_DARKGREEN         0x0A
#define COLOR_ORANGE            0x0B
#define COLOR_DARKORANGE        0x0C
#define COLOR_BROWN             0x0D
#define COLOR_PINK              0x0E
#define COLOR_LIGHTGREY         0x0F

/* Aliases for portability */
#define COLOR_PURPLE            COLOR_MAGENTA
#define COLOR_GRAY1             COLOR_DARKGREY
#define COLOR_GRAY3             COLOR_LIGHTGREY

/* TGI colours (the default palette of the neo320-16 driver) */
#define TGI_COLOR_BLACK         COLOR_BLACK
#define TGI_COLOR_RED           COLOR_RED
#define TGI_COLOR_GREEN         COLOR_GREEN
#define TGI_COLOR_YELLOW        COLOR_YELLOW
#define TGI_COLOR_BLUE          COLOR_BLUE
#define TGI_COLOR_MAGENTA       COLOR_MAGENTA
#define TGI_COLOR_CYAN          COLOR_CYAN
#define TGI_COLOR_WHITE         COLOR_WHITE
#define TGI_COLOR_SOLIDBLACK    COLOR_SOLIDBLACK
#define TGI_COLOR_DARKGREY      COLOR_DARKGREY
#define TGI_COLOR_DARKGREEN     COLOR_DARKGREEN
#define TGI_COLOR_ORANGE        COLOR_ORANGE
#define TGI_COLOR_DARKORANGE    COLOR_DARKORANGE
#define TGI_COLOR_BROWN         COLOR_BROWN
#define TGI_COLOR_PINK          COLOR_PINK
#define TGI_COLOR_LIGHTGREY     COLOR_LIGHTGREY
#define TGI_COLOR_PURPLE        COLOR_PURPLE
#define TGI_COLOR_GRAY1         COLOR_GRAY1
#define TGI_COLOR_GRAY3         COLOR_GRAY3

/* Key codes returned by cgetc() */
#define CH_CURS_LEFT            0x01
#define CH_CURS_RIGHT           0x04
#define CH_INS                  0x05
#define CH_PAGE_DOWN            0x06
#define CH_END                  0x07
#define CH_DEL                  0x08    /* Backspace */
#define CH_TAB                  0x09
#define CH_ENTER                0x0D
#define CH_PAGE_UP              0x12
#define CH_CURS_DOWN            0x13
#define CH_HOME                 0x14
#define CH_CURS_UP              0x17
#define CH_DELETE               0x1A    /* Delete right */
#define CH_ESC                  0x1B

/* Line drawing characters (the Neo font has no graphic characters) */
#define CH_HLINE                '-'
#define CH_VLINE                '|'
#define CH_ULCORNER             '+'
#define CH_URCORNER             '+'
#define CH_LLCORNER             '+'
#define CH_LRCORNER             '+'
#define CH_TTEE                 '+'
#define CH_BTEE                 '+'
#define CH_LTEE                 '+'
#define CH_RTEE                 '+'
#define CH_CROSS                '+'

/* Console control codes that can be printed with cputc() */
#define NEO_CH_CLS              0x0C
#define NEO_CH_REVERSE          0x18
#define NEO_CH_INK              0x80    /* + colour: set ink */
#define NEO_CH_PAPER            0x90    /* + colour: set paper */



/*****************************************************************************/
/*                                   Code                                    */
/*****************************************************************************/



void waitvsync (void);
/* Wait for the start of the next frame */



/* End of neo6502.h */
#endif
