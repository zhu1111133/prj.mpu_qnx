//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      test_support.hpp
/// @brief     Test support framework: set of macros that helps developing tests.
/// @author    Denis Gurita
//====================================================================================

#ifndef TEST_SUPPORT_HPP_INCLUDED
#define TEST_SUPPORT_HPP_INCLUDED

#include <string.h>

#define CONSUME_ARGC_AND_ARGV_PARAM \
    static_cast<void>(argc);        \
    static_cast<void>(argv)

#define TEST_PASSED()       test_passed()
#define TEST_FAILED(reason) test_failed(reason, __FILE__, __LINE__)

#define ASSERT(actual, reason)                                                                             \
    if (!(actual))                                                                                         \
    {                                                                                                      \
        test_fail_assert("Expected: true but got: " #actual, "Test FAILED: " #reason, __FILE__, __LINE__); \
    }
#define ASSERT_NOT(actual, reason)                                                                          \
    if (actual)                                                                                             \
    {                                                                                                       \
        test_fail_assert("Expected: false but got: " #actual, "Test FAILED: " #reason, __FILE__, __LINE__); \
    }

#ifdef __cplusplus
#define ASSERT_EQUAL(expect, actual, reason)   \
    if ((actual) != (expect))                  \
    {                                          \
        test_fail_binop(                       \
                static_cast<unsigned>(expect), \
                static_cast<unsigned>(actual), \
                " but got Actual: ",           \
                "Test FAILED: " #reason,       \
                __FILE__,                      \
                __LINE__);                     \
    }
#else
#define ASSERT_EQUAL(expect, actual, reason)                                                                                   \
    if ((actual) != (expect))                                                                                                  \
    {                                                                                                                          \
        test_fail_binop((unsigned)expect, (unsigned)actual, " but got Actual: ", "Test FAILED: " #reason, __FILE__, __LINE__); \
    }
#endif

#define ASSERT_EQUAL_CALLONCE(typ, expect, actual, reason)                                                                   \
    {                                                                                                                        \
        typ act = actual;                                                                                                    \
        typ exp = expect;                                                                                                    \
        if ((act) != (exp))                                                                                                  \
        {                                                                                                                    \
            test_fail_binop((unsigned)exp, (unsigned)act, " but got Actual: ", "Test FAILED: " #reason, __FILE__, __LINE__); \
        }                                                                                                                    \
    }
#define ASSERT_NOT_EQUAL(expect, actual, reason)                                                                                      \
    if ((actual) == (expect))                                                                                                         \
    {                                                                                                                                 \
        test_fail_binop((unsigned)expect, (unsigned)actual, " to differ from Actual: ", "Test FAILED: " #reason, __FILE__, __LINE__); \
    }
#define ASSERT_COMPARE(expect, comparison, actual, reason)                                                                               \
    if (!((expect)comparison(actual)))                                                                                                   \
    {                                                                                                                                    \
        test_fail_binop(                                                                                                                 \
                (unsigned)expect, (unsigned)actual, " should be " #comparison " Actual: ", "Test FAILED: " #reason, __FILE__, __LINE__); \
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

    extern int test_printf(const char* format, ...);
    extern void test_start(const char* new_test_name);
    extern void test_passed(void);
    extern void test_failed(const char* errmsg, const char* file, unsigned line);
    extern void test_fail_assert(const char* expr, const char* errmsg, const char* file, unsigned line);
    extern void test_fail_binop(unsigned expect, unsigned actual, const char* expr, const char* errmsg, const char* file, unsigned line);

    /**
     * Helper function to standardize the reporting of pass/fail result.
     * @note This declaration and definition could be moved elsewhere to be used more widely.
     * @param[in] requirementNumber The software requirement number (from the AUTOSAR specification).
     * If set to 0 (zero), just print the standard banner (between tests for cosmetic reasons).
     * @param[in] passed true if the test passed, false if the test failed.
     * @param[in] extraTextPass A string literal to be shown if the test passed.
     * @param[in] extraTextFail A string literal to be shown if the test failed.
     * @retval 0 if the test passed, 1 if the test failed.
     * Use the return code to keep a running count of failures (without having to have an extra if statement each time).
     */
    extern int
    test_result_combined(int requirementNumber, bool passed, char const* extraTextPass = nullptr, char const* extraTextFail = nullptr);

#ifdef __cplusplus
}
#endif
#endif // TEST_SUPPORT_HPP_INCLUDED
