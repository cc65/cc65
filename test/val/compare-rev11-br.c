/* Exercise compare operator edge cases in forward and reverse forms;
**   signed char: literals, autos.
**   Branch context
** Note: will cause many compiler warnings:
** -- Result of comparison is always (true|false)
** -- Condition is (never|always) true
** -- Unreachable code
*/

#define TEST_NAME  "compare-rev11-br"

#include "compare-rev-br.h"
#include "compare-rev11.h"
