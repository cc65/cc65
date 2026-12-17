/* Large unsigned long constants remain above every unsigned char value. */

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static unsigned Failures;

#define CHECK(Expr)                                          \
    do {                                                     \
        if (!(Expr)) {                                       \
            if (++Failures == 1) {                           \
                printf ("Failed: %s\n", #Expr);              \
            }                                                \
        }                                                    \
    } while (0)

#define CHECK_ABOVE_CHAR(Low, High)                          \
    do {                                                     \
        CHECK ((Low) < (High));                              \
        CHECK ((Low) <= (High));                             \
        CHECK (!((Low) > (High)));                           \
        CHECK (!((Low) >= (High)));                          \
        CHECK ((High) > (Low));                              \
        CHECK ((High) >= (Low));                             \
        CHECK (!((High) < (Low)));                           \
        CHECK (!((High) <= (Low)));                          \
    } while (0)

int main (void)
{
    unsigned char Value = 0;

    for (;;) {
        CHECK (Value > -1L);
        CHECK_ABOVE_CHAR (Value, 0x100UL);
        CHECK_ABOVE_CHAR (Value, 0x7FFFFFFFUL);
        CHECK_ABOVE_CHAR (Value, 0x80000000UL);
        CHECK_ABOVE_CHAR (Value, ULONG_MAX);
        if (Value == UCHAR_MAX) {
            break;
        }
        ++Value;
    }

    printf ("Comparison failures: %u\n", Failures);
    return Failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
