#include "o65check.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

#define PRGNAME "o65check"

// #define VERBOSE 1

#if VERBOSE
  #define VERBOSE_FPRINTF(...) \
      fprintf(__VA_ARGS__)
#else
  #define VERBOSE_FPRINTF(...) do { } while (0)
#endif

struct file_s {
    size_t  length;
    size_t  readpointer;
    uint8_t data[];
};

void * my_alloc(value_t member, value_t size)
{
    if (size < 0) {
        o65error(ERRORLEVEL_FATAL, "my_alloc(%" PRIvalue_t "): Negative not allowed.", size);
    }

    void * p = calloc(member, size);
    if (!p) {
        o65error(ERRORLEVEL_FATAL, "Out of memory error.");
    }

    return p;
}

file_t * file_open(const char * filename)
{
    file_t * file = NULL;

    FILE * f = fopen(filename, "rb");

    if (!f) {
        o65error(ERRORLEVEL_FATAL, PRGNAME ": Error opening file %s.", filename);
    }

    fseek(f, 0, SEEK_END);
    size_t length = ftell(f);

    rewind(f);

    file = my_alloc(1, sizeof *file + length);

    if (fread(file->data, length, 1, f) != 1) {
        o65error(ERRORLEVEL_FATAL, PRGNAME ": Error reading file %s.", filename);
    }

    file->length = length;

    fclose(f);

    return file;
}

value_t file_read_n_byte(file_t * file, uint8_t * data, value_t count)
{
    assert(file->readpointer < file->length);
    assert(count >= 0);

    if (count < 0) {
        o65error(ERRORLEVEL_FATAL, "file_read_n_byte: count(%" PRIvalue_t " is negative, not allowed.", count);
    }

    if (file->readpointer + count <= file->length) {
        memcpy(data, &file->data[file->readpointer], count);
        file->readpointer += count;

        return count;
    }
    else {
        // EOF
        return -1;
    }
}

void * file_get_pointer_to_current(file_t * file)
{
    return &file->data[file->readpointer];
}

void file_close(file_t * file)
{
    free(file);
}
