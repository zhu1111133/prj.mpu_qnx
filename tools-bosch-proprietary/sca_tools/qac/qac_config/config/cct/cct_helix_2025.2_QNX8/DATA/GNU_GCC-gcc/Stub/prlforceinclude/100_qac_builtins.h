#ifndef 100_QAC_BUILTINS_H_
#define 100_QAC_BUILTINS_H_

double __builtin_nan (const char *);
float __builtin_nanf (const char *);
long double __builtin_nanl (const char *);
double __builtin_nans (const char *);
float __builtin_nansf (const char *);
long double __builtin_nansl (const char *);

#define __has_cpp_attribute(ATTR) 0

#endif // 100_QAC_BUILTINS_H_
