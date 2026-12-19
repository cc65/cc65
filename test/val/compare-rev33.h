/* Exercise compare operator edge cases in forward and reverse forms;
**   signed int: autos, unsigned statics.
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
    signed int testval;     /* Value under test */
    signed char expect[24]; /* Expected: -1 = less; 0 = equal; 1 = greater */
} cmpop;

#define NUM_VALUES 25

static const cmpop cmpops[NUM_VALUES] = {
    /* Value         0U  1      2^8                 2^15           2^16         2^24    2^31    H16     H24     2^31-1 */
    { -32767-1,   {  1,  1,  1,  1,  1,  1,  1,  1, -3, -3, -3, -3,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1 } },
    { -32767,     {  1,  1,  1,  1,  1,  1,  1,  1,  1, -3, -3, -3,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1 } },
    { -32766,     {  1,  1,  1,  1,  1,  1,  1,  1,  1, -3, -3, -3,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1 } },
    { -257,       {  1,  1,  1,  1,  1,  1,  1,  1,  1, -3, -3, -3,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1 } },
    { -256,       {  1,  1,  1,  1,  1,  1,  1,  1,  1, -3, -3, -3,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1 } },
    { -255,       {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -3, -3,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1 } },
    { -129,       {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -3, -3,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1 } },
    { -128,       {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -3, -3,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1 } },
    { -127,       {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -3, -3,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1 } },
    { -2,         {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -3, -3,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1 } },
    { -1,         {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -3,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0 } },
    {  0,         {  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  1,         {  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  2,         {  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  127,       {  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  128,       {  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  129,       {  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  255,       {  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  256,       {  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  257,       {  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32511,     {  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32512,     {  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32513,     {  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32766,     {  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32767,     {  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
};


/* Signed int to unsigned int and long statics compares.
** The compare driver is broken up into multiple functions to ease
** optimizations. Compilation of large functions takes a long time.
*/

/* signed int to unsigned statics compares */
void sint_loc_to_ustat_00(void)
{
#define EXP_CHUNK 0
    signed int v;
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

void sint_loc_to_ustat_20(void)
{
#define EXP_CHUNK 4
    signed int v;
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

void sint_loc_to_ustat_40(void)
{
#define EXP_CHUNK 8
    signed int v;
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

void sint_loc_to_ustat_60(void)
{
#define EXP_CHUNK 12
    signed int v;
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

void sint_loc_to_ustat_80(void)
{
#define EXP_CHUNK 16
    signed int v;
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

void sint_loc_to_ustat_A0(void)
{
#define EXP_CHUNK 20
    signed int v;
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

void sint_loc_to_ustat_E1(void)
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

        marker = 0xE200; /* +8 for each macro */
        v = -32767;
        MUST_BE_LESS_THAN(v, U65280);
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);
    }
}

void sint_loc_to_ustat_E3(void)
{
    signed int v;

    /* Special signed int to unsigned conversion cases */
    if (sizeof(v) == 2) {
        marker = 0xE300; /* +8 for each macro */
        v = -256;
        MUST_BE_EQUAL(v, U65280);
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE400; /* +8 for each macro */
        v = -255;
        MUST_BE_LESS_THAN(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE500; /* +8 for each macro */
        v = -2;
        MUST_BE_EQUAL(v, U65534);
        MUST_BE_LESS_THAN(v, U65535);

        marker = 0xE600; /* +8 for each macro */
        v = -1;
        MUST_BE_EQUAL(v, U65535);
    }
}

int main(void)
{
    marker = 0x01;

    sint_loc_to_ustat_00();
    sint_loc_to_ustat_20();
    sint_loc_to_ustat_40();
    sint_loc_to_ustat_60();
    sint_loc_to_ustat_80();
    sint_loc_to_ustat_A0();

    sint_loc_to_ustat_E1();
    sint_loc_to_ustat_E3();

    printf(TEST_NAME " failures: %d\n", failures);

    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
