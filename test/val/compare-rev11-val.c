/* Exercise compare operator edge cases in forward and reverse forms;
**   signed char: literals, autos.
**   Value context
** Note: will cause many compiler warnings:
** -- Result of comparison is always (true|false)
** -- Condition is (never|always) true
** -- Unreachable code
*/

#define TEST_NAME  "compare-rev11-val"

#include "compare-rev-val.h"
#include "compare-rev11.h"
