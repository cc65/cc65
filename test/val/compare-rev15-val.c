/* Exercise compare operator edge cases in forward and reverse forms;
**   signed char: autos, long literals
**   Value context
** Note: will cause many compiler warnings:
** -- Result of comparison is always (true|false)
** -- Condition is (never|always) true
** -- Unreachable code
*/

#define TEST_NAME  "compare-rev15-val"

#include "compare-rev-val.h"
#include "compare-rev15.h"
