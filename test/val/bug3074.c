/*
  Copyright 2026 The cc65 Authors

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely, subject to the following restrictions:

  1. The origin of this software must not be misrepresented; you must not
     claim that you wrote the original software. If you use this software
     in a product, an acknowledgment in the product documentation would be
     appreciated but is not required.
  2. Altered source versions must be plainly marked as such, and must not be
     misrepresented as being the original software.
  3. This notice may not be removed or altered from any source distribution.
*/

/*
  Dividing a negative value by a constant power of two must round towards
  zero, so the result must be the same as with a variable divisor.
  See issues #169 and #3074.
*/

#include <stdio.h>

static unsigned int failures = 0;

static signed char c, d, select;
static unsigned char u;
static int i, j, int_divisor;
static long l, m, long_divisor;

static void check (const char* name, long value, long divisor, long result, long expected)
{
    if (result != expected) {
        printf ("%s: %ld / %ld is %ld, expected %ld\n",
                name, value, divisor, result, expected);
        ++failures;
    }
}

/* Try a constant divisor with all types, as an operator and as an assignment */
#define TEST(divisor)                                               \
    do {                                                            \
        int_divisor = (divisor);                                    \
        long_divisor = (divisor);                                   \
        check ("char", c, divisor, c / (divisor), c / int_divisor); \
        check ("int", i, divisor, i / (divisor), i / int_divisor);  \
        check ("long", l, divisor, l / (divisor), l / long_divisor); \
        d = c;                                                      \
        d /= (divisor);                                             \
        check ("char /=", c, divisor, d, (signed char)(c / int_divisor)); \
        j = i;                                                      \
        j /= (divisor);                                             \
        check ("int /=", i, divisor, j, i / int_divisor);           \
        m = l;                                                      \
        m /= (divisor);                                             \
        check ("long /=", l, divisor, m, l / long_divisor);         \
    } while (0)

static void test (void)
{
    TEST (2);
    TEST (-2);
    TEST (4);
    TEST (-4);
    TEST (8);
    TEST (-8);
    TEST (16);
    TEST (-16);
    TEST (64);
    TEST (-64);
    TEST (128);
    TEST (-128);
    TEST (256);
    TEST (-256);
    TEST (1024);
    TEST (-1024);
    TEST (16384);
    TEST (-16384);

    /* More than one path leads to the division */
    int_divisor = 64;
    check ("conditional", select ? u : c, 64,
           (select ? u : c) / 64, (select ? u : c) / int_divisor);
}

int main (void)
{
    static const int values[] = {
        0, 1, 2, 3, 4, 5, 7, 8, 9, 63, 64, 65, 126, 127, 128, 129, 255, 256,
        257, 1023, 1024, 1025, 16383, 16384, 16385, 32766, 32767
    };
    unsigned char n;

    for (n = 0; n < sizeof (values) / sizeof (values[0]); ++n) {
        select = n & 1;

        i = values[n];
        c = (signed char) i;
        u = (unsigned char) i;
        l = i * 65537L;
        test ();

        i = -values[n];
        c = (signed char) i;
        l = i * 65537L;
        test ();
    }

    i = -32767 - 1;
    c = -128;
    l = -2147483647L - 1L;
    test ();

    printf ("failures: %u\n", failures);
    return failures != 0;
}
