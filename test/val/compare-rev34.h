/* Exercise compare operator array expression cases in forward and reverse forms;
**   signed int: autos, static arrays.
** Note: will cause some compiler warnings:
** -- Result of comparison is constant
**
** License: Public Domain
**
** This software is provided 'as-is', without any express or implied warranty.
** In no event will the authors be held liable for any damages arising from
** the use of this software.
*/

#include <stdio.h>
#include <stdlib.h>

/* The indexes of compared values are kept the same across different types */
static unsigned long stat_ul[26] = {
    -32768UL, -32767UL, -257UL, -256UL, -255UL, -1UL, 0UL,
    1UL, 255UL, 256UL, 257UL, 32511UL, 32512UL, 32766UL, 32767UL, 32768UL, 65280UL, 65534UL, 65535UL,
    65536UL, 16777215UL, 16777216UL, 2147483647UL, 2147483648UL, 4294967294UL, 4294967295UL
};

static long stat_l[26] = {
    -32768L, -32767L, -257L, -256L, -255L, -1L, 0L,
    1L, 255L, 256L, 257L, 32511L, 32512L, 32766L, 32767L, 32768L, 65280L, 65534L, 65535L,
    65536L, 16777215L, 16777216L, 2147483647L, 0
};

static int stat_i[26] = {
    -32767-1, -32767, -257, -256, -255, -1, 0,
    1, 255, 256, 257, 32511, 32512, 32766, 32767, 0
};

static unsigned stat_u[26] = {
    0, 0, 0, 0, 0, -1U, 0U,
    1U, 255U, 256U, 257U, 32511U, 32512U, 32766U, 32767U, 32768U, 65280U, 65534U, 65535U,
    0
};

static unsigned char stat_uc[26] = {
    0, 0, 0, 0, 0, 0, 0,
    1, 255, 0
};

/* The indexes of compared values */
static unsigned char x_m32768 = 0;
static unsigned char x_m32767 = 1;
static unsigned char x_m257 = 2;
static unsigned char x_m256 = 3;
static unsigned char x_m255 = 4;
static unsigned char x_m1 = 5;
static unsigned char x_0 = 6;
static unsigned char x_1 = 7;
static unsigned char x_255 = 8;
static unsigned char x_256 = 9;
static unsigned char x_257 = 10;
static unsigned char x_32511 = 11;
static unsigned char x_32512 = 12;
static unsigned char x_32766 = 13;
static unsigned char x_32767 = 14;
static unsigned char x_32768 = 15;
static unsigned char x_65280 = 16;
static unsigned char x_65534 = 17;
static unsigned char x_65535 = 18;
static unsigned char x_65536 = 19;
static unsigned char x_p24m1 = 20;
static unsigned char x_p24 = 21;
static unsigned char x_p31m1 = 22;
static unsigned char x_p31 = 23;
static unsigned char x_p32m2 = 24;
static unsigned char x_p32m1 = 25;

/* Compared values are static arrays. The actual types used in comparisons
** are controlled here by the defines.
*/
#define N32768  stat_i[x_m32768]
#define N32767  stat_i[x_m32767]
#define N257    stat_i[x_m257]
#define N256    stat_i[x_m256]
#define N255    stat_i[x_m255]
#define N1      stat_i[x_m1]
#define ZERO    stat_uc[x_0]
#define P1      stat_uc[x_1]
#define P255    stat_uc[x_255]
#define P256    stat_i[x_256]
#define U257    stat_u[x_257]
#define P32511  stat_i[x_32511]
#define P32512  stat_i[x_32512]
#define P32766  stat_i[x_32766]
#define P32767  stat_i[x_32767]
#define U32768  stat_u[x_32768]
#define U65280  stat_u[x_65280]
#define U65534  stat_u[x_65534]
#define U65535  stat_u[x_65535]
#define P65536  stat_l[x_65536]
#define PP24M1  stat_l[x_p24m1]
#define PP24    stat_l[x_p24]
#define PP31M1  stat_l[x_p31m1]
#define UP31    stat_ul[x_p31]
#define UP32M2  stat_ul[x_p32m2]
#define UP32M1  stat_ul[x_p32m1]

/* Values to be tested by the driver */
typedef struct cmpop {
    signed int testval;     /* Value under test */
    signed char expect[26]; /* Expected: -1 = less; 0 = equal; 1 = greater */
} cmpop;

#define NUM_VALUES 25

static const cmpop cmpops[NUM_VALUES] = {
    /* Value       -2^15       -2^8     -1   0   1      2^8                     2^15            2^16    2^24    2^31    2^32-1 */
    { -32767-1,   {  0, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1, -3, -3, -3, -3, -1, -1, -1, -1,  1, -1, -1 } },
    { -32767,     {  1,  0, -1, -1, -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1,  1, -3, -3, -3, -1, -1, -1, -1,  1, -1, -1 } },
    { -32766,     {  1,  1, -1, -1, -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1,  1, -3, -3, -3, -1, -1, -1, -1,  1, -1, -1 } },
    { -257,       {  1,  1,  0, -1, -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1,  1, -3, -3, -3, -1, -1, -1, -1,  1, -1, -1 } },
    { -256,       {  1,  1,  1,  0, -1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1,  1, -3, -3, -3, -1, -1, -1, -1,  1, -1, -1 } },
    { -255,       {  1,  1,  1,  1,  0, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1,  1,  1, -3, -3, -1, -1, -1, -1,  1, -1, -1 } },
    { -129,       {  1,  1,  1,  1,  1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1,  1,  1, -3, -3, -1, -1, -1, -1,  1, -1, -1 } },
    { -128,       {  1,  1,  1,  1,  1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1,  1,  1, -3, -3, -1, -1, -1, -1,  1, -1, -1 } },
    { -127,       {  1,  1,  1,  1,  1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1,  1,  1, -3, -3, -1, -1, -1, -1,  1, -1, -1 } },
    { -2,         {  1,  1,  1,  1,  1, -1, -1, -1, -1, -1,  1, -1, -1, -1, -1,  1,  1, -3, -3, -1, -1, -1, -1,  1,  0, -1 } },
    { -1,         {  1,  1,  1,  1,  1,  0, -1, -1, -1, -1,  1, -1, -1, -1, -1,  1,  1,  1, -3, -1, -1, -1, -1,  1,  1,  0 } },
    {  0,         {  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  1,         {  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  2,         {  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  127,       {  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  128,       {  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  129,       {  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  255,       {  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  256,       {  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  257,       {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32511,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32512,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32513,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32766,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32767,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
};


/* Signed int to static arrays compares.
** General form: if (loc >= array[x_val])
** The compare driver is broken up into multiple functions to ease
** optimizations. Compilation of large functions takes a long time.
*/

void sint_loc_to_statarr_00(void)
{
#define EXP_CHUNK 0
    signed int v;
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

void sint_loc_to_statarr_20(void)
{
#define EXP_CHUNK 4
    signed int v;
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

void sint_loc_to_statarr_40(void)
{
#define EXP_CHUNK 8
    signed int v;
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
        MUST_COMPARE(v, *exp, U257);
        ++exp;
        MUST_COMPARE(v, *exp, P32511);
    }
#undef EXP_CHUNK
}

void sint_loc_to_statarr_60(void)
{
#define EXP_CHUNK 12
    signed int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, P32512);
        ++exp;
        MUST_COMPARE(v, *exp, P32766);
        ++exp;
        MUST_COMPARE(v, *exp, P32767);
        ++exp;
        MUST_COMPARE(v, *exp, U32768);
    }
#undef EXP_CHUNK
}

void sint_loc_to_statarr_80(void)
{
#define EXP_CHUNK 16
    signed int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, U65280);
        ++exp;
        MUST_COMPARE(v, *exp, U65534);
        ++exp;
        MUST_COMPARE(v, *exp, U65535);
        ++exp;
        MUST_COMPARE(v, *exp, P65536);
    }
#undef EXP_CHUNK
}

void sint_loc_to_statarr_A0(void)
{
#define EXP_CHUNK 20
    signed int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, PP24M1);
        ++exp;
        MUST_COMPARE(v, *exp, PP24);
        ++exp;
        MUST_COMPARE(v, *exp, PP31M1);
        ++exp;
        MUST_COMPARE(v, *exp, UP31);
    }
#undef EXP_CHUNK
}

void sint_loc_to_statarr_C0(void)
{
#define EXP_CHUNK 24
    signed int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, UP32M2);
        ++exp;
        MUST_COMPARE(v, *exp, UP32M1);
    }
#undef EXP_CHUNK
}

void sint_loc_to_statarr_E1(void)
{
    signed int v;

    /* Special signed to unsigned conversion cases */
    if (sizeof(v) == 2) {
        marker = 0xE100; /* +8 for each macro */
        v = -32767-1;
        MUST_BE_EQUAL(v, U32768);
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE200; /* +8 for each macro */
        v = -32767;
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE300; /* +8 for each macro */
        v = -257;
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE400; /* +8 for each macro */
        v = -2;
        MUST_BE_EQUAL(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE500; /* +8 for each macro */
        v = -1;
        MUST_BE_EQUAL(v, U65535);
    }
}

int main(void)
{
    marker = 0x01;

    sint_loc_to_statarr_00();
    sint_loc_to_statarr_20();
    sint_loc_to_statarr_40();
    sint_loc_to_statarr_60();
    sint_loc_to_statarr_80();
    sint_loc_to_statarr_A0();
    sint_loc_to_statarr_C0();

    sint_loc_to_statarr_E1();

    printf(TEST_NAME " failures: %d\n", failures);

    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
