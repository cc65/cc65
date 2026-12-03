;
; unsigned char doesclrscrafterexit (void);
;
; Returns 1, because exit restarts NeoBASIC, which clears the screen.
;

        .export         _doesclrscrafterexit
        .import         return1

_doesclrscrafterexit := return1
