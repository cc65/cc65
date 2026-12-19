/* Exercise compare operator edge cases in forward and reverse forms;
**   unsigned int: autos, unsigned statics.
**
** License: Public Domain
**
** This software is provided 'as-is', without any express or implied warranty.
** In no event will the authors be held liable for any damages arising from
** the use of this software.
*/

#include <stdio.h>
#include <stdlib.h>

static unsigned stat_u_0 = 0U;
static unsigned stat_u_1 = 1U;
static unsigned stat_u_255 = 255U;
static unsigned stat_u_256 = 256U;
static unsigned stat_u_257 = 257U;
static unsigned stat_u_32511 = 32511U;
static unsigned stat_u_32512 = 32512U;
static unsigned stat_u_32767 = 32767U;
static unsigned stat_u_32768 = 32768U;
static unsigned stat_u_65280 = 65280U;
static unsigned stat_u_65534 = 65534U;
static unsigned stat_u_65535 = 65535U;
static unsigned long stat_ul_65536 = 65536UL;
static unsigned long stat_ul_m16 = 16776960UL;
static unsigned long stat_ul_p24m1 = 16777215UL;
static unsigned long stat_ul_p24 = 16777216UL;
static unsigned long stat_ul_p31m1 = 2147483647UL;
static unsigned long stat_ul_p31 = 2147483648UL;
static unsigned long stat_ul_h16m1 = 4294901759UL;
static unsigned long stat_ul_h16 = 4294901760UL;
static unsigned long stat_ul_h24m1 = 4294967039UL;
static unsigned long stat_ul_h24 = 4294967040UL;
static unsigned long stat_ul_p32m2 = 4294967294UL;
static unsigned long stat_ul_p32m1 = 4294967295UL;

/* Compared values are unsigned int and long statics */
#define UZERO   stat_u_0
#define U1      stat_u_1
#define U255    stat_u_255
#define U256    stat_u_256
#define U257    stat_u_257
#define U32511  stat_u_32511
#define U32512  stat_u_32512
#define U32767  stat_u_32767
#define U32768  stat_u_32768
#define U65280  stat_u_65280
#define U65534  stat_u_65534
#define U65535  stat_u_65535
#define U65536  stat_ul_65536
#define UM16    stat_ul_m16
#define UP24M1  stat_ul_p24m1
#define UP24    stat_ul_p24
#define UP31M1  stat_ul_p31m1
#define UP31    stat_ul_p31
#define UH16M1  stat_ul_h16m1
#define UH16    stat_ul_h16
#define UH24M1  stat_ul_h24m1
#define UH24    stat_ul_h24
#define UP32M2  stat_ul_p32m2
#define UP32M1  stat_ul_p32m1

/* Values to be tested by the driver */
typedef struct cmpop {
    unsigned int testval;   /* Value under test */
    signed char expect[24]; /* Expected: -1 = less; 0 = equal; 1 = greater */
} cmpop;

#define NUM_VALUES 22

static const cmpop cmpops[NUM_VALUES] = {
    /* Value         0U  1      2^8                 2^15           2^16         2^24    2^31    H16     H24     2^31-1 */
    {  0U,        {  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  1U,        {  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  2U,        {  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  127U,      {  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  128U,      {  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  129U,      {  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  254U,      {  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  255U,      {  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  256U,      {  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  257U,      {  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32511U,    {  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32512U,    {  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32513U,    {  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32766U,    {  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32767U,    {  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32768U,    {  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32769U,    {  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65279U,    {  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65280U,    {  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65281U,    {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65534U,    {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65535U,    {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
};


/* Unsigned int to unsigned statics compares.
** The compare driver is broken up into multiple functions to ease
** optimizations. Compilation of large functions takes a long time.
*/

void uint_loc_to_ustat_00(void)
{
#define EXP_CHUNK 0
    unsigned int v;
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

void uint_loc_to_ustat_20(void)
{
#define EXP_CHUNK 4
    unsigned int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, U257);
        ++exp;
        MUST_COMPARE(v, *exp, U32511);
        ++exp;
        MUST_COMPARE(v, *exp, U32512);
        ++exp;
        MUST_COMPARE(v, *exp, U32767);
    }
#undef EXP_CHUNK
}

void uint_loc_to_ustat_40(void)
{
#define EXP_CHUNK 8
    unsigned int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, U32768);
        ++exp;
        MUST_COMPARE(v, *exp, U65280);
        ++exp;
        MUST_COMPARE(v, *exp, U65534);
        ++exp;
        MUST_COMPARE(v, *exp, U65535);
    }
#undef EXP_CHUNK
}

void uint_loc_to_ustat_60(void)
{
#define EXP_CHUNK 12
    unsigned int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, U65536);
        ++exp;
        MUST_COMPARE(v, *exp, UM16);
        ++exp;
        MUST_COMPARE(v, *exp, UP24M1);
        ++exp;
        MUST_COMPARE(v, *exp, UP24);
    }
#undef EXP_CHUNK
}

void uint_loc_to_ustat_80(void)
{
#define EXP_CHUNK 16
    unsigned int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, UP31M1);
        ++exp;
        MUST_COMPARE(v, *exp, UP31);
        ++exp;
        MUST_COMPARE(v, *exp, UH16M1);
        ++exp;
        MUST_COMPARE(v, *exp, UH16);
    }
#undef EXP_CHUNK
}

void uint_loc_to_ustat_A0(void)
{
#define EXP_CHUNK 20
    unsigned int v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, UH24M1);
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

    uint_loc_to_ustat_00();
    uint_loc_to_ustat_20();
    uint_loc_to_ustat_40();
    uint_loc_to_ustat_60();
    uint_loc_to_ustat_80();
    uint_loc_to_ustat_A0();

    printf(TEST_NAME " failures: %d\n", failures);

    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
