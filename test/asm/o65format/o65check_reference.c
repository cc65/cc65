#include "o65check.h"

#include <stdlib.h>
#include <string.h>

// #define VERBOSE 1

#if VERBOSE
  #define VERBOSE_FPRINTF(...) \
      fprintf(__VA_ARGS__)
#else
  #define VERBOSE_FPRINTF(...) do { } while (0)
#endif

static char * reference_file_read_one_line(FILE * reference_file)
{
    static char line[4096];

    line[sizeof line - 1] = 0;
    if (!fgets(line, sizeof line - 1, reference_file)) {
        return NULL;
    }

    return line;
}

typedef enum reference_command_e {
    CMD_FILENAME,
    CMD_OS,
    CMD_ASSEMBLER,
    CMD_AUTHOR,
    CMD_CREATIONDATE,
    CMD_EXTERNAL,
    CMD_EXTERNALSCOUNT,
    CMD_GLOBAL,
    CMD_GLOBALSCOUNT,
    CMD_TEXT_SEGMENT,
    CMD_DATA_SEGMENT,
    CMD_BSS_SEGMENT,
    CMD_ZERO_SEGMENT,
    CMD_STACK_SEGMENT,
    CMD_TEXT_RAW,
    CMD_DATA_RAW,
    CMD_RELOC_TEXT,
    CMD_RELOC_TEXT_RAW,
    CMD_RELOC_DATA,
    CMD_RELOC_DATA_RAW,
    CMD_UNKNOWN
} reference_command;

static
const char * CMD_STRINGS[] = {
    "FILENAME:",
    "OS:",
    "ASSEMBLER:",
    "AUTHOR:",
    "CREATIONDATE:",
    "EXTERNAL:",
    "EXTERNALSCOUNT:",
    "GLOBAL:",
    "GLOBALSCOUNT:",
    "TEXT_SEGMENT:",
    "DATA_SEGMENT:",
    "BSS_SEGMENT:",
    "ZERO_SEGMENT:",
    "STACK_SEGMENT:",
    "TEXT_RAW:",
    "DATA_RAW:",
    "RELOC_TEXT:",
    "RELOC_TEXT_RAW:",
    "RELOC_DATA:",
    "RELOC_DATA_RAW:"
};

static reference_command get_command_from_string(const char * string)
{
    for (reference_command cmd = 0; cmd < (sizeof(CMD_STRINGS) / sizeof(CMD_STRINGS[0])); ++cmd) {
        if (strcmp(CMD_STRINGS[cmd], string) == 0) {
            return cmd;
        }
    }

    return CMD_UNKNOWN;
}

static o65_option_t * reference_find_header_option(value_t optiontype)
{
    o65_option_t * p = NULL;

    for (p = o65_param.options; p != NULL; p = p->next) {
        if (p->type == optiontype) {
            break;
        }
    }

    return p;
}

static value_t reference_find_external_no(const char * external_comp)
{
    for (int i = 0; i < o65_param.externals_count; ++i) {
        if (strcmp(o65_param.externals[i], external_comp) == 0) {
            return i;
        }
    }

    return -1;
}

static const char * reference_find_external(const char * external_comp)
{
    value_t external_no = reference_find_external_no(external_comp);

    return (external_no >= 0) ? o65_param.externals[external_no] : NULL;
}

static const o65_global_t * reference_find_global(const char * global_comp)
{
    const o65_global_t * p = NULL;
    int i;

    for (i = 0; i < o65_param.globals_count; ++i) {
        if (strcmp(o65_param.globals[i].name, global_comp) == 0) {
            p = &o65_param.globals[i];
            break;
        }
    }

    return p;
}

static value_t reference_integer_argument(char ** arguments)
{
    value_t value = -1;

    value = strtoll(arguments[0], NULL, 0);

    return value;
}

static void reference_check_no_of_arguments(value_t no_of_arguments, value_t expected_number_of_arguments)
{
    if (no_of_arguments != 1) {
        o65error(ERRORLEVEL_FATAL, "Wrong number of arguments to FILENAME command");
    }
}

static char * reference_string_argument(value_t no_of_arguments, char ** arguments)
{
    reference_check_no_of_arguments(no_of_arguments, 1);

    return arguments[0];
}

static o65_relocation_t * reference_find_relocation_entry(o65_relocation_t * relocation_entries, value_t address )
{
    while (relocation_entries != NULL) {

        if (relocation_entries->base == address) {
            break;
        }
        relocation_entries = relocation_entries->next;
    }

    return relocation_entries;
}

static int check_reloc_entry_values(value_t _reloc, value_t _expected, const char * _text)
{
    int error = (_reloc != _expected);

    if (error) {
        o65error(ERRORLEVEL_ERROR | ERRORLEVEL_NOEXIT, "Expected reloc value %s is wrong: content = %04" PRIvalue_t_hex ", expected = %04" PRIvalue_t_hex "\n",
                _text, (value_t) _reloc, (value_t) _expected);
    }

    return error;
}

static void reference_check_index_availability(char * argument, value_t * expected_has_index, value_t * expected_index)
{
    if (argument[0] != 0) {
        value_t external_no = reference_find_external_no(argument);
        if (external_no < 0) {
            o65error(ERRORLEVEL_ERROR, "Could not find the external '%s'", argument);
        }

        *expected_has_index = 1;
        *expected_index = external_no;
    }
}

static int reference_check_reloc_text_or_data(char ** arguments, value_t o65_base, o65_relocation_t * relocation_entries)
{
    int error = 0;

    value_t expected_addr;
    value_t expected_type;
    value_t expected_seg;
    value_t expected_has_index = 0;
    value_t expected_index = 0;
    value_t expected_has_lower = 0;
    value_t expected_lower = 0;

    if (!arguments[0] || !arguments[1] || !arguments[2] || !arguments[4]) {
        o65error(ERRORLEVEL_FATAL, "Wrong number of arguments to RELOC_TEXT or RELOC_DATA command");
    }
    expected_addr  = reference_integer_argument(&arguments[0]);
    expected_type  = reference_integer_argument(&arguments[1]);
    expected_seg   = reference_integer_argument(&arguments[2]);

    reference_check_index_availability(arguments[3], &expected_has_index, &expected_index);
    if (arguments[4][0] != '-') {
        expected_has_lower = 1;
        expected_lower = reference_integer_argument(&arguments[4]);
    }

    o65_relocation_t * reloc_entry = reference_find_relocation_entry(relocation_entries, expected_addr);

    if (reloc_entry == NULL) {
        o65error(ERRORLEVEL_ERROR, "Could not find relocation entry for address 0x%04" PRIvalue_t_hex ".", expected_addr);
    }

    error = check_reloc_entry_values(reloc_entry->typebyte,       expected_type,      "typebyte") || error;
    error = check_reloc_entry_values(reloc_entry->segmentid,      expected_seg,       "segmentid") || error;
    error = check_reloc_entry_values(reloc_entry->has_index,      expected_has_index, "has_index") || error;
    error = check_reloc_entry_values(reloc_entry->index,          expected_index,     "index") || error;
    error = check_reloc_entry_values(reloc_entry->has_low_offset, expected_has_lower, "has lower_offset") || error;
    error = check_reloc_entry_values(reloc_entry->low_offset,     expected_lower,     "lower_offset") || error;

    return error;
}

static o65_relocation_t * next_relocation_entry = NULL;

static int reference_check_reloc_text_or_data_raw(char ** arguments, value_t base, o65_relocation_t * relocation_entries)
{
    if (next_relocation_entry == NULL) {
        next_relocation_entry = relocation_entries;
    }

    if (next_relocation_entry == NULL) {
        o65error(ERRORLEVEL_ERROR, "There is no next relocation entry.");
    }

    int error = 0;

    value_t expected_count;
    value_t expected_type;

    if (!arguments[0]) {
        o65error(ERRORLEVEL_ERROR, "Wrong number of arguments to RELOC_TEXT or RELOC_DATA command");
    }

    expected_count = reference_integer_argument(arguments++);
    if (next_relocation_entry->raw_data_size != expected_count) {
        o65error(ERRORLEVEL_ERROR | ERRORLEVEL_NOEXIT, "Expected data size is wrong: content = %04" PRIvalue_t_hex ", expected = %04" PRIvalue_t_hex "\n",
                next_relocation_entry->raw_data_size, expected_count);
        error = 1;
    }

    for (int i = 0; i < expected_count; ++i) {
        if (arguments == 0) {
            o65error(ERRORLEVEL_ERROR, "Less data given than the size %" PRIvalue_t " tells us.",
                    expected_count);
        }

        value_t expected_value = reference_integer_argument(arguments++);
        if (next_relocation_entry->raw_data[i] != expected_value) {
            o65error(ERRORLEVEL_ERROR | ERRORLEVEL_NOEXIT, "Relocation data wrong: got 0x%02X, but expected 0x%02" PRIvalue_t_hex ".\n",
                    next_relocation_entry->raw_data[i], expected_value);
            error = 1;
        }
    }
    if (arguments == 0) {
        o65error(ERRORLEVEL_FATAL, "More data given than the size %" PRIvalue_t " tells us.",
                expected_count);
    }

    next_relocation_entry = next_relocation_entry->next;

    return error;
}

static int reference_check_reloc_text(char ** arguments)
{
    return reference_check_reloc_text_or_data(arguments, o65_param.tbase, o65_param.text_relocation);
}

static int reference_check_reloc_text_raw(char ** arguments)
{
    return reference_check_reloc_text_or_data_raw(arguments, o65_param.tbase, o65_param.text_relocation);
}

static int reference_check_reloc_data(char ** arguments)
{
    return reference_check_reloc_text_or_data(arguments, o65_param.dbase, o65_param.data_relocation);
}

static int reference_check_reloc_data_raw(char ** arguments)
{
    return reference_check_reloc_text_or_data_raw(arguments, o65_param.dbase, o65_param.data_relocation);
}

static int reference_check_text_or_data_raw(const char * variant, char ** arguments, value_t o65_base, value_t o65_len, uint8_t * buffer)
{
    int error = 0;

    if (!arguments[0]) {
        o65error(ERRORLEVEL_FATAL, "%s_RAW: missing start address", variant);
    }

    value_t expected_start = reference_integer_argument(arguments++);

    for (int counter = 0; (arguments[0] != NULL) && (expected_start + counter < o65_len); ++counter, ++arguments) {
        value_t expected_value = reference_integer_argument(arguments);

        if (buffer[expected_start + counter] != expected_value) {
            o65error(ERRORLEVEL_ERROR | ERRORLEVEL_NOEXIT, "%s_RAW: value at offset 0x%04X is 0x%02X, expected 0x%02" PRIvalue_t_hex,
                    variant, o65_base + counter + expected_start, buffer[expected_start + counter], expected_value);
            error = 1;
        }
    }

    if (arguments[0]) {
        o65error(ERRORLEVEL_FATAL, "%s_RAW: too many values given %s", variant, arguments[0]);
    }

    return error;
}

static int reference_check_text_raw(char ** arguments)
{
    return reference_check_text_or_data_raw("TEXT", arguments, o65_param.tbase, o65_param.tlen, o65_param.text);
}

static int reference_check_data_raw(char ** arguments)
{
    return reference_check_text_or_data_raw("DATA", arguments, o65_param.dbase, o65_param.dlen, o65_param.data);
}

static int reference_check_segment(const char * variant, char ** arguments, value_t base, value_t size)
{
    value_t expected_base;
    value_t expected_len;

    if (!arguments[0] || !arguments[1]) {
        o65error(ERRORLEVEL_FATAL, "Wrong number of arguments to %s_SEGMENT command", variant);
    }
    expected_base  = reference_integer_argument(&arguments[0]);
    expected_len   = reference_integer_argument(&arguments[1]);

    int error = 0;

    if (base != expected_base) {
        o65error(ERRORLEVEL_ERROR | ERRORLEVEL_NOEXIT, "Expected %s segment base is wrong: content = %04" PRIvalue_t_hex ", expected = %04" PRIvalue_t_hex "\n",
                variant, base, expected_base);
        error = 1;
    }

    if (size != expected_len) {
        o65error(ERRORLEVEL_ERROR | ERRORLEVEL_NOEXIT, "Expected %s segment size is wrong: content = %04" PRIvalue_t_hex ", expected = %04" PRIvalue_t_hex "\n",
                variant, base, expected_base);
        error = 1;
    }

    return error;
}

static void reference_process_cmd_option_string(value_t no_of_arguments, char ** arguments, o65_option_type_t option_type, const char * option_type_str)
{
    const char * filename_comp = reference_string_argument(no_of_arguments, arguments);
    o65_option_t * option = reference_find_header_option(option_type);
    if (!option) {
        o65error(ERRORLEVEL_ERROR, "Could not find the %s header", option_type_str);
    }
    if (strcmp((char*)option->data, filename_comp) != 0) {
        o65error(ERRORLEVEL_ERROR, "%s does not match: '%s' != '%s'", option_type_str, option->data, filename_comp);
    }
}

static void reference_process_cmd_option_value(value_t no_of_arguments, char ** arguments, o65_option_type_t option_type, const char * option_type_str)
{
    const value_t value_comp = reference_integer_argument(arguments);
    o65_option_t * option = reference_find_header_option(option_type);
    if (!option) {
        o65error(ERRORLEVEL_ERROR, "Could not find the %s header", option_type_str);
    }
    if (option->data[0] != value_comp) {
        o65error(ERRORLEVEL_ERROR, "%s does not match: 0x%02" PRIvalue_t_hex " != 0x%02" PRIvalue_t_hex, option_type_str, (value_t) option->data[0], value_comp);
    }
}

static int reference_process_cmd(reference_command cmd, value_t no_of_arguments, char ** arguments)
{
    switch (cmd) {
        case CMD_FILENAME:
            reference_process_cmd_option_string(no_of_arguments, arguments, O65_OPTION_FILENAME, "filename");
            break;

        case CMD_OS:
            reference_process_cmd_option_value(no_of_arguments, arguments, O65_OPTION_OS, "OS");
            break;

        case CMD_ASSEMBLER:
            reference_process_cmd_option_string(no_of_arguments, arguments, O65_OPTION_ASSEMBLER, "assembler");
            break;

        case CMD_AUTHOR:
            reference_process_cmd_option_string(no_of_arguments, arguments, O65_OPTION_AUTHOR, "author");
            break;

        case CMD_CREATIONDATE:
            reference_process_cmd_option_string(no_of_arguments, arguments, O65_OPTION_CREATE_DATE, "creation date");
            break;


        case CMD_EXTERNAL:
        {
            const char * external_comp = reference_string_argument(no_of_arguments, arguments);
            const char * external = reference_find_external(external_comp);
            if (!external) {
                o65error(ERRORLEVEL_ERROR, "Could not find the external '%s'", external_comp);
            }
            break;
        }

        case CMD_EXTERNALSCOUNT:
        {
            const value_t value_comp = reference_integer_argument(arguments);
            if (o65_param.externals_count != value_comp) {
                o65error(ERRORLEVEL_ERROR, "Count of externals does not match: 0x%02" PRIvalue_t_hex " != 0x%02" PRIvalue_t_hex, o65_param.externals_count, value_comp);
            }
            break;
        }

        case CMD_GLOBAL:
        {
            const char * global_comp = reference_string_argument(no_of_arguments, arguments);
            const o65_global_t * global = reference_find_global(global_comp);
            if (!global) {
                o65error(ERRORLEVEL_ERROR, "Could not find the global '%s'", global_comp);
            }
            break;
        }

        case CMD_GLOBALSCOUNT:
        {
            const value_t value_comp = reference_integer_argument(arguments);
            if (o65_param.globals_count != value_comp) {
                o65error(ERRORLEVEL_ERROR, "Count of globals does not match: 0x%02" PRIvalue_t_hex " != 0x%02" PRIvalue_t_hex, o65_param.globals_count, value_comp);
            }
            break;
        }

        case CMD_TEXT_SEGMENT:
            if (reference_check_segment("TEXT", arguments, o65_param.tbase, o65_param.tlen)) exit(1);
            break;

        case CMD_DATA_SEGMENT:
            if (reference_check_segment("DATA", arguments, o65_param.dbase, o65_param.dlen)) exit(1);
            break;

        case CMD_BSS_SEGMENT:
            if (reference_check_segment("BSS",  arguments, o65_param.bbase, o65_param.blen)) exit(1);
            break;

        case CMD_ZERO_SEGMENT:
            if (reference_check_segment("ZERO", arguments, o65_param.zbase, o65_param.zlen)) exit(1);
            break;

        case CMD_STACK_SEGMENT:
            if (reference_check_segment("STACK", arguments, -1,              o65_param.stack)) exit(1);
            break;

        case CMD_TEXT_RAW:
            if (reference_check_text_raw(arguments)) exit(1);
            break;

        case CMD_DATA_RAW:
            if (reference_check_data_raw(arguments)) exit(1);
            break;

        case CMD_RELOC_TEXT:
            if (reference_check_reloc_text(arguments)) exit(1);
            break;

        case CMD_RELOC_TEXT_RAW:
            if (reference_check_reloc_text_raw(arguments)) exit(1);
            break;

        case CMD_RELOC_DATA:
            if (reference_check_reloc_data(arguments)) exit(1);
            break;

        case CMD_RELOC_DATA_RAW:
            if (reference_check_reloc_data_raw(arguments)) exit(1);
            break;

        case CMD_UNKNOWN:
            break;

        default:
            break;
    }

    return 0;
}

static int reference_split_commandline(char * cmdline, value_t max_no_arguments, char ** arguments)
{
    value_t no_arguments = 0;

    value_t readptr = 0;
    value_t writeptr = 0;

    if ((cmdline[0] == 0) || (cmdline[0] == '\r') || (cmdline[0] == '#')) {
        arguments[0] = NULL;
        cmdline[0] = 0;
        return 0;
    }

    while (1) {
        int is_quote_mode = 0;

        char * start_argument = NULL;
        int    end_argument = 0;
        char   ch;

        do {
            ch = cmdline[readptr++];

            switch (ch) {
                case '\t':
                    ch = ' ';
                    /* FALL THROUGH */

                case ' ':
                    if (start_argument != 0) {
                        if (!is_quote_mode) {
                            cmdline[writeptr++] = 0;
                            end_argument = 1;
                            break;
                        }
                    }
                    if (is_quote_mode) {
                        cmdline[writeptr++] = ch;
                    }
                    else if (start_argument != 0) {
                        cmdline[writeptr++] = 0;
                        end_argument = 1;
                    }
                    break;

                case '"':
                    if (start_argument == 0) {
                        /* this starts a new argument */
                        start_argument = &cmdline[writeptr];
                    }
                    else {
                        /* this ends an argument */
                        end_argument = 1;
                        cmdline[writeptr++] = 0;
                    }
                    is_quote_mode = ! is_quote_mode;
                    break;

                case '\\':
                    /* Take the next char literally, without more processing */
                    ch = cmdline[readptr++];
                    cmdline[writeptr++] = ch;
                    if (ch != 0) {
                        break;
                    }
                    /* FALL THROUGH */

                case '\r':
                    /* FALL THROUGH */
                case '\n':
                    ch = 0;
                    /* FALL THROUGH */

                case 0:
                    end_argument = 1;
                    cmdline[writeptr++] = 0;
                    break;

                default:
                    if (start_argument == 0) {
                        start_argument = &cmdline[writeptr];
                    }
                    cmdline[writeptr++] = ch;
                    break;
            }

        } while (end_argument == 0);

        if (start_argument != 0) {
            arguments[no_arguments++] = start_argument;

            if (no_arguments >= max_no_arguments) {
                o65error(ERRORLEVEL_FATAL, "Commandline is too long, aborting!");
            }

            start_argument = NULL;
            end_argument = 0;
        }
        else {
            break;
        }

    };

    arguments[no_arguments] = NULL;

    return no_arguments;
}

int o65_check_reference(file_t * o65_file, const char * filename)
{
    char * inputline = NULL;

    FILE * reference_file = NULL;

    o65error_filename_set(filename);
    o65error_linenumber_clear();

    reference_file = fopen(filename, "rt");
    if (!reference_file) {
        o65error(ERRORLEVEL_FATAL, "File %s cannot be opened.", filename);
    }

    do {
        const int commandline_elements_count = 20;
        char ** commandline_elements = my_alloc(sizeof(* commandline_elements), commandline_elements_count);

        o65error_linenumber_increment();

        inputline = reference_file_read_one_line(reference_file);
        if (!inputline) {
            continue;
        }

        value_t arguments_count = reference_split_commandline(inputline, commandline_elements_count, commandline_elements);
        if (arguments_count < 0) break;
        if (arguments_count == 0) continue;

        if (arguments_count == 0) break;

        reference_command cmd = get_command_from_string(commandline_elements[0]);

        if (cmd != CMD_UNKNOWN) {
            VERBOSE_FPRINTF(stderr, "Recognized command %s.\n", CMD_STRINGS[cmd]);

            int status = reference_process_cmd(cmd, arguments_count - 1, &commandline_elements[1]);
            if (status != 0) return status;
        }
        else {
            o65error(ERRORLEVEL_FATAL, "Unrecognized command %s.", commandline_elements[0]);
        }
        free(commandline_elements);

    } while (!feof(reference_file));

    fclose(reference_file);

    return 0;
}

