/*
** Directory functions for the Neo6502
**
** The firmware can read one directory at a time, so only one DIR can be
** open.
*/



#include <errno.h>
#include <string.h>
#include <dirent.h>
#include <neo6502.h>



unsigned char __fastcall__ neo_setname (const char* name);
extern unsigned char neo_namebuf[];



struct DIR {
    struct dirent       ent;
    long                pos;            /* Entries read so far */
    unsigned char       open;
    unsigned char       name[256];      /* Length-prefixed, for rewinddir */
};

static DIR dir;



static unsigned char __fastcall__ call (unsigned char func, const void* buf)
/* Make a File I/O call with Params[0,1] pointing at buf */
{
    NEO_WAIT ();
    NEO.param[0] = (unsigned char) (unsigned) buf;
    NEO.param[1] = (unsigned) buf >> 8;
    NEO_CALL (NEO_GROUP_FILEIO, func);
    NEO_WAIT ();
    return NEO.error;
}



DIR* __fastcall__ opendir (const char* name)
{
    unsigned char err;

    if (dir.open) {
        _directerrno (EMFILE);
        return 0;
    }
    err = neo_setname (name);
    if (err == 0) {
        memcpy (dir.name, neo_namebuf, neo_namebuf[0] + 1);
        err = call (NEO_FIO_OPENDIR, dir.name);
    }
    if (err) {
        _mappederrno (err);
        return 0;
    }
    dir.pos = 0;
    dir.open = 1;
    return &dir;
}



struct dirent* __fastcall__ readdir (DIR* d)
{
    unsigned char err;
    unsigned char len;

    if (!d->open) {
        _directerrno (EBADF);
        return 0;
    }
    neo_namebuf[0] = sizeof (d->ent.d_name) - 1;    /* Buffer size */
    err = call (NEO_FIO_READDIR, neo_namebuf);
    if (err) {
        if (err != NEO_FIOERR_EOF) {
            _mappederrno (err);
        }
        return 0;
    }
    len = neo_namebuf[0];
    memcpy (d->ent.d_name, neo_namebuf + 1, len);
    d->ent.d_name[len] = '\0';
    d->ent.d_size = *(unsigned long*) &NEO.param[2];
    d->ent.d_type = NEO.param[6];
    ++d->pos;
    return &d->ent;
}



int __fastcall__ closedir (DIR* d)
{
    if (!d->open) {
        return _directerrno (EBADF);
    }
    d->open = 0;
    return _mappederrno (call (NEO_FIO_CLOSEDIR, 0));
}



long __fastcall__ telldir (DIR* d)
{
    return d->pos;
}



void __fastcall__ rewinddir (DIR* d)
{
    if (d->open) {
        call (NEO_FIO_OPENDIR, d->name);
        d->pos = 0;
    }
}



void __fastcall__ seekdir (DIR* d, long offs)
{
    rewinddir (d);
    while (d->pos < offs && readdir (d)) {
    }
}
