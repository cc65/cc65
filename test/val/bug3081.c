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

    /* Bitwise operators, with constants inside and outside of the range of the lhs */
    CHECK (uc, 0x5A, |= 0x81, 0xDB);
    CHECK (uc, 0x5A, |= 0x1200, 0x5A);
    CHECK (uc, 0x5A, |= -256, 0x5A);
    CHECK (uc, 0x5A, &= 0xFF0F, 0x0A);
    CHECK (uc, 0x5A, &= 0x100, 0);
    CHECK (uc, 0x5A, &= -2L, 0x5A);
    CHECK (uc, 0x5A, ^= 0x1FF, 0xA5);
    CHECK (uc, 0x5A, ^= -1, 0xA5);
    CHECK (sc, 0x5A, |= 0x80, -38);
    CHECK (sc, -1, &= 0x17F, 127);
    CHECK (sc, -1, &= 0x80u, -128);
    CHECK (sc, 0x5A, ^= 0xFFFFu, -91);
    CHECK (sc, -128, ^= 0x10080L, 0);
    CHECK (i, 0x1234, |= 0x8000u, -28108);
    CHECK (i, 0x1234, |= 0x10001L, 0x1235);
    CHECK (i, -1, &= 0x100FFL, 0xFF);
    CHECK (i, -1, &= 0xFF00u, -256);
    CHECK (i, 0x1234, ^= -1L, -4661);
    CHECK (u, 0x1234, |= -256, 0xFF34u);
    CHECK (u, 0xFFFFu, &= 0x1FF00L, 0xFF00u);
    CHECK (u, 0x1234, ^= 0xFFFFFFFFUL, 0xEDCBu);
    CHECK (l, 0x12345678L, |= -256, -136);
    CHECK (l, 0x12345678L, |= 0xFF00u, 0x1234FF78L);
    CHECK (l, 0x12345678L, &= -256, 0x12345600L);
    CHECK (l, 0x12345678L, &= 0xFF00u, 0x5600L);
    CHECK (l, 0x12345678L, ^= -1, -305419897L);
    CHECK (l, 0x12345678L, ^= 0xFFFFu, 0x1234A987L);

    /* Shifts have the type of the lhs, whatever the type of the constant is */
    CHECK (uc, 0x81, <<= 1, 2);
    CHECK (uc, 0x81, <<= 7L, 0x80);
    CHECK (uc, 0x81, >>= 1, 0x40);
    CHECK (uc, 0x81, >>= 7UL, 1);
    CHECK (sc, 0x41, <<= 1, -126);
    CHECK (sc, -127, >>= 1, -64);
    CHECK (sc, -127, >>= 7u, -1);
    CHECK (i, 0x4001, <<= 1, -32766);
    CHECK (i, -32767, >>= 1u, -16384);
    CHECK (i, -32767, >>= 15UL, -1);
    CHECK (u, 0x8001u, <<= 8, 0x100);
    CHECK (u, 0x8001u, >>= 1L, 0x4000);
    CHECK (u, 0x8001u, >>= 15, 1);
    CHECK (l, 0x10001L, <<= 15, -2147450880L);
    CHECK (l, -65536L, >>= 8u, -256);
    CHECK (l, -65536L, >>= 31, -1);

    printf ("failures: %d\n", failures);
    return failures;
}
