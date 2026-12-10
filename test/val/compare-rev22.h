/* Exercise compare operator edge cases in forward and reverse forms;
**   unsigned char: autos, signed statics.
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
static long stat_l_m65535 = -65535L;

static int stat_i_m32768 = -32767-1;
static int stat_i_m32767 = -32767;
static int stat_i_m257 = -257;
static int stat_i_m256 = -256;
static int stat_i_m255 = -255;
static signed char stat_sc_m128 = -128;
static signed char stat_sc_m127 = -127;
static int stat_i_m1 = -1;
static int stat_i_0 = 0;
static int stat_i_1 = 1;
static signed char stat_sc_127 = 127;
static int stat_i_128 = 128;
static int stat_i_255 = 255;
static int stat_i_256 = 256;
static int stat_i_257 = 257;
static int stat_i_32511 = 32511;
static int stat_i_32512 = 32512;
static int stat_i_32767 = 32767;

static long stat_l_32768 = 32768L;
static long stat_l_65280 = 65280L;
static long stat_l_65536 = 65536L;
static long stat_l_m16 = 16776960L;
static long stat_l_p24 = 16777216L;
static long stat_l_h15 = 2147418112L;
static long stat_l_h23 = 2147483392L;
static long stat_l_p31m1 = 2147483647L;

/* Compared values are signed int and long statics, with some exceptions */
#define NP31    stat_l_mp31
#define NP24    stat_l_mp24
#define N65536  stat_l_m65536
#define N65535  stat_l_m65535
#define N32768  stat_i_m32768
#define N32767  stat_i_m32767
#define N257    stat_i_m257
#define N256    stat_i_m256
#define N255    stat_i_m255
#define N128    stat_sc_m128
#define N127    stat_sc_m127
#define N1      stat_i_m1
#define ZERO    stat_i_0
#define P1      stat_i_1
#define P127    stat_sc_127
#define P128    stat_i_128
#define P255    stat_i_255
#define P256    stat_i_256
#define P257    stat_i_257
#define P32511  stat_i_32511
#define P32512  stat_i_32512
#define P32767  stat_i_32767
#define P32768  stat_l_32768
#define P65280  stat_l_65280
#define P65536  stat_l_65536
#define PM16    stat_l_m16
#define PP24    stat_l_p24
#define PH15    stat_l_h15
#define PH23    stat_l_h23
#define PP31M1  stat_l_p31m1

/* Values to be tested by the driver */
typedef struct cmpop {
    unsigned char testval;  /* Value under test */
    signed char expect[30]; /* Expected: -1 = less; 0 = equal; 1 = greater */
} cmpop;

#define NUM_VALUES 9

static const cmpop cmpops[NUM_VALUES] = {
    /* Value   -2^31   -2^16   -2^15       -2^8    -2^7     -1   0   1      2^7     2^8                 2^15    2^16    2^24       2^31-1 */
    {  0,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  1,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  2,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  126,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  127,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  128,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  129,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  254,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  255,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
};


/* Unsigned char to signed int and long statics compares.
** The compare driver is broken up into multiple functions to ease
** optimizations. Compilation of large functions takes a long time.
*/

void uchar_loc_to_sstat_00(void)
{
#define EXP_CHUNK 0
    unsigned char v;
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
        MUST_COMPARE(v, *exp, N65535);
    }
#undef EXP_CHUNK
}

void uchar_loc_to_sstat_20(void)
{
#define EXP_CHUNK 4
    unsigned char v;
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

void uchar_loc_to_sstat_40(void)
{
#define EXP_CHUNK 8
    unsigned char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, N255);
        ++exp;
        MUST_COMPARE(v, *exp, N128);
        ++exp;
        MUST_COMPARE(v, *exp, N127);
        ++exp;
        MUST_COMPARE(v, *exp, N1);
    }
#undef EXP_CHUNK
}

void uchar_loc_to_sstat_60(void)
{
#define EXP_CHUNK 12
    unsigned char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, ZERO);
        ++exp;
        MUST_COMPARE(v, *exp, P1);
        ++exp;
        MUST_COMPARE(v, *exp, P127);
        ++exp;
        MUST_COMPARE(v, *exp, P128);
    }
#undef EXP_CHUNK
}

void uchar_loc_to_sstat_80(void)
{
#define EXP_CHUNK 16
    unsigned char v;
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

void uchar_loc_to_sstat_A0(void)
{
#define EXP_CHUNK 20
    unsigned char v;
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
        MUST_COMPARE(v, *exp, P65280);
    }
#undef EXP_CHUNK
}

void uchar_loc_to_sstat_C0(void)
{
#define EXP_CHUNK 24
    unsigned char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, P65536);
        ++exp;
        MUST_COMPARE(v, *exp, PM16);
        ++exp;
        MUST_COMPARE(v, *exp, PP24);
        ++exp;
        MUST_COMPARE(v, *exp, PH15);
    }
#undef EXP_CHUNK
}

void uchar_loc_to_sstat_E0(void)
{
#define EXP_CHUNK 28
    unsigned char v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, PH23);
        ++exp;
        MUST_COMPARE(v, *exp, PP31M1);
    }
#undef EXP_CHUNK
}

int main(void)
{
    marker = 0x01;

    uchar_loc_to_sstat_00();
    uchar_loc_to_sstat_20();
    uchar_loc_to_sstat_40();
    uchar_loc_to_sstat_60();
    uchar_loc_to_sstat_80();
    uchar_loc_to_sstat_A0();
    uchar_loc_to_sstat_C0();
    uchar_loc_to_sstat_E0();

    printf(TEST_NAME " failures: %d\n", failures);

    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
