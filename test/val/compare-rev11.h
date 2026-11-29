/* Exercise compare operator edge cases in forward and reverse forms;
**   signed char: literals, autos.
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

/* Compared values are signed and unsigned int literals */
#define N32768  -32767-1
#define N32767  -32767
#define N257    -257
#define N256    -256
#define N255    -255
#define N129    -129
#define N128    -128
#define N127    -127
#define N1      -1
#define ZERO    0
#define P1      1
#define P127    127
#define P128    128
#define P129    129
#define P255    255
#define P256    256
#define P32767  32767

#define UN32768 -32768U
#define UN32767 -32767U
#define UN256   -256U
#define UN255   -255U
#define UN128   -128U
#define UN127   -127U
#define UN1     -1U
#define UZERO   0U
#define U1      1U
#define U255    255U
#define U256    256U
#define U32767  32767U
#define U32768  32768U

/* Not tested by the table driver */
#define UN65535 -65535U
#define U65280  65280U
#define U65534  65534U
#define U65535  65535U

/* Values to be tested by the driver */
typedef struct cmpop {
    signed char testval;    /* Value under test */
    signed char expect[30]; /* Expected: -1 = less; 0 = equal; 1 = greater */
} cmpop;

#define NUM_VALUES 10

static const cmpop cmpops[NUM_VALUES] = {
    /*                     signed ints                                                         unsigned ints                                */
    /* Value  -2^15        -2^8        -2^7     -1   0   1      2^7         2^8      -2U^15  -2U^8   -2U^7    -1U  0U  1U     2U^8    2U^15 */
    { -128,   {  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  0, -1, -1,  1,  1,  1,  1,  1,  1 } },
    { -127,   {  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1,  0, -1,  1,  1,  1,  1,  1,  1 } },
    { -126,   {  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1,  1, -1,  1,  1,  1,  1,  1,  1 } },
    { -2,     {  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1,  1, -1,  1,  1,  1,  1,  1,  1 } },
    { -1,     {  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1,  1,  0,  1,  1,  1,  1,  1,  1 } },
    {  0,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1, -1,  0, -1, -1, -1, -1, -1 } },
    {  1,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1, -1,  1,  0, -1, -1, -1, -1 } },
    {  2,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1 } },
    {  126,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1 } },
    {  127,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1 } },
};


/* Signed char to signed and unsigned int literal compares.
** The compare driver is broken up into multiple functions to ease
** optimizations. Compilation of large functions takes a long time.
*/

void schar_loc_to_slit_00(void)
{
#define EXP_CHUNK 0
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, N32768);
        ++exp;
        MUST_COMPARE(v, *exp, N32767);
        ++exp;
        MUST_COMPARE(v, *exp, N257);
        ++exp;
        MUST_COMPARE(v, *exp, N256);
    }
#undef EXP_CHUNK
}

void schar_loc_to_slit_20(void)
{
#define EXP_CHUNK 4
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, N255);
        ++exp;
        MUST_COMPARE(v, *exp, N129);
        ++exp;
        MUST_COMPARE(v, *exp, N128);
        ++exp;
        MUST_COMPARE(v, *exp, N127);
    }
#undef EXP_CHUNK
}

void schar_loc_to_slit_40(void)
{
#define EXP_CHUNK 8
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, N1);
        ++exp;
        MUST_COMPARE(v, *exp, ZERO);
        ++exp;
        MUST_COMPARE(v, *exp, P1);
        ++exp;
        MUST_COMPARE(v, *exp, P127);
    }
#undef EXP_CHUNK
}

void schar_loc_to_slit_60(void)
{
#define EXP_CHUNK 12
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, P128);
        ++exp;
        MUST_COMPARE(v, *exp, P129);
        ++exp;
        MUST_COMPARE(v, *exp, P255);
        ++exp;
        MUST_COMPARE(v, *exp, P256);
    }
#undef EXP_CHUNK
}

void schar_loc_to_slit_80(void)
{
#define EXP_CHUNK 16
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, P32767);
        ++exp;
        MUST_COMPARE(v, *exp, UN32768);
        ++exp;
        MUST_COMPARE(v, *exp, UN32767);
        ++exp;
        MUST_COMPARE(v, *exp, UN256);
    }
#undef EXP_CHUNK
}

void schar_loc_to_slit_A0(void)
{
#define EXP_CHUNK 20
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, UN255);
        ++exp;
        MUST_COMPARE(v, *exp, UN128);
        ++exp;
        MUST_COMPARE(v, *exp, UN127);
        ++exp;
        MUST_COMPARE(v, *exp, UN1);
    }
#undef EXP_CHUNK
}

void schar_loc_to_slit_C0(void)
{
#define EXP_CHUNK 24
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
        MUST_COMPARE(v, *exp, U255);
        ++exp;
        MUST_COMPARE(v, *exp, U256);
    }
#undef EXP_CHUNK
}

void schar_loc_to_slit_E0(void)
{
#define EXP_CHUNK 28
    signed char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, U32767);
        ++exp;
        MUST_COMPARE(v, *exp, U32768);
    }
#undef EXP_CHUNK
}

void schar_loc_to_slit_E1(void)
{
    signed char v;

    /* Special signed char to unsigned promotion cases */
    if (sizeof(U65535) == 2) {
        marker = 0xE100; /* +8 for each macro */
        v = -128;
        MUST_BE_GREATER_THAN(v, UN65535);
        MUST_BE_GREATER_THAN(v, U65280);
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE200; /* +8 for each macro */
        v = -127;
        MUST_BE_GREATER_THAN(v, UN65535);
        MUST_BE_GREATER_THAN(v, U65280);
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);
    }
}

void schar_loc_to_slit_E3(void)
{
    signed char v;

    /* Special signed char to unsigned promotion cases */
    if (sizeof(U65535) == 2) {
        marker = 0xE300; /* +8 for each macro */
        v = -2;
        /* special cases: -2 to uint promotion */
        MUST_BE_GREATER_THAN(v, UN65535);
        MUST_BE_GREATER_THAN(v, U65280);
        MUST_BE_EQUAL(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE400; /* +8 for each macro */
        v = -1;
        /* special cases: -1 to uint promotion */
        MUST_BE_GREATER_THAN(v, UN65535);
        MUST_BE_GREATER_THAN(v, U65280);
        MUST_BE_GREATER_THAN(v, U65534);
        MUST_BE_EQUAL(v, U65535);
    }
}

void schar_loc_to_slit_E5(void)
{
    signed char v;

    /* Special signed char to unsigned promotion cases */
    if (sizeof(U65535) == 2) {
        marker = 0xE500; /* +8 for each macro */
        v = 1;
        MUST_BE_EQUAL(v, UN65535);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE600; /* +8 for each macro */
        v = 2;
        MUST_BE_GREATER_THAN(v, UN65535);
        MUST_BE_LESS_THAN(v, U65280);
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE700; /* +8 for each macro */
        v = 127;
        MUST_BE_GREATER_THAN(v, UN65535);
        MUST_BE_LESS_THAN(v, U65280);
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);
    }
}

int main(void)
{
    marker = 0x01;

    schar_loc_to_slit_00();
    schar_loc_to_slit_20();
    schar_loc_to_slit_40();
    schar_loc_to_slit_60();
    schar_loc_to_slit_80();
    schar_loc_to_slit_A0();
    schar_loc_to_slit_C0();
    schar_loc_to_slit_E0();

    schar_loc_to_slit_E1();
    schar_loc_to_slit_E3();
    schar_loc_to_slit_E5();

    printf(TEST_NAME " failures: %d\n", failures);

    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
