;
; Defines the platform specific error list: the firmware's File I/O error
; codes (NEO_FIOERR_xxx).
;
; The table is built as a list of entries
;
;       .byte   entrylen
;       .byte   errorcode
;       .asciiz errormsg
;
; and terminated by an entry with length zero that is returned if the
; error code could not be found.
;

        .export         __sys_oserrlist

        .include        "neo6502.inc"

;----------------------------------------------------------------------------
; Macros used to generate the list

; Regular entry
.macro  sys_oserr_entry         code, msg
        .local  Start, End
Start:  .byte   End - Start
        .byte   code
        .asciiz msg
End:
.endmacro

; Sentinel entry
.macro  sys_oserr_sentinel      msg
        .byte   0                       ; Length is always zero
        .byte   0                       ; Code is unused
        .asciiz msg
.endmacro

;----------------------------------------------------------------------------
; The error message table

.rodata

__sys_oserrlist:
        sys_oserr_entry NEO_FIOERR_UNKNOWN,        "Unknown error"
        sys_oserr_entry NEO_FIOERR_EOF,            "End of file"
        sys_oserr_entry NEO_FIOERR_UNIMPLEMENTED,  "Not supported"
        sys_oserr_entry NEO_FIOERR_NO_FILE,        "File not found"
        sys_oserr_entry NEO_FIOERR_NO_PATH,        "Path not found"
        sys_oserr_entry NEO_FIOERR_INVALID_DRIVE,  "Invalid drive"
        sys_oserr_entry NEO_FIOERR_INVALID_NAME,   "Invalid name"
        sys_oserr_entry NEO_FIOERR_INVALID_PARAM,  "Invalid parameter"
        sys_oserr_entry NEO_FIOERR_DENIED,         "Access denied"
        sys_oserr_entry NEO_FIOERR_EXIST,          "File exists"
        sys_oserr_entry NEO_FIOERR_INVALID_OBJECT, "Invalid object"
        sys_oserr_entry NEO_FIOERR_WRITE_PROTECT,  "Write protected"
        sys_oserr_entry NEO_FIOERR_LOCKED,         "File locked"
        sys_oserr_entry NEO_FIOERR_DISK_ERR,       "Disk error"
        sys_oserr_entry NEO_FIOERR_INT_ERR,        "Internal error"
        sys_oserr_entry NEO_FIOERR_NOT_READY,      "Drive not ready"
        sys_oserr_entry NEO_FIOERR_NOT_ENABLED,    "No volume"
        sys_oserr_entry NEO_FIOERR_NO_FILESYSTEM,  "No file system"
        sys_oserr_entry NEO_FIOERR_NOT_ENOUGH_CORE, "Out of memory"
        sys_oserr_entry NEO_FIOERR_TOO_MANY_FILES, "Too many open files"
        sys_oserr_sentinel                         "Unknown error"
