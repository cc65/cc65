/*
** int __fastcall__ stat (const char* pathname, struct stat* statbuf);
**
** Uses the firmware's File Stat call, which returns the size and the
** attributes. There are no file times.
*/



#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <neo6502.h>



unsigned char __fastcall__ neo_setname (const char* name);
extern unsigned char neo_namebuf[];



int __fastcall__ stat (const char* pathname, struct stat* statbuf)
{
    unsigned char err;
    unsigned char attr;

    err = neo_setname (pathname);
    if (err == 0) {
        NEO_WAIT ();
        NEO.param[0] = (unsigned char) (unsigned) neo_namebuf;
        NEO.param[1] = (unsigned) neo_namebuf >> 8;
        NEO_CALL (NEO_GROUP_FILEIO, NEO_FIO_STAT);
        NEO_WAIT ();
        err = NEO.error;
    }
    if (err) {
        return __mappederrno (err);
    }

    memset (statbuf, 0, sizeof (*statbuf));
    statbuf->st_size = *(unsigned long*) &NEO.param[0];
    attr = NEO.param[4];
    statbuf->st_attr = attr;
    statbuf->st_mode = (attr & NEO_ATTR_READONLY) ? S_IREAD : (S_IREAD | S_IWRITE);
    statbuf->st_nlink = 1;
    return 0;
}
