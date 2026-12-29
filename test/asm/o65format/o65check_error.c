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

char *
my_vsnprintf(const char * fmt, va_list ap)
{
    char * p = NULL;

    size_t size = 0;
    size_t counted;

    va_list ap1;
    va_copy(ap1, ap);

    if ((size = vsnprintf(p, size, fmt, ap1)) < 0) {
        fprintf(stderr, "error in my_vsnprintf() determining size on fmt=\"%s\".\n", fmt);
        exit(1);
    }
    va_end(ap1);

    ++size;

    if ((p = calloc(1, size)) == NULL) {
        fprintf(stderr, "error in my_vsnprintf() allocating %zu on fmt=\"%s\".\n", size, fmt);
        exit(1);
    }

    if ((counted = vsnprintf(p, size, fmt, ap)) < 0) {
        fprintf(stderr, "error in my_vsnprintf() determining size on fmt=\"%s\".\n", size, fmt);
        exit(1);
    }

    if (counted < 0) {
        fprintf(stderr, "error in my_vsnprintf() building the final string with size %zu on fmt=\"%s\".\n", size, fmt);
        free(p); /* can be ommitted, as we are exit()ing anyway... */
        exit(1);
    }

    if (counted >= size) {
        fprintf(stderr, "error in my_vsnprintf() building the final string with size %zu, no null terminiation on fmt=\"%s\".\n", size, fmt);
        free(p); /* can be ommitted, as we are exit()ing anyway... */
        exit(1);
    }

    return p;
}

char *
my_snprintf(const char * fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);

    char * p = my_vsnprintf(fmt, ap);

    va_end(ap);

    return p;
}

void o65error_filename_set(const char * name)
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

void o65error(o65_error_level level_combined, const char * fmt, ...)
{
    o65_error_level level = level_combined & ~ ERRORLEVEL_NOEXIT;

    if (level >= errorlevel || level >= ERRORLEVEL_ERROR) {
        va_list args;

        va_start(args, fmt);

        char * p = my_vsnprintf(fmt, args);

        fprintf(stderr, "%s(%u): [%s] %s\n", filename, linenumber, errorlevel_str[level], p);

        free(p);

        va_end(args);
    }

    if ((level >= ERRORLEVEL_ERROR) && (level & ERRORLEVEL_NOEXIT) == 0) {
        exit(level);
    }
}
