#ifndef PRQA_QAC_HAS_MACROS_H
#define PRQA_QAC_HAS_MACROS_H

/* This header is also included for C++ */

/* has_attribute. Note that leaving out the define is the same as defining it as 0 */
#define PRQA_ATTRIBUTE__init_priority__ 0
#define PRQA_ATTRIBUTEinit_priority 0
#define PRQA_ATTRIBUTE__always_inline__ 1
#define PRQA_ATTRIBUTEalways_inline 1
#define PRQA_ATTRIBUTE__deprecated__ 1
#define PRQA_ATTRIBUTEdeprecated 1
#define PRQA_ATTRIBUTE__noinline__ 1
#define PRQA_ATTRIBUTEnoinline 1
#define PRQA_ATTRIBUTE__noreturn__ 0
#define PRQA_ATTRIBUTEnoreturn 0
#define PRQA_ATTRIBUTE__nothrow__ 0
#define PRQA_ATTRIBUTEnothrow 0
#define PRQA_ATTRIBUTE__visibility__ 1
#define PRQA_ATTRIBUTEvisibility 1
#define PRQA_ATTRIBUTE__enum_extensibility__ 0
#define PRQA_ATTRIBUTEenum_extensibility 0

/* has_builtin */
#define PRQA_BUILTIN__builtin_inf 1
#define PRQA_BUILTIN__builtin_inf__ 1
#define PRQA_BUILTINbuiltin_inf 1

/* has_feature */
/* Also used for has_extension */
#define PRQA_FEATUREobjc_arc 0
#define PRQA_FEATURE__objc_arc__ 0
#define PRQA_FEATUREobjc_arc_weak 0
#define PRQA_FEATURE__objc_arc_weak__ 0
#define PRQA_FEATUREcxx_inline_namespaces 1

#endif
