/*
** int __fastcall__ exec (const char* progname, const char* cmdline);
**
** Loads and runs another NEO program, which replaces this one. Programs get
** no command line on the Neo6502, so cmdline is ignored.
**
** The file is checked first, so that the usual errors (no such file, not a
** NEO program) return -1 while this program is still in memory.
*/



#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>



unsigned char __fastcall__ neo_setname (const char* name);
unsigned char neo_exec (void);



int __fastcall__ exec (const char* progname, const char* cmdline)
{
    unsigned char header[8];
    int fd;
    int n;

    (void) cmdline;

    fd = open (progname, O_RDONLY);
    if (fd < 0) {
        return -1;
    }
    n = read (fd, header, sizeof (header));
    close (fd);

    /* A NEO header with an execute address ($FFFF means don't run) */
    if (n != sizeof (header) || memcmp (header, "\x03NEO", 4) != 0 ||
        (header[6] == 0xFF && header[7] == 0xFF)) {
        return _directerrno (ENOEXEC);
    }

    neo_setname (progname);
    return _mappederrno (neo_exec ());
}
