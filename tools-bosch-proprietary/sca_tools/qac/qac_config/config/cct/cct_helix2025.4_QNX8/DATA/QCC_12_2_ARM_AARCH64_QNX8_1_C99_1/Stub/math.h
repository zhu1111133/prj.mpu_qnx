#ifndef __QACSTUB_MATH_H
#define __QACSTUB_MATH_H

/* stub header providing supporting qac analysis */

int __builtin_isgreater(long double l, long double r);
int __builtin_isgreaterequal(long double l, long double r);
int __builtin_isless(long double l, long double r);
int __builtin_islessequal(long double l, long double r);
int __builtin_islessgreater(long double l, long double r);
int __builtin_isunordered(long double l, long double r);

#include_next <math.h>

#endif