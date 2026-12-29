/* bug #3085 - Internal compiler error on bit-field /= and %= with a long constant */

#include <stdio.h>
#include <stdlib.h>

static unsigned char failures = 0;

#define CHECK(member, init, op, expect)                         \
    do {                                                        \
        s.member = (init);                                      \
        s.member op;                                            \
        if (s.member != (expect)) {                             \
            ++failures;                                         \
            printf ("s.%s = %s, s.%s %s: got %d, expected %d\n", \
                    #member, #init, #member, #op,               \
                    (int) s.member, (expect));                  \
        }                                                       \
        if (s.guard != 5) {                                     \
            ++failures;                                         \
            printf ("s.%s %s: guard changed\n", #member, #op);  \
            s.guard = 5;                                        \
        }                                                       \
    } while (0)

static struct {
    unsigned guard : 3;
    unsigned u5    : 5;
    signed   s5    : 5;
    unsigned u12   : 12;
    signed   s12   : 12;
} s = { 5 };

int main (void)
{
    CHECK (u5, 23, /= 2L, 11);
    CHECK (u5, 23, /= 3L, 7);
    CHECK (u5, 23, /= 3UL, 7);
    CHECK (u5, 23, /= 100000L, 0);
    CHECK (u5, 23, %= 4L, 3);
    CHECK (u5, 23, %= 9L, 5);
    CHECK (u5, 23, %= 8UL, 7);
    CHECK (u5, 23, %= 100000L, 23);

    CHECK (s5, -13, /= 3L, -4);
    CHECK (s5, -13, /= -3L, 4);
    CHECK (s5, -13, %= 5L, -3);

    CHECK (u12, 3001, /= 7L, 428);
    CHECK (u12, 3001, %= 7L, 5);

    CHECK (s12, -2001, /= 7L, -285);
    CHECK (s12, -2001, %= 7L, -6);
    /* (4294965295 / 7) & 0xFFF, sign-extended from 12 bits */
    CHECK (s12, -2001, /= 7UL, -2042);

    printf ("failures: %d\n", failures);
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
