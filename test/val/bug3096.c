/* Bug #3096 - OptCmp7 removed a TXA although A was used at the branch target */

#include <stdio.h>

unsigned char uc;

unsigned f (void)
{
    if (uc >> 8) {
        return 7;
    }
    return 0;
}

int main (void)
{
    unsigned res;

    /* Leaves a non-zero value in A */
    uc = 5;
    res = f ();

    if (res != 0) {
        printf ("got %u, expected 0\n", res);
        return 1;
    }
    return 0;
}
