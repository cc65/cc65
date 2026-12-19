/* Exercise compare operator edge cases in forward and reverse forms;
**   unsigned int: literals, autos.
** Note: will cause many compiler warnings:
** -- Result of comparison is always (true|false)
** -- Condition is (never|always) true
**
** TODO: Enable BUG_3061_FIXED cases once issue #3061 is fixed.
**
** License: Public Domain
**
** This software is provided 'as-is', without any express or implied warranty.
** In no event will the authors be held liable for any damages arising from
** the use of this software.
*/

#include <stdio.h>
#include <stdlib.h>

/* Compared values are signed and unsigned literals */
#define N32768  -32767-1
#define N32767  -32767
#define N257    -257
#define N256    -256
#define N255    -255
#define N1      -1
#define ZERO    0
#define P1      1
#define P255    255
#define P256    256
#define P257    257
#define P32511  32511
#define P32512  32512
#define P32767  32767
#define P65536  65536L
#define PP24    16777216L
#define PP31M1  2147483647L

#define UN65536 -65536UL
#define UN32768 -32768U
#define UN32767 -32767U
#define UN256   -256U
#define UN255   -255U
#define UN1     -1U
#define UZERO   0U
#define U32768  32768U
#define U65279  65279U
#define U65280  65280U
#define U65534  65534U
#define U65535  65535U
#define UP24    16777216UL
#define UP31    2147483648UL
#define UP32M1  4294967295UL

/* Not tested by the table driver */
#define NP31    -2147483647L-1
#define NP24    -16777216L
#define N65536  -65536L
#define UN65535 -65535U

/* Values to be tested by the driver */
typedef struct cmpop {
    unsigned int testval;   /* Value under test */
    signed char expect[32]; /* Expected: -1 = less; 0 = equal; 1 = greater */
} cmpop;

#define NUM_VALUES 22

static const cmpop cmpops[NUM_VALUES] = {
    /*                            signed ints/longs                                                       unsigned ints/longs                         */
    /* Value       -2^15       -2^8     -1   0   1      2^8                 2^16        -2U^16      -2U^8     -1U  0U 2U^15              2U^24        */
    {  0U,        { -1, -1, -1, -1, -1, -1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  0, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  1U,        { -1, -1, -1, -1, -1, -1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  2U,        { -1, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  127U,      { -1, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  128U,      { -1, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  129U,      { -1, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  254U,      { -1, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  255U,      { -1, -1, -1, -1, -1, -1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  256U,      { -1, -1, -1, -1, -1, -1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  257U,      { -1, -1, -1, -1, -1, -1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32511U,    { -1, -1, -1, -1, -1, -1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32512U,    { -1, -1, -1, -1, -1, -1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32513U,    { -1, -1, -1, -1, -1, -1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32766U,    { -1, -1, -1, -1, -1, -1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32767U,    { -1, -1, -1, -1, -1, -1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32768U,    { -3, -1, -1, -1, -1, -1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1,   -1, -3, -1, -1, -1, -1,  1,  0, -1, -1, -1, -1, -1, -1, -1 } },
    {  32769U,    { -3, -3, -1, -1, -1, -1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1,   -1, -3, -3, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65279U,    { -3, -3, -3, -1, -1, -1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1,   -1, -3, -3, -1, -1, -1,  1,  1,  0, -1, -1, -1, -1, -1, -1 } },
    {  65280U,    { -3, -3, -3, -3, -1, -1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1,   -1, -3, -3, -3, -1, -1,  1,  1,  1,  0, -1, -1, -1, -1, -1 } },
    {  65281U,    { -3, -3, -3, -3, -3, -1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1,   -1, -3, -3, -3, -3, -1,  1,  1,  1,  1, -1, -1, -1, -1, -1 } },
    {  65534U,    { -3, -3, -3, -3, -3, -1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1,   -1, -3, -3, -3, -3, -1,  1,  1,  1,  1,  0, -1, -1, -1, -1 } },
    {  65535U,    { -3, -3, -3, -3, -3, -3,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1,   -1, -3, -3, -3, -3, -3,  1,  1,  1,  1,  1,  0, -1, -1, -1 } },
};


/* Unsigned int to signed and unsigned literal compares.
** The compare driver is broken up into multiple functions to ease
** optimizations. Compilation of large functions takes a long time.
*/

void uint_loc_to_slit_00(void)
{
#define EXP_CHUNK 0
    unsigned int v;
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

void uint_loc_to_slit_20(void)
{
#define EXP_CHUNK 4
    unsigned int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, N255);
        ++exp;
        MUST_COMPARE(v, *exp, N1);
        ++exp;
        MUST_COMPARE(v, *exp, ZERO);
        ++exp;
        MUST_COMPARE(v, *exp, P1);
    }
#undef EXP_CHUNK
}

void uint_loc_to_slit_40(void)
{
#define EXP_CHUNK 8
    unsigned int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, P255);
        ++exp;
        MUST_COMPARE(v, *exp, P256);
        ++exp;
        MUST_COMPARE(v, *exp, P257);
        ++exp;
        MUST_COMPARE(v, *exp, P32511);
    }
#undef EXP_CHUNK
}

void uint_loc_to_slit_60(void)
{
#define EXP_CHUNK 12
    unsigned int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, P32512);
        ++exp;
        MUST_COMPARE(v, *exp, P32767);
        ++exp;
        MUST_COMPARE(v, *exp, P65536);
        ++exp;
        MUST_COMPARE(v, *exp, PP24);
    }
#undef EXP_CHUNK
}

void uint_loc_to_slit_80(void)
{
#define EXP_CHUNK 16
    unsigned int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, PP31M1);
        ++exp;
        MUST_COMPARE(v, *exp, UN65536);
        ++exp;
        MUST_COMPARE(v, *exp, UN32768);
        ++exp;
        MUST_COMPARE(v, *exp, UN32767);
    }
#undef EXP_CHUNK
}

void uint_loc_to_slit_A0(void)
{
#define EXP_CHUNK 20
    unsigned int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, UN256);
        ++exp;
        MUST_COMPARE(v, *exp, UN255);
        ++exp;
        MUST_COMPARE(v, *exp, UN1);
        ++exp;
        MUST_COMPARE(v, *exp, UZERO);
    }
#undef EXP_CHUNK
}

void uint_loc_to_slit_C0(void)
{
#define EXP_CHUNK 24
    unsigned int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, U32768);
        ++exp;
        MUST_COMPARE(v, *exp, U65279);
        ++exp;
        MUST_COMPARE(v, *exp, U65280);
        ++exp;
        MUST_COMPARE(v, *exp, U65534);
    }
#undef EXP_CHUNK
}

void uint_loc_to_slit_E0(void)
{
#define EXP_CHUNK 28
    unsigned int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, U65535);
        ++exp;
        MUST_COMPARE(v, *exp, UP24);
        ++exp;
        MUST_COMPARE(v, *exp, UP31);
        ++exp;
        MUST_COMPARE(v, *exp, UP32M1);
    }
#undef EXP_CHUNK
}

void uint_loc_to_slit_E1(void)
{
    unsigned int v;

    /* Special signed to unsigned conversion cases */
    if (sizeof(v) == 2) {
        marker = 0xE100; /* +8 for each macro */
        v = 0U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, N65536);
        MUST_BE_LESS_THAN(v, UN65535);

        marker = 0xE200; /* +8 for each macro */
        v = 1U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, N65536);
        MUST_BE_EQUAL(v, UN65535);

        marker = 0xE300; /* +8 for each macro */
        v = 2U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, N65536);
        MUST_BE_GREATER_THAN(v, UN65535);

        marker = 0xE400; /* +8 for each macro */
        v = 32768U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, N65536);
        MUST_BE_GREATER_THAN(v, UN65535);
        MUST_BE_EQUAL(v, N32768);
        MUST_BE_EQUAL(v, UN32768);
    }
}

void uint_loc_to_slit_E5(void)
{
    unsigned int v;

    /* Special signed to unsigned conversion cases */
    if (sizeof(v) == 2) {
        marker = 0xE500; /* +8 for each macro */
        v = 32769U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, N65536);
#if BUG_3061_FIXED
        MUST_BE_GREATER_THAN(v, N32768);
#endif
        MUST_BE_GREATER_THAN(v, UN65535);
        MUST_BE_GREATER_THAN(v, UN32768);
        MUST_BE_EQUAL(v, N32767);
        MUST_BE_EQUAL(v, UN32767);

        marker = 0xE600; /* +8 for each macro */
        v = 65280U;
#if BUG_3061_FIXED
        MUST_BE_GREATER_THAN(v, N32768);
        MUST_BE_GREATER_THAN(v, N257);
#endif
        MUST_BE_GREATER_THAN(v, UN65535);
        MUST_BE_GREATER_THAN(v, UN32768);
        MUST_BE_EQUAL(v, N256);
        MUST_BE_EQUAL(v, UN256);
        MUST_BE_LESS_THAN(v, N1);
    }
}

void uint_loc_to_slit_E7(void)
{
    unsigned int v;

    /* Special signed to unsigned conversion cases */
    if (sizeof(v) == 2) {
        marker = 0xE700; /* +8 for each macro */
        v = 65534U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, NP24);
        MUST_BE_GREATER_THAN(v, N65536);
#if BUG_3061_FIXED
        MUST_BE_GREATER_THAN(v, N32768);
        MUST_BE_GREATER_THAN(v, N32767);
        MUST_BE_GREATER_THAN(v, N257);
        MUST_BE_GREATER_THAN(v, N256);
        MUST_BE_GREATER_THAN(v, N255);
#endif
        MUST_BE_GREATER_THAN(v, UN65535);
        MUST_BE_GREATER_THAN(v, UN32768);
        MUST_BE_GREATER_THAN(v, UN32767);
        MUST_BE_GREATER_THAN(v, UN256);
        MUST_BE_LESS_THAN(v, N1);
    }
}

void uint_loc_to_slit_E8(void)
{
    unsigned int v;

    /* Special signed to unsigned conversion cases */
    if (sizeof(v) == 2) {
        marker = 0xE800; /* +8 for each macro */
        v = 65535U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, NP24);
        MUST_BE_GREATER_THAN(v, N65536);
#if BUG_3061_FIXED
        MUST_BE_GREATER_THAN(v, N32768);
        MUST_BE_GREATER_THAN(v, N32767);
        MUST_BE_GREATER_THAN(v, N257);
        MUST_BE_GREATER_THAN(v, N256);
        MUST_BE_GREATER_THAN(v, N255);
#endif
        MUST_BE_GREATER_THAN(v, UN65535);
        MUST_BE_GREATER_THAN(v, UN32768);
        MUST_BE_GREATER_THAN(v, UN32767);
        MUST_BE_GREATER_THAN(v, UN256);
        MUST_BE_EQUAL(v, N1);
    }
}

int main(void)
{
    marker = 0x01;

    uint_loc_to_slit_00();
    uint_loc_to_slit_20();
    uint_loc_to_slit_40();
    uint_loc_to_slit_60();
    uint_loc_to_slit_80();
    uint_loc_to_slit_A0();
    uint_loc_to_slit_C0();
    uint_loc_to_slit_E0();

    uint_loc_to_slit_E1();
    uint_loc_to_slit_E5();
    uint_loc_to_slit_E7();
    uint_loc_to_slit_E8();

    printf(TEST_NAME " failures: %d\n", failures);

    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
