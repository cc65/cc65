/* Check that cl65 passes its arguments on to cc65 unchanged.
** The STRx macros are defined on the command line, see the Makefile.
*/

#include <stdio.h>
#include <string.h>

static unsigned char failures = 0;

static void check (const char* str, const char* ref)
{
    if (strcmp (str, ref) != 0) {
        printf ("got: %s, expected: %s\n", str, ref);
        ++failures;
    }
}

int main (void)
{
    check (STR1, "1.2");
    check (STR2, "1 2");
    check (STR3, "a\"b\"c");
    return failures;
}
