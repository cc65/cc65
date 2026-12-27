/* Bug #3082 - value of prefix ++/-- on a signed char through a pointer */

#include <stdio.h>

static int failures = 0;

#define CHECK(expr, expect) \
    res = (expr); \
    if (res != (expect)) { \
        ++failures; \
        printf ("%s: got %d, expected %d\n", #expr, res, (expect)); \
    }

signed char sc;
signed char a[2];
signed char* psc = &sc;
unsigned char uc;
unsigned char* puc = &uc;
int i = 1;

int main (void)
{
    int res;

    sc = 127;   CHECK (++*psc, -128);
    sc = -2;    CHECK (++*psc, -1);
    sc = -1;    CHECK (++*psc, 0);
    sc = 0;     CHECK (--*psc, -1);
    sc = 1;     CHECK (--*psc, 0);
    sc = -128;  CHECK (--*psc, 127);
    a[1] = 127; CHECK (++a[i], -128);
    a[1] = 0;   CHECK (--a[i], -1);
    sc = 127;   CHECK ((++*psc) + 1, -127);
    sc = 127;   CHECK (++sc, -128);

    /* The value of an unsigned char must not be sign-extended */
    uc = 127;   CHECK (++*puc, 128);
    uc = 0;     CHECK (--*puc, 255);

    /* The value is not used */
    sc = 127;   ++*psc; CHECK (sc, -128);
    sc = -128;  --*psc; CHECK (sc, 127);

    printf ("failures: %d\n", failures);
    return failures;
}
