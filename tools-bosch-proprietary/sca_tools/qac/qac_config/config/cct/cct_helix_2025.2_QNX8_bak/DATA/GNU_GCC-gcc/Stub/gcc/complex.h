#ifndef QAC_COMPLEX
#define QAC_COMPLEX

/* The following macros are not defined in GCC's complex.h */
#define _Complex_I 0.0f
#define I _Complex_I

#if ((__QAC_MAJOR__ > 82) || ((__QAC_MAJOR__ == 82) && (__QAC_MINOR__ >= 2)))
#define _PRQA_Imaginary_I ((imaginary float)1.0f) /* TODO this is wrong (produces 0i), need support for "1.0fi" syntax */
                                             /*      not possible to define this constant without extension magic */
#define _PRQA_Complex_I (0.0f + _PRQA_Imaginary_I)

#define _Complex_I _PRQA_Complex_I
#define I _Complex_I
#endif


#include_next "complex.h"

#endif
