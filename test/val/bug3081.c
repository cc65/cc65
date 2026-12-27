/* Bug #3081 - op= with a constant rhs ignored the type of the constant */

#include <stdio.h>

static int failures = 0;

#define CHECK(var, init, op, expect) \
    var = init; \
    var op; \
    if (var != (expect)) { \
        ++failures; \
        printf ("%s = %s, %s %s: got %ld, expected %ld\n", \
                #var, #init, #var, #op, (long) var, (long) (expect)); \
    }

signed char sc;
unsigned char uc;
int i;
unsigned u;
long l;

int main (void)
{
    /* The constant cannot be represented by the type of the lhs */
    CHECK (uc, 2, /= -2, 255);
    CHECK (uc, 2, %= -2, 0);
    CHECK (uc, 200, /= 300, 0);
    CHECK (uc, 200, %= 300, 200);
    CHECK (uc, 200, /= 100000L, 0);
    CHECK (sc, -128, /= 200, 0);
    CHECK (sc, -128, %= 200, -128);
    CHECK (i, 1000, /= 65537L, 0);
    CHECK (i, -1000, %= 65537L, -1000);
    CHECK (u, 1000, /= -2L, -500);

    /* The lhs is converted to an unsigned type */
    CHECK (sc, -128, /= 3u, 42);
    CHECK (sc, -128, %= 3u, 2);
    CHECK (i, -32767 - 1, /= 3u, 10922);
    CHECK (i, -1, %= 10u, 5);
    CHECK (i, -1, /= 0x10000UL, -1);
    CHECK (l, -1, /= 0x10000UL, 65535L);

    /* Only the low bits of the constant matter */
    CHECK (i, 1, *= 65536L, 0);
    CHECK (i, 3, *= 65538L, 6);
    CHECK (uc, 3, *= 256, 0);
    CHECK (uc, 3, *= -2, 250);

    /* The type of the constant makes no difference */
    CHECK (uc, 200, /= 3, 66);
    CHECK (sc, -100, /= 3, -33);
    CHECK (sc, -100, %= 3L, -1);
    CHECK (u, 65535u, /= 10, 6553);

    printf ("failures: %d\n", failures);
    return failures;
}
