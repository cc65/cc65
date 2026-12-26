#include "o65check.h"

#include <stdarg.h>
#include <stdlib.h>

o65_error_level errorlevel = ERRORLEVEL_WARN;

static const char * errorlevel_str[] = {
    "NONE",
    "INFO",
    "WARN",
    "ERROR",
    "FATAL"
};

static const char * filename = "";
static uint32_t     linenumber = -1;

void o65error_filename_set(const char * const name)
{
    filename = name;
}

void o65error_linenumber_clear()
{

    linenumber = 0;
}

void o65error_linenumber_increment()
{
    ++linenumber;
}

void o65error(o65_error_level level_combined, const char * const fmt, ...)
{
    o65_error_level level = level_combined & ~ ERRORLEVEL_NOEXIT;

    if (level >= errorlevel || level >= ERRORLEVEL_ERROR) {
        va_list args;

        va_start(args, fmt);

        fprintf(stderr, "%s(%u): [%s] ", filename, linenumber, errorlevel_str[level]);
        vfprintf(stderr, fmt, args);
        fprintf(stderr, "\n");

        va_end(args);
    }

    if ((level >= ERRORLEVEL_ERROR) && (level & ERRORLEVEL_NOEXIT) == 0) {
        exit(level);
    }
}

