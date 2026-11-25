#include "o65check.h"

#include <assert.h>
#include <stdlib.h>

// #define VERBOSE 1
// #define VERBOSE_BYTE_LEVEL 1

// #define OUTPUT_RELOC_INFO 1

#if VERBOSE
  #define VERBOSE_FPRINTF(...) \
      fprintf(__VA_ARGS__)
#else
  #define VERBOSE_FPRINTF(...) do { } while (0)
#endif

#if OUTPUT_RELOC_INFO
  #define RELOC_PRINTF(...) \
      fprintf(file_output ? file_output : stdout, __VA_ARGS__)
#else
  #define RELOC_PRINTF(...) do { } while (0)
#endif


static const char * text_data_str[] = {
    "TEXT",
    "DATA",
    "BSS",
    "ZERO",
    "STACK"
};

#if OUTPUT_RELOC_INFO
static FILE * file_output = NULL;
#endif

#if OUTPUT_RELOC_INFO
static void relocation_output_raw(o65_text_data_t is_data, o65_relocation_t * relocation_entry)
{
    uint8_t * data = relocation_entry->raw_data;
    size_t    size = relocation_entry->raw_data_size;

    RELOC_PRINTF("RELOC_%s_RAW: 0x%02" PRIvalue_t_hex "   ", text_data_str[is_data], size);

    if (size > 0) {
        for (int i = 0; i < size - 1; ++i) {
            RELOC_PRINTF("0x%02X ", data[i]);
        }
        RELOC_PRINTF("0x%02X", data[size - 1]);
    }

    RELOC_PRINTF("\n");
}

static char * relocation_decorate_string(const char * str)
{
    // TODO
    return my_snprintf("\"%s\"", str);
}

#endif

void o65file_output_relocation_raw(o65_text_data_t is_data, o65_relocation_t * next_relocation_entry)
{
#if OUTPUT_RELOC_INFO
    while (next_relocation_entry) {
        relocation_output_raw(is_data, next_relocation_entry);

        next_relocation_entry = next_relocation_entry->next;
    }
#endif
}

static void o65file_output_string_internal(const char * command, const char * value)
{
#if OUTPUT_RELOC_INFO
    RELOC_PRINTF("%s: %s\n", command, value);
#endif
}

void o65file_output_string(const char * command, const char * value)
{
#if OUTPUT_RELOC_INFO
    char * decorated_value = relocation_decorate_string(value);

    o65file_output_string_internal(command, decorated_value);

    free(decorated_value);
#endif
}

void o65file_output_value(const char * command, value_t value)
{
#if OUTPUT_RELOC_INFO
    char * p = my_snprintf("%" PRIvalue_t, value);

    o65file_output_string_internal(command, p);

    free(p);
#endif
}

void o65file_output_value_hex(const char * command, value_t value)
{
#if OUTPUT_RELOC_INFO
    char * p = my_snprintf("0x%02" PRIvalue_t_hex, value);

    o65file_output_string_internal(command, p);

    free(p);
#endif
}

void o65file_output_relocation(o65_text_data_t is_data, o65_relocation_t * relocation_entry)
{
#if OUTPUT_RELOC_INFO
    char * decorated_external = relocation_entry->has_index
        ? relocation_decorate_string(o65_param.externals[relocation_entry->index])
        : NULL;

    char * p1 = my_snprintf("RELOC_%s: 0x%04" PRIvalue_t_hex "   0x%02X  0x%02X  %s  ",
            text_data_str[is_data],
            relocation_entry->base,
            relocation_entry->typebyte,
            relocation_entry->segmentid,
            relocation_entry->has_index
                ? decorated_external
                : "\"\""
            );

    char * p2 = NULL;

    if (relocation_entry->has_low_offset) {
        if (relocation_entry->is_low_offset_16bit) {
            p2 = my_snprintf("0x%04" PRIvalue_t_hex,
                        relocation_entry->low_offset);
        }
        else {
            p2 = my_snprintf("0x%02" PRIvalue_t_hex,
                        relocation_entry->low_offset);
        }
    }
    else {
        p2 = my_snprintf("-");
    }

    RELOC_PRINTF("%s%s\n", p1, p2);

    free(p1);
    free(p2);
    free(decorated_external);
#endif
}

void o65file_output_raw(o65_text_data_t is_data, value_t base, value_t size, uint8_t * buffer)
{
#if OUTPUT_RELOC_INFO
    const int byte_per_line = 16;

    for (value_t start = 0; start < size; start += byte_per_line) {
        RELOC_PRINTF("%s_RAW: 0x%04" PRIvalue_t_hex "   ", text_data_str[is_data], start);
        for (int i = 0; i < byte_per_line; ++i) {
            if (start + i >= size) {
                break;
            }
            RELOC_PRINTF("0x%02X ", buffer[start + i]);
        }
        RELOC_PRINTF("\n");
    }
#endif
}

void o65file_output_segment_data(o65_text_data_t is_data, value_t base, value_t size)
{
#if OUTPUT_RELOC_INFO
    RELOC_PRINTF("%s_SEGMENT: ", text_data_str[is_data]);
    if (base >= 0) {
        RELOC_PRINTF("0x%04" PRIvalue_t_hex, base);
    }
    else {
        RELOC_PRINTF("-1  ");
    }
    RELOC_PRINTF(" 0x%04" PRIvalue_t_hex "\n", size);
#endif
}
void o65file_output_init(const char * file)
{
#if OUTPUT_RELOC_INFO
    char * filename = my_snprintf("%s.out", file);

    fprintf(stderr, "Output to '%s'\n", filename);

    file_output = fopen(filename, "wt");

    free(filename);
#endif
}

void o65file_output_done(void)
{
#if OUTPUT_RELOC_INFO
    assert(file_output);

    fclose(file_output);
    file_output = NULL;
#endif
}
