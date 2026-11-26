/* Exercise compare operator edge cases in forward and reverse forms;
**   unsigned char: literals, autos.
**   Branch context
** Note: will cause many compiler warnings:
** -- Result of comparison is always (true|false)
** -- Unreachable code
*/

#define TEST_NAME  "compare-rev21-br"

#include "compare-rev-br.h"
#include "compare-rev21.h"
