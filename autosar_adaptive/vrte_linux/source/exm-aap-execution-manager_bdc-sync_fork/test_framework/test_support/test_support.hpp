//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//! \file       test_support.hpp
//  \brief      Test support framework: set of macros that helps developing tests.
//  \copyright  Robert Bosch GmbH 2017
//  \author
//  \version
//  \remarks    to be changed by user: no<BR>
//              platform dependent:    no
//  <B>Description</B>
//  Very lightweight tests framework that simplify and unify test developing.
//  First version will log to the console.
//

#ifndef TEST_SUPPORT_HPP_INCLUDED
#define TEST_SUPPORT_HPP_INCLUDED

#include <string.h>

#define TEST_PASSED() test_passed()
#define TEST_FAILED(reason) test_failed(reason, __FILE__, __LINE__)

#define ASSERT(actual, reason)\
  if (!(actual)) {\
    test_fail_assert("Expected: true but got: " #actual, "Test FAILED: " #reason, __FILE__, __LINE__);\
  }
#define ASSERT_NOT(actual, reason)\
  if (actual) {\
    test_fail_assert("Expected: false but got: " #actual, "Test FAILED: " #reason, __FILE__, __LINE__);\
  }

#ifdef __cplusplus
#define ASSERT_EQUAL(expect, actual, reason)\
  if ((actual) != (expect)) {\
    test_fail_binop(static_cast<unsigned>(expect), static_cast<unsigned>(actual), " but got Actual: ", "Test FAILED: " #reason, __FILE__, __LINE__);\
  }
#else
#define ASSERT_EQUAL(expect, actual, reason)\
  if ((actual) != (expect)) {\
    test_fail_binop((unsigned)expect, (unsigned)actual, " but got Actual: ", "Test FAILED: " #reason, __FILE__, __LINE__);\
  }
#endif

#define ASSERT_EQUAL_CALLONCE(typ, expect, actual, reason)\
  {typ act = actual; typ exp = expect; if ((act) != (exp)) {\
    test_fail_binop((unsigned)exp, (unsigned)act, " but got Actual: ", "Test FAILED: " #reason, __FILE__, __LINE__);\
  }}
#define ASSERT_NOT_EQUAL(expect, actual, reason)\
  if ((actual) == (expect)) {\
    test_fail_binop((unsigned)expect, (unsigned)actual, " to differ from Actual: ", "Test FAILED: " #reason, __FILE__, __LINE__);\
  }
#define ASSERT_COMPARE(expect, comparison, actual, reason)\
    if (!((expect) comparison (actual))) {\
    test_fail_binop((unsigned)expect, (unsigned)actual, " should be " #comparison " Actual: ", "Test FAILED: " #reason, __FILE__, __LINE__);\
    }

#ifndef TEST_START
 #define TEST_START(new_test_name) test_start(new_test_name)
#endif

#ifndef TEST_PRINTF
 #define TEST_PRINTF(format, ...) test_printf(format, ##__VA_ARGS__)
#endif

#ifdef __cplusplus
extern "C"
{
#endif

// global variables and functions used by test support
extern char test_name[250];

extern int test_printf(const char *format, ...);
extern void test_start(const char *new_test_name);
extern void test_passed(void);
extern void test_failed(const char *errmsg, const char *file, unsigned line);
extern void test_fail_assert(const char *expr, const char *errmsg, const char *file, unsigned line);
extern void test_fail_binop(unsigned expect, unsigned actual, const char *expr, const char *errmsg, const char *file, unsigned line);
#ifdef __cplusplus
}
#endif
#endif // TEST_SUPPORT_HPP_INCLUDED
