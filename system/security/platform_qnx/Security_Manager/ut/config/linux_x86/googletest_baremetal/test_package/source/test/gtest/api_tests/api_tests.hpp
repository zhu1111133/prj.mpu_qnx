#ifndef API_TESTS_HPP
#define API_TESTS_HPP

//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
// Maintainer(s): Hua Minh Tri (RBVH/EDA1)
//-----------------------------------------------------------------------------

// clang-format off
/** @file api_tests.hpp
 * /brief
 * Validationtests for tool qualification of Googletest framwork.
 *
 * | Version | Date       | Description                                          | Author         |
 * | :----:  | :--------  | :----------------------------------------------------| :------------- |
 * | 0.1     | 22.05.2019 | Initial Version of Test Source File                  | M. Ruebesam    |
 * | 1.0     | 10.08.2021 | Update qualification test for Google test 1.11       | HTR1HC         |
 *
 */
// clang-format on
//\cond
#include "SampleCode.hpp"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <gtest/gtest-spi.h>
#include <gtest/gtest.h>
#include <gtest/gtest_prod.h>
#include <iostream>
#include <limits>
#include <math.h>
#include <memory>
#include <stdexcept>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <vector>

#define API_TESTS
#define FEATURE_TESTS
#define GENERAL_TESTS
#define ISO_TESTS

#if GTEST_HAS_EXCEPTIONS
#if GTEST_HAS_RTTI

#ifdef _MSC_VER
#define ERROR_DESC "class std::runtime_error"
#else
#define ERROR_DESC "std::runtime_error"
#endif

#else // GTEST_HAS_RTTI

#define ERROR_DESC "an std::exception-derived error"

#endif // GTEST_HAS_RTTI

static int formatted_code;
static void ThrowRuntimeError(const char *what) { throw std::runtime_error(what); }
static void ThrowAString() { throw "std::string"; }
static void ThrowNothing() {}
static void ThrowAnInteger() { throw 1; }
#endif // GTEST_HAS_EXCEPTIONS

/****** API *********************************/
static int TP_counter = 0; // Counter for Passed Tests to prove ASSERT Methods.
static int Actual_true, Actual_false; // Value to comparison for boolean condition.
static float abs_error; // Absolute error for API functions ASSERT_NEAR and
                 // EXPECT_NEAR.

#define DefVal 255 // Defined value as Test API Input.

static char const *test_string() { return "Test string"; }
//\endcond

#endif
