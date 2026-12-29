/* bug #3084: Right-shifting an int-sized bit-field by 8 or more loaded the
** whole high byte of the storage unit instead of the bit-field's bits.
*/

#include <stdio.h>

static int failures = 0;

#define CHECK(expr, expect) \
    res = (expr); \
    if (res != (expect)) { \
        ++failures; \
        printf ("%s: got %d, expected %d\n", #expr, res, (expect)); \
    }

/* Field starting above bit 0 */
struct {
    unsigned a : 4;
    unsigned b : 12;
} s = { 0, 0x123 };

/* Field starting at bit 0 with another field above it */
struct {
    unsigned b : 12;
    unsigned c : 4;
} t = { 0x123, 0xF };

/* Signed field */
struct {
    unsigned a : 4;
    signed int b : 12;
} u = { 0xF, -0x123 };

/* Field filling the whole int */
struct {
    unsigned w : 16;
} v = { 0x1234 };

struct {
    signed int w : 16;
} w = { -0x1234 };

/* Both 15-bit fields promote to int. Bit 15 must not supply the sign. */
struct {
    unsigned b : 15;
    unsigned c : 1;
} x = { 0x5234, 1 };

struct {
    signed int b : 15;
    unsigned c : 1;
} y = { -0x1234, 0 };

int main (void)
{
    int res;

    /* Field in a local variable */
    struct {
        unsigned a : 4;
        unsigned b : 12;
    } l = { 0xF, 0x123 };

    CHECK (s.b >> 1, 0x91);
    CHECK (s.b >> 4, 0x12);
    CHECK (s.b >> 7, 2);
    CHECK (s.b >> 8, 1);
    CHECK (s.b >> 9, 0);

    CHECK (t.b >> 1, 0x91);
    CHECK (t.b >> 4, 0x12);
    CHECK (t.b >> 7, 2);
    CHECK (t.b >> 8, 1);
    CHECK (t.b >> 9, 0);

    CHECK (u.b >> 1, -0x92);
    CHECK (u.b >> 4, -0x13);
    CHECK (u.b >> 7, -3);
    CHECK (u.b >> 8, -2);
    CHECK (u.b >> 9, -1);

    CHECK (l.b >> 1, 0x91);
    CHECK (l.b >> 4, 0x12);
    CHECK (l.b >> 7, 2);
    CHECK (l.b >> 8, 1);
    CHECK (l.b >> 9, 0);

    CHECK (v.w >> 1, 0x91A);
    CHECK (v.w >> 4, 0x123);
    CHECK (v.w >> 7, 0x24);
    CHECK (v.w >> 8, 0x12);
    CHECK (v.w >> 12, 1);

    CHECK (w.w >> 1, -0x91A);
    CHECK (w.w >> 4, -0x124);
    CHECK (w.w >> 7, -0x25);
    CHECK (w.w >> 8, -0x13);
    CHECK (w.w >> 12, -2);

    CHECK (x.b >> 1, 0x291A);
    CHECK (x.b >> 4, 0x523);
    CHECK (x.b >> 7, 0xA4);
    CHECK (x.b >> 8, 0x52);
    CHECK (x.b >> 9, 0x29);

    CHECK (y.b >> 1, -0x91A);
    CHECK (y.b >> 4, -0x124);
    CHECK (y.b >> 7, -0x25);
    CHECK (y.b >> 8, -0x13);
    CHECK (y.b >> 9, -10);

    printf ("failures: %d\n", failures);
    return failures != 0;
}
