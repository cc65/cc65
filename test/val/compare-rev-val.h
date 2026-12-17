/* Exercise compare operator cases in forward and reverse forms.
** Common test framework and macros for compare value (0,1) context.
**
** License: Public Domain
**
** This software is provided 'as-is', without any express or implied warranty.
** In no event will the authors be held liable for any damages arising from
** the use of this software.
*/

#include <stdio.h>

/* Total failures */
static unsigned failures = 0;

/* To track the asm code, search for marker value */
static unsigned marker = 0;

static int opres = 0;


#define VALUE_RESULT_BITMASK(v1, v2)  \
    opres = ((v1) < (v2)); \
    opres += ((v2) > (v1)) << 1; \
    opres += ((v1) > (v2)) << 2; \
    opres += ((v2) < (v1)) << 3; \
    opres += ((v1) <= (v2)) << 4; \
    opres += ((v2) >= (v1)) << 5; \
    opres += ((v1) >= (v2)) << 6; \
    opres += ((v2) <= (v1)) << 7;

/* Expected <, > fail / <=, => succeed -- equality */
#define MUST_BE_EQUAL(v1, v2)  \
    VALUE_RESULT_BITMASK(v1, v2); \
    if (opres != 0xF0) { fail(#v1 " eq " #v2); } else { success(); }

/* Expected <, <= fail / >, => succeed in forward form, and
**  <, <= succeed / >, => fail in reverse form. */
#define MUST_BE_GREATER_THAN(v1, v2)  \
    VALUE_RESULT_BITMASK(v1, v2); \
    if (opres != 0xCC) { fail(#v1 " gt " #v2); } else { success(); }

/* Expected <, <= succeed / >, => fail in forward form, and
**  <, <= fail / >, => succeed in reverse form. */
#define MUST_BE_LESS_THAN(v1, v2)  \
    VALUE_RESULT_BITMASK(v1, v2); \
    if (opres != 0x33) { fail(#v1 " lt " #v2); } else { success(); }

#define TEST_NOT_RUN()  \
    (marker += 8)

#define MUST_COMPARE(v1, rel, v2) \
        switch (rel) { \
            case -1:    MUST_BE_LESS_THAN(v1, v2);      break; \
            case  0:    MUST_BE_EQUAL(v1, v2);          break; \
            case  1:    MUST_BE_GREATER_THAN(v1, v2);   break; \
            default:    TEST_NOT_RUN(); \
        }

/* Print a fail message and provide a primary barrier for next test */
static void fail(const char* cond)
{
    failures += 1;
    printf(TEST_NAME ": failure at marker $%04X, %s\n", marker, cond);
    marker += 8;
}

/* Provide a primary barrier for next test */
static void success()
{
    marker += 8;
}
