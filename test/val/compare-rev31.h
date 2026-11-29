/* Exercise compare operator edge cases in forward and reverse forms;
**   signed int: literals, autos.
** Note: will cause many compiler warnings:
** -- Result of comparison is always (true|false)
** -- Condition is (never|always) true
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
#define NP31    -2147483647L-1
#define NP24    -16777216L
#define N65536  -65536L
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
#define P32512  32512
#define P32767  32767
#define P65536  65536L
#define PP24    16777216L
#define PP31M1  2147483647L

#define UN65535 -65535U
#define UN32768 -32768U
#define UN32767 -32767U
#define UN256   -256U
#define UN255   -255U
#define UN1     -1U
#define UZERO   0U
#define U1      1U
#define U255    255U
#define U256    256U
#define U32767  32767U
#define U32768  32768U
#define UP32M1  4294967295UL

/* Not tested by the table driver */
#define U65280  65280U
#define U65534  65534U
#define U65535  65535U
#define U65536  65536UL

/* Values to be tested by the driver */
typedef struct cmpop {
    signed int testval;     /* Value under test */
    signed char expect[32]; /* Expected: -1 = less; 0 = equal; 1 = greater */
} cmpop;

#define NUM_VALUES 25

static const cmpop cmpops[NUM_VALUES] = {
    /*                            signed ints/longs                                                           unsigned ints/longs                     */
    /* Value           -2^24   -2^15       -2^8     -1   0   1      2^8             2^16   2^31-1   -2U^15  -2U^8     -1U  0U  1U     2U^8   2U^15    */
    { -32767-1,   {  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  0, -1, -1, -1, -1,  1,  1,  1,  1,  1, -3, -1 } },
    { -32767,     {  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  0, -1, -1, -1,  1,  1,  1,  1,  1,  1, -1 } },
    { -32766,     {  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1, -1, -1, -1,  1,  1,  1,  1,  1,  1, -1 } },
    { -257,       {  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1, -1, -1, -1,  1,  1,  1,  1,  1,  1, -1 } },
    { -256,       {  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  0, -1, -1,  1,  1,  1,  1,  1,  1, -1 } },
    { -255,       {  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  0, -1,  1,  1,  1,  1,  1,  1, -1 } },
    { -129,       {  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1, -1,  1,  1,  1,  1,  1,  1, -1 } },
    { -128,       {  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1, -1,  1,  1,  1,  1,  1,  1, -1 } },
    { -127,       {  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1, -1,  1,  1,  1,  1,  1,  1, -1 } },
    { -2,         {  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1, -1,  1,  1,  1,  1,  1,  1, -1 } },
    { -1,         {  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,    1,  1,  1,  1,  1,  0,  1,  1,  1,  1,  1,  1,  0 } },
    {  0,         {  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1,   -1, -1, -1, -1, -1, -1,  0, -1, -1, -1, -1, -1, -1 } },
    {  1,         {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1,   -3, -1, -1, -1, -1, -1,  1,  0, -1, -1, -1, -1, -1 } },
    {  2,         {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1,   -3, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1 } },
    {  127,       {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1,   -3, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1 } },
    {  128,       {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1,   -3, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1 } },
    {  129,       {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1,   -3, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1 } },
    {  255,       {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1,   -3, -1, -1, -1, -1, -1,  1,  1,  0, -1, -1, -1, -1 } },
    {  256,       {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1,   -3, -1, -1, -1, -1, -1,  1,  1,  1,  0, -1, -1, -1 } },
    {  257,       {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1,   -3, -1, -1, -1, -1, -1,  1,  1,  1,  1, -1, -1, -1 } },
    {  32511,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1,   -3, -1, -1, -1, -1, -1,  1,  1,  1,  1, -1, -1, -1 } },
    {  32512,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1,   -3, -1, -1, -1, -1, -1,  1,  1,  1,  1, -1, -1, -1 } },
    {  32513,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1,   -3, -1, -1, -1, -1, -1,  1,  1,  1,  1, -1, -1, -1 } },
    {  32766,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1,   -3, -1, -1, -1, -1, -1,  1,  1,  1,  1, -1, -1, -1 } },
    {  32767,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1,   -3, -1, -1, -1, -1, -1,  1,  1,  1,  1,  0, -1, -1 } },
};


/* Signed int to signed and unsigned literal compares.
** The compare driver is broken up into multiple functions to ease
** optimizations. Compilation of large functions takes a long time.
*/

void sint_loc_to_slit_00(void)
{
#define EXP_CHUNK 0
    signed int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, NP31);
        ++exp;
        MUST_COMPARE(v, *exp, NP24);
        ++exp;
        MUST_COMPARE(v, *exp, N65536);
        ++exp;
        MUST_COMPARE(v, *exp, N32768);
    }
#undef EXP_CHUNK
}

void sint_loc_to_slit_20(void)
{
#define EXP_CHUNK 4
    signed int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, N32767);
        ++exp;
        MUST_COMPARE(v, *exp, N257);
        ++exp;
        MUST_COMPARE(v, *exp, N256);
        ++exp;
        MUST_COMPARE(v, *exp, N255);
    }
#undef EXP_CHUNK
}

void sint_loc_to_slit_40(void)
{
#define EXP_CHUNK 8
    signed int v;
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
        MUST_COMPARE(v, *exp, P255);
    }
#undef EXP_CHUNK
}

void sint_loc_to_slit_60(void)
{
#define EXP_CHUNK 12
    signed int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, P256);
        ++exp;
        MUST_COMPARE(v, *exp, P257);
        ++exp;
        MUST_COMPARE(v, *exp, P32512);
        ++exp;
        MUST_COMPARE(v, *exp, P32767);
    }
#undef EXP_CHUNK
}

void sint_loc_to_slit_80(void)
{
#define EXP_CHUNK 16
    signed int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, P65536);
        ++exp;
        MUST_COMPARE(v, *exp, PP24);
        ++exp;
        MUST_COMPARE(v, *exp, PP31M1);
        ++exp;
        MUST_COMPARE(v, *exp, UN65535);
    }
#undef EXP_CHUNK
}

void sint_loc_to_slit_A0(void)
{
#define EXP_CHUNK 20
    signed int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, UN32768);
        ++exp;
        MUST_COMPARE(v, *exp, UN32767);
        ++exp;
        MUST_COMPARE(v, *exp, UN256);
        ++exp;
        MUST_COMPARE(v, *exp, UN255);
    }
#undef EXP_CHUNK
}

void sint_loc_to_slit_C0(void)
{
#define EXP_CHUNK 24
    signed int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, UN1);
        ++exp;
        MUST_COMPARE(v, *exp, UZERO);
        ++exp;
        MUST_COMPARE(v, *exp, U1);
        ++exp;
        MUST_COMPARE(v, *exp, U255);
    }
#undef EXP_CHUNK
}

void sint_loc_to_slit_E0(void)
{
#define EXP_CHUNK 28
    signed int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, U256);
        ++exp;
        MUST_COMPARE(v, *exp, U32767);
        ++exp;
        MUST_COMPARE(v, *exp, U32768);
        ++exp;
        MUST_COMPARE(v, *exp, UP32M1);
    }
#undef EXP_CHUNK
}

void sint_loc_to_slit_E1(void)
{
    signed int v;

    /* Special signed int to unsigned conversion cases */
    if (sizeof(v) == 2) {
        marker = 0xE100; /* +8 for each macro */
        v = -32767-1;
        MUST_BE_EQUAL(v, U32768);
        MUST_BE_LESS_THAN(v, U65280);
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);
        MUST_BE_GREATER_THAN(v, U65536);

        marker = 0xE200; /* +8 for each macro */
        v = -32767;
        MUST_BE_LESS_THAN(v, U65280);
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE300; /* +8 for each macro */
        v = -256;
        MUST_BE_EQUAL(v, U65280);
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);
        MUST_BE_GREATER_THAN(v, U65536);
    }
}

void sint_loc_to_slit_E4(void)
{
    signed int v;

    /* Special signed int to unsigned conversion cases */
    if (sizeof(v) == 2) {
        marker = 0xE400; /* +8 for each macro */
        v = -255;
        MUST_BE_GREATER_THAN(v, U65280);
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE500; /* +8 for each macro */
        v = -2;
        MUST_BE_GREATER_THAN(v, U65280);
        MUST_BE_EQUAL(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE600; /* +8 for each macro */
        v = -1;
        MUST_BE_GREATER_THAN(v, U65280);
        MUST_BE_GREATER_THAN(v, U65534);
        MUST_BE_EQUAL(v, U65535);
        MUST_BE_GREATER_THAN(v, U65536);
    }
}

void sint_loc_to_slit_E7(void)
{
    signed int v;

    /* Special signed int to unsigned conversion cases */
    if (sizeof(v) == 2) {
        marker = 0xE700; /* +8 for each macro */
        v = 1;
        MUST_BE_EQUAL(v, UN65535);
        MUST_BE_LESS_THAN(v, U65536);

        marker = 0xE800; /* +8 for each macro */
        v = 2;
        MUST_BE_GREATER_THAN(v, UN65535);
        MUST_BE_LESS_THAN(v, U65280);
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE900; /* +8 for each macro */
        v = 32767;
        MUST_BE_GREATER_THAN(v, UN65535);
        MUST_BE_LESS_THAN(v, U65280);
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);
        MUST_BE_LESS_THAN(v, U65536);
    }
}

int main(void)
{
    marker = 0x01;

    sint_loc_to_slit_00();
    sint_loc_to_slit_20();
    sint_loc_to_slit_40();
    sint_loc_to_slit_60();
    sint_loc_to_slit_80();
    sint_loc_to_slit_A0();
    sint_loc_to_slit_C0();
    sint_loc_to_slit_E0();

    sint_loc_to_slit_E1();
    sint_loc_to_slit_E4();
    sint_loc_to_slit_E7();

    printf(TEST_NAME " failures: %d\n", failures);

    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
