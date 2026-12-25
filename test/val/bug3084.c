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

int main (void)
{
    int res;

    /* Field in a local variable */
    struct {
        unsigned a : 4;
        unsigned b : 12;
    } l = { 0xF, 0x123 };

    CHECK (s.b >> 8, 1);
    CHECK (s.b >> 9, 0);
    CHECK (s.b >> 7, 2);

    CHECK (t.b >> 8, 1);
    CHECK (t.b >> 9, 0);

    CHECK (u.b >> 8, -2);
    CHECK (u.b >> 9, -1);

    CHECK (l.b >> 8, 1);
    CHECK (l.b >> 9, 0);

    CHECK (v.w >> 8, 0x12);
    CHECK (v.w >> 12, 1);

    printf ("failures: %d\n", failures);
    return failures != 0;
}
