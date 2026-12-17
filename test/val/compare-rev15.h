/* Exercise compare operator edge cases in forward and reverse forms;
**   signed char: autos, long literals
** Note: will cause many compiler warnings:
** -- Result of comparison is always (true|false)
** -- Condition is (never|always) true
** -- Unreachable code
**
** License: Public Domain
**
** This software is provided 'as-is', without any express or implied warranty.
** In no event will the authors be held liable for any damages arising from
** the use of this software.
*/

#include <stdio.h>
#include <stdlib.h>

/* Compared values are signed and unsigned long literals */
#define NP31    -2147483647L-1
#define NP31P1  -2147483647L
#define NP24    -16777216L
#define N65536  -65536L
#define N65535  -65535L
#define N128    -128L
#define ZERO    0L
#define P127    127L
#define P65535  65535L
#define P65536  65536L
#define PM16    16776960L
#define PP24M1  16777215L
#define PP24    16777216L
#define PH15    2147418112L
#define PH23    2147483392L
#define PP31M1  2147483647L

#define UZERO   0UL
#define U1      1UL
#define U127    127UL
#define U255    255UL
#define U256    256UL
#define U65535  65535UL
#define U65536  65536UL
#define UM16    16776960UL
#define UP24    16777216UL
#define UP31M1  2147483647UL
#define UP31    2147483648UL
#define UH16M1  4294901759UL
#define UH16    4294901760UL
#define UH24    4294967040UL
#define UP32M2  4294967294UL
#define UP32M1  4294967295UL

/* Values to be tested by the driver */
typedef struct cmpop {
    signed char testval;    /* Value under test */
    signed char expect[32]; /* Expected: -1 = less; 0 = equal; 1 = greater */
} cmpop;

#define NUM_VALUES 10

static const cmpop cmpops[NUM_VALUES] = {
    /*                          signed longs                                                         unsigned longs                                  */
    /* Value   -2^31       -2^16   -2^7  0          2^16        2^24      2^31-1   0U  1U        2U^8    2U^16   2U^24   2U^31    H16        2U^32-1 */
    { -128,   {  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1 } },
    { -127,   {  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1 } },
    { -126,   {  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1 } },
    { -2,     {  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1 } },
    { -1,     {  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0 } },
    {  0,     {  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1,    0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  1,     {  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  2,     {  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  126,   {  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  127,   {  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
};


/* Signed char to signed and unsigned long literal compares.
** The compare driver is broken up into multiple functions to ease
** optimizations. Compilation of large functions takes a long time.
*/

void schar_loc_to_llit_00(void)
{
#define EXP_CHUNK 0
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, NP31);
        ++exp;
        MUST_COMPARE(v, *exp, NP31P1);
        ++exp;
        MUST_COMPARE(v, *exp, NP24);
        ++exp;
        MUST_COMPARE(v, *exp, N65536);
    }
#undef EXP_CHUNK
}

void schar_loc_to_llit_20(void)
{
#define EXP_CHUNK 4
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, N65535);
        ++exp;
        MUST_COMPARE(v, *exp, N128);
        ++exp;
        MUST_COMPARE(v, *exp, ZERO);
        ++exp;
        MUST_COMPARE(v, *exp, P127);
    }
#undef EXP_CHUNK
}

void schar_loc_to_llit_40(void)
{
#define EXP_CHUNK 8
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, P65535);
        ++exp;
        MUST_COMPARE(v, *exp, P65536);
        ++exp;
        MUST_COMPARE(v, *exp, PM16);
        ++exp;
        MUST_COMPARE(v, *exp, PP24M1);
    }
#undef EXP_CHUNK
}

void schar_loc_to_llit_60(void)
{
#define EXP_CHUNK 12
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, PP24);
        ++exp;
        MUST_COMPARE(v, *exp, PH15);
        ++exp;
        MUST_COMPARE(v, *exp, PH23);
        ++exp;
        MUST_COMPARE(v, *exp, PP31M1);
    }
#undef EXP_CHUNK
}

void schar_loc_to_llit_80(void)
{
#define EXP_CHUNK 16
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, UZERO);
        ++exp;
        MUST_COMPARE(v, *exp, U1);
        ++exp;
        MUST_COMPARE(v, *exp, U127);
        ++exp;
        MUST_COMPARE(v, *exp, U255);
    }
#undef EXP_CHUNK
}

void schar_loc_to_llit_A0(void)
{
#define EXP_CHUNK 20
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, U256);
        ++exp;
        MUST_COMPARE(v, *exp, U65535);
        ++exp;
        MUST_COMPARE(v, *exp, U65536);
        ++exp;
        MUST_COMPARE(v, *exp, UM16);
    }
#undef EXP_CHUNK
}

void schar_loc_to_llit_C0(void)
{
#define EXP_CHUNK 24
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, UP24);
        ++exp;
        MUST_COMPARE(v, *exp, UP31M1);
        ++exp;
        MUST_COMPARE(v, *exp, UP31);
        ++exp;
        MUST_COMPARE(v, *exp, UH16M1);
    }
#undef EXP_CHUNK
}

void schar_loc_to_llit_E0(void)
{
#define EXP_CHUNK 28
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, UH16);
        ++exp;
        MUST_COMPARE(v, *exp, UH24);
        ++exp;
        MUST_COMPARE(v, *exp, UP32M2);
        ++exp;
        MUST_COMPARE(v, *exp, UP32M1);
    }
#undef EXP_CHUNK
}

int main(void)
{
    marker = 0x01;

    schar_loc_to_llit_00();
    schar_loc_to_llit_20();
    schar_loc_to_llit_40();
    schar_loc_to_llit_60();
    schar_loc_to_llit_80();
    schar_loc_to_llit_A0();
    schar_loc_to_llit_C0();
    schar_loc_to_llit_E0();

    printf(TEST_NAME " failures: %d\n", failures);

    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
