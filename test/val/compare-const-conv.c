/* Comparisons between two numeric constants of different types must
** apply the usual arithmetic conversions before they are folded, as
** the same comparisons on variables do.
** Note: causes "Result of comparison is always ..." warnings.
*/

#include <stdio.h>

static int failures = 0;

#define CHECK(expr, want) \
    if ((expr) != (want)) { \
        printf("%s should be %d\n", #expr, want); \
        ++failures; \
    }

int main(void)
{
    /* unsigned int converts to long: a signed compare */
    CHECK((unsigned)32785 >= -669778560L, 1)
    CHECK((unsigned)32768 < -65536L, 0)
    CHECK(65535u > -1L, 1)
    CHECK(-1L < 0u, 1)

    /* long converts to unsigned long: an unsigned compare in 32 bits */
    CHECK(-32769L >= 4294967295UL, 0)
    CHECK(-1L == 4294967295UL, 1)
    CHECK(4294967295UL > -2L, 1)

    /* int converts to unsigned int: an unsigned compare in 16 bits */
    CHECK(-1 == 65535u, 1)
    CHECK(-1 > 0u, 1)
    CHECK(0u < -30000, 1)

    /* unchanged: both signed */
    CHECK(-1 < 0, 1)
    CHECK(-1L < 0, 1)

    if (failures) {
        printf("failures: %d\n", failures);
    }
    return failures;
}
