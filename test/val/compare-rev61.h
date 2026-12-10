/* Exercise compare operator edge cases in forward and reverse forms;
**   signed long: literals, autos.
** Note: will cause some compiler warnings:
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

/* Compared values are signed int/long and unsigned long literals */
#define NP31    -2147483647L-1
#define NP31P1  -2147483647L
#define NP24    -16777216L
#define NP24P1  -16777215L
#define N65536  -65536L
#define N65535  -65535L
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
#define P32767  32767
#define P32768  32768L
#define P65535  65535L
#define P65536  65536L
#define PP24M1  16777215L
#define PP24    16777216L
#define PH15M1  2147418111L
#define PH15    2147418112L
#define PH23M1  2147483391L
#define PH23    2147483392L
#define PP31M1  2147483647L
#define UP31    2147483648UL
#define UH16    4294901760UL
#define UH24    4294967040UL
#define UP32M1  4294967295UL

/* Values to be tested by the driver */
typedef struct cmpop {
    signed long testval;    /* Value under test */
    signed char expect[32]; /* Expected: -1 = less; 0 = equal; 1 = greater */
} cmpop;

#define NUM_VALUES 52

static const cmpop cmpops[NUM_VALUES] = {
    /* Value          -2^31   -2^24   -2^16   -2^15        -2^8     -1   0   1      2^8        2^15    2^16    2^24     H15     H23    2U^31       2U^32-1 */
    { -2147483647L-1, {  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  0, -1, -1, -1 } },
    { -2147483647L,   {  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1, -1, -1, -1 } },
    { -2147483646L,   {  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1, -1, -1, -1 } },
    { -16777217L,     {  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1, -1, -1, -1 } },
    { -16777216L,     {  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1, -1, -1, -1 } },
    { -16777215L,     {  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1, -1, -1, -1 } },
    { -65537L,        {  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1, -1, -1, -1 } },
    { -65536L,        {  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1,  0, -1, -1 } },
    { -65535L,        {  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1,  1, -1, -1 } },
    { -32769L,        {  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1,  1, -1, -1 } },
    { -32768L,        {  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1,  1, -1, -1 } },
    { -32767L,        {  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1,  1, -1, -1 } },
    { -257L,          {  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1,  1, -1, -1 } },
    { -256L,          {  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1,  1,  0, -1 } },
    { -255L,          {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1,  1,  1, -1 } },
    { -2L,            {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1,  1,  1, -1 } },
    { -1L,            {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  1,  1,  1,  0 } },
    {  0L,            {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  1L,            {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  2L,            {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  255L,          {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  256L,          {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  257L,          {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32511L,        {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32512L,        {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32513L,        {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    /* Value          -2^31   -2^24   -2^16   -2^15        -2^8     -1   0   1      2^8        2^15    2^16    2^24     H16     H24    2U^31       2U^32-1 */
    {  32767L,        {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32768L,        {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  32769L,        {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65279L,        {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65280L,        {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65281L,        {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65535L,        {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65536L,        {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  65537L,        {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  16711679L,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  16711680L,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  16711681L,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  16776959L,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  16776960L,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  16776961L,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  16777215L,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  16777216L,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  16777217L,     {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  2147418111L,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1, -1 } },
    {  2147418112L,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1, -1 } },
    {  2147418113L,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1, -1, -1 } },
    {  2147483391L,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1, -1 } },
    {  2147483392L,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1, -1 } },
    {  2147483393L,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1 } },
    {  2147483646L,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1, -1, -1, -1, -1 } },
    {  2147483647L,   {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0, -1, -1, -1, -1 } },
};


/* Signed long to literal compares.
** The compare driver is broken up into multiple functions to ease
** optimizations. Compilation of large functions takes a long time.
*/

void slong_loc_to_slit_00(void)
{
#define EXP_CHUNK 0
    signed long v;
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
        MUST_COMPARE(v, *exp, NP24P1);
    }
#undef EXP_CHUNK
}

void slong_loc_to_slit_20(void)
{
#define EXP_CHUNK 4
    signed long v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, N65536);
        ++exp;
        MUST_COMPARE(v, *exp, N65535);
        ++exp;
        MUST_COMPARE(v, *exp, N32768);
        ++exp;
        MUST_COMPARE(v, *exp, N32767);
    }
#undef EXP_CHUNK
}

void slong_loc_to_slit_40(void)
{
#define EXP_CHUNK 8
    signed long v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, N257);
        ++exp;
        MUST_COMPARE(v, *exp, N256);
        ++exp;
        MUST_COMPARE(v, *exp, N255);
        ++exp;
        MUST_COMPARE(v, *exp, N1);
    }
#undef EXP_CHUNK
}

void slong_loc_to_slit_60(void)
{
#define EXP_CHUNK 12
    signed long v;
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
        MUST_COMPARE(v, *exp, P255);
        ++exp;
        MUST_COMPARE(v, *exp, P256);
    }
#undef EXP_CHUNK
}

void slong_loc_to_slit_80(void)
{
#define EXP_CHUNK 16
    signed long v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, P257);
        ++exp;
        MUST_COMPARE(v, *exp, P32767);
        ++exp;
        MUST_COMPARE(v, *exp, P32768);
        ++exp;
        MUST_COMPARE(v, *exp, P65535);
    }
#undef EXP_CHUNK
}

void slong_loc_to_slit_A0(void)
{
#define EXP_CHUNK 20
    signed long v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, P65536);
        ++exp;
        MUST_COMPARE(v, *exp, PP24M1);
        ++exp;
        MUST_COMPARE(v, *exp, PP24);
        ++exp;
        MUST_COMPARE(v, *exp, PH15M1);
    }
#undef EXP_CHUNK
}

void slong_loc_to_slit_C0(void)
{
#define EXP_CHUNK 24
    signed long v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, PH15);
        ++exp;
        MUST_COMPARE(v, *exp, PH23M1);
        ++exp;
        MUST_COMPARE(v, *exp, PH23);
        ++exp;
        MUST_COMPARE(v, *exp, PP31M1);
    }
#undef EXP_CHUNK
}

void slong_loc_to_slit_E0(void)
{
#define EXP_CHUNK 28
    signed long v;
    int i;

    for (i = 0; i < NUM_VALUES; ++i) {
        const cmpop* op = &cmpops[i];
        const signed char* exp = op->expect + EXP_CHUNK;

        marker = 0x1000 + (i << 8) + (EXP_CHUNK << 3); /* +8 for each macro */
        v = op->testval;    /* value under test */

        MUST_COMPARE(v, *exp, UP31);
        ++exp;
        MUST_COMPARE(v, *exp, UH16);
        ++exp;
        MUST_COMPARE(v, *exp, UH24);
        ++exp;
        MUST_COMPARE(v, *exp, UP32M1);
    }
#undef EXP_CHUNK
}

int main(void)
{
    marker = 0x01;

    slong_loc_to_slit_00();
    slong_loc_to_slit_20();
    slong_loc_to_slit_40();
    slong_loc_to_slit_60();
    slong_loc_to_slit_80();
    slong_loc_to_slit_A0();
    slong_loc_to_slit_C0();
    slong_loc_to_slit_E0();

    printf(TEST_NAME " failures: %d\n", failures);

    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
