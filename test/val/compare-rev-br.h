/* Exercise compare operator cases in forward and reverse forms.
** Common test framework and macros for branch context.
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
/* Something for compiler to do between tests */
static int successes = 0;

/* To track the asm code, search for marker value */
static unsigned marker = 0;

#define OP_MUST_FAIL(cond)      if (cond) { fail(#cond); } else { success(); }
#define OP_MUST_SUCCEED(cond)   if (cond) { success(); } else { fail(#cond); }

/* Expected <, > fail / <=, => succeed -- equality */
#define MUST_BE_EQUAL(v1, v2)  \
    OP_MUST_FAIL((v1) < (v2)); \
    OP_MUST_FAIL((v2) > (v1)); \
    OP_MUST_FAIL((v1) > (v2)); \
    OP_MUST_FAIL((v2) < (v1)); \
    OP_MUST_SUCCEED((v1) <= (v2)); \
    OP_MUST_SUCCEED((v2) >= (v1)); \
    OP_MUST_SUCCEED((v1) >= (v2)); \
    OP_MUST_SUCCEED((v2) <= (v1))

/* Expected <, <= fail / >, => succeed in forward form, and
**  <, <= succeed / >, => fail in reverse form. */
#define MUST_BE_GREATER_THAN(v1, v2)  \
    OP_MUST_FAIL((v1) < (v2)); \
    OP_MUST_FAIL((v2) > (v1)); \
    OP_MUST_SUCCEED((v1) > (v2)); \
    OP_MUST_SUCCEED((v2) < (v1)); \
    OP_MUST_FAIL((v1) <= (v2)); \
    OP_MUST_FAIL((v2) >= (v1)); \
    OP_MUST_SUCCEED((v1) >= (v2)); \
    OP_MUST_SUCCEED((v2) <= (v1))

/* Expected <, <= succeed / >, => fail in forward form, and
**  <, <= fail / >, => succeed in reverse form. */
#define MUST_BE_LESS_THAN(v1, v2)  \
    OP_MUST_SUCCEED((v1) < (v2)); \
    OP_MUST_SUCCEED((v2) > (v1)); \
    OP_MUST_FAIL((v1) > (v2)); \
    OP_MUST_FAIL((v2) < (v1)); \
    OP_MUST_SUCCEED((v1) <= (v2)); \
    OP_MUST_SUCCEED((v2) >= (v1)); \
    OP_MUST_FAIL((v1) >= (v2)); \
    OP_MUST_FAIL((v2) <= (v1))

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
    marker += 1;
}

/* Provide a primary barrier for next test */
static void success()
{
    /* Trash the primary */
    int var1 = failures + 1;
    if (var1 != 0) {
        successes += 1;
    }
    marker += 1;
}
