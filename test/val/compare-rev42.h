/* Exercise compare operator edge cases in forward and reverse forms;
**   unsigned int: autos, signed statics.
** Note: will cause some compiler warnings:
** -- Result of comparison is always (true|false)
**
** License: Public Domain
**
** This software is provided 'as-is', without any express or implied warranty.
** In no event will the authors be held liable for any damages arising from
** the use of this software.
*/

#include <stdio.h>
#include <stdlib.h>

static long stat_l_mp31 = -2147483647L-1;
static long stat_l_mp24 = -16777216L;
static long stat_l_m65536 = -65536L;

static int stat_i_m32768 = -32767-1;
static int stat_i_m32767 = -32767;
static int stat_i_m257 = -257;
static int stat_i_m256 = -256;
static int stat_i_m255 = -255;
static int stat_i_m1 = -1;
static int stat_i_0 = 0;
static int stat_i_1 = 1;
static int stat_i_255 = 255;
static int stat_i_256 = 256;
static int stat_i_257 = 257;
static int stat_i_32511 = 32511;
static int stat_i_32512 = 32512;
static int stat_i_32767 = 32767;

static long stat_l_32768 = 32768L;
static long stat_l_65279 = 65279L;
static long stat_l_65280 = 65280L;
static long stat_l_65535 = 65535L;
static long stat_l_65536 = 65536L;
static long stat_l_p24m1 = 16777215L;
static long stat_l_p24 = 16777216L;
static long stat_l_h15 = 2147418112L;
static long stat_l_h23 = 2147483392L;
static long stat_l_p31m1 = 2147483647L;

/* Compared values are signed int and long statics */
#define N32768  stat_i_m32768
#define N32767  stat_i_m32767
#define N257    stat_i_m257
#define N256    stat_i_m256
#define N255    stat_i_m255
#define N1      stat_i_m1
#define ZERO    stat_i_0
#define P1      stat_i_1
#define P255    stat_i_255
#define P256    stat_i_256
#define P257    stat_i_257
#define P32511  stat_i_32511
#define P32512  stat_i_32512
#define P32767  stat_i_32767
#define P32768  stat_l_32768
#define P65279  stat_l_65279
#define P65280  stat_l_65280
#define P65535  stat_l_65535
#define P65536  stat_l_65536
#define PP24M1  stat_l_p24m1
#define PP24    stat_l_p24
#define PH15    stat_l_h15
#define PH23    stat_l_h23
#define PP31M1  stat_l_p31m1

/* Not tested by the table driver */
#define NP31    stat_l_mp31
#define NP24    stat_l_mp24
#define N65536  stat_l_m65536

/* Values to be tested by the driver */
typedef struct cmpop {
    unsigned int testval;   /* Value under test */
    signed char expect[24]; /* Expected: -1 = less; 0 = equal; 1 = greater */
} cmpop;

#define NUM_VALUES 22

static const cmpop cmpops[NUM_VALUES] = {
    /* Value      -2^15        -2^8     -1   0   1      2^8                 2^15            2^16    2^24       2^31-1 */
    {  0U,        { -1, -1, -1, -1, -1, -1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  1U,        { -1, -1, -1, -1, -1, -1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  2U,        { -1, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  127U,      { -1, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  128U,      { -1, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  129U,      { -1, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  254U,      { -1, -1, -1, -1, -1, -1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  255U,      { -1, -1, -1, -1, -1, -1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  256U,      { -1, -1, -1, -1, -1, -1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  257U,      { -1, -1, -1, -1, -1, -1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32511U,    { -1, -1, -1, -1, -1, -1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32512U,    { -1, -1, -1, -1, -1, -1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32513U,    { -1, -1, -1, -1, -1, -1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32766U,    { -1, -1, -1, -1, -1, -1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32767U,    { -1, -1, -1, -1, -1, -1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32768U,    { -3, -1, -1, -1, -1, -1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32769U,    { -3, -3, -1, -1, -1, -1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65279U,    { -3, -3, -3, -1, -1, -1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65280U,    { -3, -3, -3, -3, -1, -1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1 } },
    {  65281U,    { -3, -3, -3, -3, -3, -1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65534U,    { -3, -3, -3, -3, -3, -1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65535U,    { -3, -3, -3, -3, -3, -3,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1 } },
};


/* Unsigned int to signed statics compares.
** The compare driver is broken up into multiple functions to ease
** optimizations. Compilation of large functions takes a long time.
*/

void uint_loc_to_sstat_00(void)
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

void uint_loc_to_sstat_20(void)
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

void uint_loc_to_sstat_40(void)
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

void uint_loc_to_sstat_60(void)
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
        MUST_COMPARE(v, *exp, P32768);
        ++exp;
        MUST_COMPARE(v, *exp, P65279);
    }
#undef EXP_CHUNK
}

void uint_loc_to_sstat_80(void)
{
#define EXP_CHUNK 16
    unsigned int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, P65280);
        ++exp;
        MUST_COMPARE(v, *exp, P65535);
        ++exp;
        MUST_COMPARE(v, *exp, P65536);
        ++exp;
        MUST_COMPARE(v, *exp, PP24M1);
    }
#undef EXP_CHUNK
}

void uint_loc_to_sstat_A0(void)
{
#define EXP_CHUNK 20
    unsigned int v;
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

void uint_loc_to_sstat_E1(void)
{
    unsigned int v;

    /* Special signed to unsigned conversion cases */
    if (sizeof(v) == 2) {
        marker = 0xE100; /* +8 for each macro */
        v = 0U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, N65536);

        marker = 0xE200; /* +8 for each macro */
        v = 1U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, N65536);

        marker = 0xE300; /* +8 for each macro */
        v = 256U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, N65536);

        marker = 0xE400; /* +8 for each macro */
        v = 32768U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, NP24);
        MUST_BE_GREATER_THAN(v, N65536);
        MUST_BE_EQUAL(v, N32768);
    }
}

void uint_loc_to_sstat_E5(void)
{
    unsigned int v;

    /* Special signed to unsigned conversion cases */
    if (sizeof(v) == 2) {
        marker = 0xE500; /* +8 for each macro */
        v = 32769U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, NP24);
        MUST_BE_GREATER_THAN(v, N65536);
        MUST_BE_GREATER_THAN(v, N32768);
        MUST_BE_EQUAL(v, N32767);

        marker = 0xE600; /* +8 for each macro */
        v = 65280U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, N65536);
        MUST_BE_GREATER_THAN(v, N257);
        MUST_BE_EQUAL(v, N256);

        marker = 0xE700; /* +8 for each macro */
        v = 65281U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, N65536);
        MUST_BE_GREATER_THAN(v, N256);
        MUST_BE_EQUAL(v, N255);
    }
}

void uint_loc_to_sstat_E8(void)
{
    unsigned int v;

    /* Special signed to unsigned conversion cases */
    if (sizeof(v) == 2) {
        marker = 0xE800; /* +8 for each macro */
        v = 65534U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, NP24);
        MUST_BE_GREATER_THAN(v, N65536);
        MUST_BE_GREATER_THAN(v, N32768);
        MUST_BE_GREATER_THAN(v, N32767);
        MUST_BE_GREATER_THAN(v, N256);
        MUST_BE_GREATER_THAN(v, N255);

        marker = 0xE900; /* +8 for each macro */
        v = 65535U;
        MUST_BE_GREATER_THAN(v, NP31);
        MUST_BE_GREATER_THAN(v, NP24);
        MUST_BE_GREATER_THAN(v, N65536);
        MUST_BE_GREATER_THAN(v, N32768);
        MUST_BE_GREATER_THAN(v, N32767);
        MUST_BE_GREATER_THAN(v, N257);
        MUST_BE_GREATER_THAN(v, N256);
        MUST_BE_GREATER_THAN(v, N255);
        MUST_BE_EQUAL(v, N1);
    }
}

int main(void)
{
    marker = 0x01;

    uint_loc_to_sstat_00();
    uint_loc_to_sstat_20();
    uint_loc_to_sstat_40();
    uint_loc_to_sstat_60();
    uint_loc_to_sstat_80();
    uint_loc_to_sstat_A0();

    uint_loc_to_sstat_E1();
    uint_loc_to_sstat_E5();
    uint_loc_to_sstat_E8();

    printf(TEST_NAME " failures: %d\n", failures);

    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
