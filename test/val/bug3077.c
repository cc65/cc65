/* bug #3077: Compound shifts of char types by a constant of 8 or more.
**   The char operand is promoted to int, so the shift count must not be
**   wrapped modulo 8. The same shifts are used to multiply or divide a char
**   by a constant power of two.
*/

#include <stdio.h>
#include <stdlib.h>

static int failures = 0;

static unsigned char uc;
static signed char sc;

/* Check both the value of the expression and the value that was stored */
#define CHECK(var, value, op, expect) \
    var = (value); \
    res = (var op); \
    if (res != (expect) || var != (expect)) { \
        ++failures; \
        printf ("%d " #op ": Got %d (stored %d), expected %d\n", \
                (value), res, (int) var, (expect)); \
    }

void test_unsigned (void)
{
    int res;

    CHECK (uc, 0xFF, >>= 8, 0);
    CHECK (uc, 0x80, >>= 9, 0);
    CHECK (uc, 0xFF, >>= 10, 0);
    CHECK (uc, 0xFF, >>= 15, 0);

    CHECK (uc, 0x7F, <<= 8, 0);
    CHECK (uc, 0x01, <<= 9, 0);
    CHECK (uc, 0x1F, <<= 10, 0);
    CHECK (uc, 0x01, <<= 14, 0);

    CHECK (uc, 0xFF, /= 256, 0);
    CHECK (uc, 0xFF, /= 1024, 0);
    CHECK (uc, 0xFF, /= 16384, 0);

    CHECK (uc, 0x7F, *= 256, 0);
    CHECK (uc, 0x1F, *= 1024, 0);
}

void test_signed (void)
{
    int res;

    CHECK (sc, 127, >>= 8, 0);
    CHECK (sc, 127, >>= 10, 0);
    CHECK (sc, 127, >>= 15, 0);
    /* Right shifts of negative values are implementation-defined */
    CHECK (sc, -128, >>= 8, -1);
    CHECK (sc, -8, >>= 10, -1);
    CHECK (sc, -1, >>= 15, -1);

    CHECK (sc, 127, <<= 8, 0);
    CHECK (sc, 0x1F, <<= 10, 0);
    CHECK (sc, 1, <<= 14, 0);

    /* A division by 256 or more is done with a shift when using -Oi */
    CHECK (sc, 127, /= 256, 0);
    CHECK (sc, -128, /= 256, 0);
    CHECK (sc, 127, /= -256, 0);
    CHECK (sc, -128, /= -256, 0);
    CHECK (sc, 100, /= 16384, 0);

    CHECK (sc, 127, *= 256, 0);
    CHECK (sc, -8, *= 256, 0);
    CHECK (sc, 100, *= -256, 0);
    CHECK (sc, -100, *= -256, 0);
}

int main (void)
{
    test_unsigned ();
    test_signed ();

    printf ("failures: %d\n", failures);

    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
