/* bug #3088: Converting a bit-field to a type that isn't wider than the field
** used the low byte(s) of its storage unit instead of the bit-field's bits.
*/

#include <stdio.h>
#include <stdlib.h>

static int failures = 0;

#define CHECK(expr, expect) \
    res = (expr); \
    if (res != (expect)) { \
        ++failures; \
        printf ("%s: got %ld, expected %ld\n", #expr, res, (long) (expect)); \
    }

/* The fields around the tested ones are filled with ones */
struct S {
    unsigned a : 4;
    unsigned b : 8;
    unsigned c : 4;
} s, s2, sa[2];

struct {
    unsigned a : 4;
    signed int b : 8;
    unsigned c : 4;
} u;

struct {
    unsigned a : 2;
    unsigned b : 12;
    unsigned c : 2;
} t;

/* Bit-field starting at bit 0 */
struct {
    unsigned a : 12;
    unsigned b : 4;
} z;

/* Narrow fields */
struct N {
    signed int a : 4;
    unsigned b : 4;
} v;

struct X {
    unsigned long a : 4;
    unsigned long b : 16;
    unsigned long c : 12;
} x, x2;

struct {
    unsigned long a : 4;
    signed long b : 16;
    unsigned long c : 12;
} y;

struct {
    unsigned long a : 3;
    unsigned long b : 24;
    unsigned long c : 5;
} w;

struct S* p = &s;
unsigned char one = 1;
unsigned char uc;
signed char sc;
unsigned ui;
int i;

unsigned char ret_uc (void)
{
    return s.b;
}

signed char ret_sc (void)
{
    return u.b;
}

unsigned ret_ui (void)
{
    return x.b;
}

long arg_uc (unsigned char c)
{
    return c;
}

long arg_ui (unsigned c)
{
    return c;
}

struct S ret_s (void)
{
    return s;
}

struct N ret_n (void)
{
    return v;
}

struct X ret_x (void)
{
    return x;
}

unsigned char ret_s_b (void)
{
    return ret_s ().b;
}

int main (void)
{
    long res;
    struct S l;

    s.a = 0xF;
    s.b = 0xAB;
    s.c = 0xF;
    l = s;
    sa[1] = s;
    u.a = 0xF;
    u.b = -3;
    u.c = 0xF;
    t.a = 3;
    t.b = 0xABC;
    t.c = 3;
    z.a = 0xABC;
    z.b = 0xF;
    x.a = 0xF;
    x.b = 0xABCD;
    x.c = 0xFFF;
    y.a = 0xF;
    y.b = -12345;
    y.c = 0xFFF;
    w.a = 7;
    w.b = 0x89ABCD;
    w.c = 0x1F;

    /* Casts */
    CHECK ((unsigned char) s.b, 0xAB);
    CHECK ((signed char) s.b, -0x55);
    CHECK ((unsigned char) p->b, 0xAB);
    CHECK ((unsigned char) l.b, 0xAB);
    CHECK ((unsigned char) sa[one].b, 0xAB);
    CHECK ((signed char) u.b, -3);
    CHECK ((unsigned char) u.b, 0xFD);
    CHECK ((unsigned char) t.b, 0xBC);
    CHECK ((signed char) t.b, -0x44);
    CHECK ((unsigned char) z.a, 0xBC);
    CHECK ((unsigned) x.b, 0xABCD);
    CHECK ((unsigned char) x.b, 0xCD);
    CHECK ((int) y.b, -12345);
    CHECK ((signed char) y.b, -57);
    CHECK ((unsigned) w.b, 0xABCD);
    CHECK ((unsigned char) w.b, 0xCD);

    /* Conversions to a wider type */
    CHECK ((unsigned) s.b, 0xAB);
    CHECK ((int) u.b, -3);
    CHECK ((unsigned long) x.b, 0xABCD);
    CHECK ((long) y.b, -12345);

    /* Assignments, return values and arguments */
    CHECK (uc = s.b, 0xAB);
    CHECK (sc = u.b, -3);
    CHECK (ui = x.b, 0xABCD);
    CHECK (i = y.b, -12345);
    CHECK (ret_uc (), 0xAB);
    CHECK (ret_sc (), -3);
    CHECK (ret_ui (), 0xABCD);
    CHECK (arg_uc (s.b), 0xAB);
    CHECK (arg_ui (x.b), 0xABCD);
    s2.b = s.b;
    CHECK (s2.b, 0xAB);

    /* Tests */
    s.b = 0;
    CHECK ((unsigned char) s.b ? 1 : 2, 2);
    CHECK (!(unsigned char) s.b, 1);
    t.b = 0xA00;
    CHECK ((unsigned char) t.b ? 1 : 2, 2);
    CHECK (!(unsigned char) t.b, 1);

    /* The value of an assignment to a bit-field */
    CHECK ((unsigned char) (s.b = 0x12), 0x12);
    CHECK ((unsigned char) (s.b += 1), 0x13);
    CHECK (uc = ++s.b, 0x14);
    CHECK (uc = --p->b, 0x13);
    CHECK (uc = s.b++, 0x13);
    CHECK (uc = s.b--, 0x14);
    CHECK ((signed char) (u.b = -5), -5);
    CHECK ((signed char) (u.b -= 2), -7);
    CHECK ((unsigned char) (t.b = 0x345), 0x45);
    CHECK ((unsigned) (x.b = 0x1234), 0x1234);
    CHECK (arg_uc (s.b = 0x56), 0x56);
    s2.b = s.b = 0x78;
    CHECK (s2.b, 0x78);
    CHECK (s.b, 0x78);

    /* The bits must be extracted only once */
    CHECK (one ? s.b : 0, 0x78);
    CHECK (one ? x.b : 0, 0x1234);
    CHECK (one ? (s.b = 0x9A) : 0, 0x9A);
    CHECK (one ? (x.b = 0x5678) : 0, 0x5678);
    CHECK (!one ? 0 : x.b, 0x5678);
    CHECK (1 ? x.b : 0, 0x5678);
    CHECK ((unsigned char) (unsigned char) s.b, 0x9A);

    /* Operands with a side effect, and narrow and signed fields */
    v.a = -3;
    v.b = 0xC;
    CHECK (one ? v.a : 0, -3);
    CHECK (one ? v.b : 0, 0xC);
    CHECK (one ? v.a++ : 0, -3);
    CHECK (!one ? 0 : v.a--, -2);
    CHECK (1 ? v.a++ : 0, -3);
    CHECK (0 ? 0 : v.a--, -2);
    CHECK (one ? ++v.a : 0, -2);
    CHECK (one ? --v.a : 0, -3);
    CHECK (one ? v.b++ : 0, 0xC);
    CHECK (one ? --v.b : 0, 0xC);
    CHECK (one ? s.b++ : 0, 0x9A);
    CHECK (!one ? 0 : s.b--, 0x9B);
    CHECK (one ? u.b-- : 0, -7);
    CHECK (one ? ++u.b : 0, -7);
    CHECK (one ? x.b++ : 0, 0x5678);
    CHECK (one ? x.b-- : 0L, 0x5679);
    CHECK (v.a, -3);
    CHECK (v.b, 0xC);
    CHECK (s.b, 0x9A);
    CHECK (u.b, -7);
    CHECK (x.b, 0x5678);

    /* Fields of struct rvalues */
    s2 = s;
    x2 = x;
    CHECK (ret_s ().b, 0x9A);
    CHECK (ret_s ().c, 0xF);
    CHECK (ret_n ().a, -3);
    CHECK (ret_n ().b, 0xC);
    CHECK (ret_x ().a, 0xF);
    CHECK (ret_x ().b, 0x5678);
    CHECK (ret_x ().c, 0xFFF);
    CHECK ((unsigned char) ret_s ().b, 0x9A);
    CHECK ((unsigned) ret_x ().b, 0x5678);
    CHECK (uc = ret_s ().b, 0x9A);
    CHECK (sc = ret_n ().a, -3);
    CHECK (ui = ret_x ().b, 0x5678);
    CHECK (ret_s_b (), 0x9A);
    CHECK (arg_uc (ret_s ().b), 0x9A);
    CHECK ((unsigned char) (one ? s : s2).b, 0x9A);
    CHECK ((unsigned) (x = x2).b, 0x5678);
    CHECK (one ? ret_s ().b : 0, 0x9A);
    CHECK (ret_s ().b == 0x9A, 1);
    CHECK (ret_s ().b ? 1 : 2, 1);

    /* The other fields must not change */
    CHECK (s.a, 0xF);
    CHECK (s.c, 0xF);
    CHECK (u.a, 0xF);
    CHECK (u.c, 0xF);
    CHECK (t.a, 3);
    CHECK (t.c, 3);
    CHECK (x.a, 0xF);
    CHECK (x.c, 0xFFF);

    printf ("failures: %d\n", failures);
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
