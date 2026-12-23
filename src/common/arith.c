/*****************************************************************************/
/*                                                                           */
/*                                  arith.c                                  */
/*                                                                           */
/*                          Wrap around arithmetic                           */
/*                                                                           */
/*                                                                           */
/*                                                                           */
/* This software is provided 'as-is', without any expressed or implied       */
/* warranty.  In no event will the authors be held liable for any damages    */
/* arising from the use of this software.                                    */
/*                                                                           */
/* Permission is granted to anyone to use this software for any purpose,     */
/* including commercial applications, and to alter it and redistribute it    */
/* freely, subject to the following restrictions:                            */
/*                                                                           */
/* 1. The origin of this software must not be misrepresented; you must not   */
/*    claim that you wrote the original software. If you use this software   */
/*    in a product, an acknowledgment in the product documentation would be  */
/*    appreciated but is not required.                                       */
/* 2. Altered source versions must be plainly marked as such, and must not   */
/*    be misrepresented as being the original software.                      */
/* 3. This notice may not be removed or altered from any source              */
/*    distribution.                                                          */
/*                                                                           */
/*****************************************************************************/



/* Signed overflow is undefined behavior in C. The functions in this module do
** the calculation in unsigned long, so the result wraps around instead. They
** are used by the expression evaluation in the assembler and the linker, which
** must come to the same results. See shift.h for the shift operations.
*/



/* common */
#include "arith.h"



/*****************************************************************************/
/*                                   Code                                    */
/*****************************************************************************/



long add_l (long l, long r)
/* Return l + r */
{
    return (long) ((unsigned long) l + (unsigned long) r);
}



long sub_l (long l, long r)
/* Return l - r */
{
    return (long) ((unsigned long) l - (unsigned long) r);
}



long mul_l (long l, long r)
/* Return l * r */
{
    return (long) ((unsigned long) l * (unsigned long) r);
}



long neg_l (long l)
/* Return -l */
{
    return (long) (0UL - (unsigned long) l);
}
