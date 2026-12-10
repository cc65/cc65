/* Exercise compare operator edge cases in forward and reverse forms;
**   unsigned int: literals, autos.
**   Value context
** Note: will cause many compiler warnings:
** -- Result of comparison is always (true|false)
** -- Condition is (never|always) true
*/

#define TEST_NAME  "compare-rev41-val"

#include "compare-rev-val.h"
#include "compare-rev41.h"
