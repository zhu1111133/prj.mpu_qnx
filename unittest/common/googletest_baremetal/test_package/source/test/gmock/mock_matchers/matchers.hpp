#ifndef MATCHERS_HPP
#define MATCHERS_HPP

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
/** @file gmock_validation_tests.cpp
 * /brief
 * Validationtests for tool qualification of googlemock framwork.
 *
 * | Version | Date       | Description                                     | Author         |
 * | :----:  | :--------  | :-----------------------------------------------| :------------- |
 * | 0.1     | 22.05.2019 | Initial Version of Test Source File             | M. Ruebesam    |
 * | 1.0     | 10.08.2021 | Update qualificationtest for Google test 1.11   | HTR1HC         |
 *
 */
// clang-format on

//\cond
#include "Mock_Class.h"
#include <iostream>
#include <limits>
#include <stddef.h>
#include <string>
#include <vector>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#if defined(GTEST_OS_WINDOWS)
#include <objbase.h>
#endif

#include "gmock/internal/gmock-port.h"
#include "gtest/gtest-spi.h"


using namespace std;

using testing::_;
using testing::AllArgs;
using ::testing::AllOf;
using ::testing::An;
using testing::AnyOf;
using testing::Args;
using ::testing::ContainerEq;
using ::testing::Contains;
using testing::ContainsRegex;
using ::testing::DoubleEq;
using ::testing::DoubleNear;
using ::testing::Each;
using ::testing::ElementsAre;
using testing::EndsWith;
using ::testing::Eq;
using testing::ExplainMatchResult;
using ::testing::Field;
using testing::Field;
using ::testing::FloatEq;
using ::testing::FloatNear;
using ::testing::Ge;
using ::testing::Gt;
using testing::HasSubstr;
using ::testing::IsEmpty;
using ::testing::IsNull;
using ::testing::Key;
using ::testing::Le;
using ::testing::Lt;
using ::testing::Matcher;
using testing::MatcherCast;
using testing::Matches;
using ::testing::MatchesRegex;
using testing::MatchesRegex;
using ::testing::NanSensitiveDoubleEq;
using ::testing::NanSensitiveDoubleNear;
using ::testing::NanSensitiveFloatEq;
using ::testing::NanSensitiveFloatNear;
using ::testing::Ne;
using ::testing::Not;
using ::testing::NotNull;
using testing::Pair;
using ::testing::Pointee;
using ::testing::Pointwise;
using testing::Property;
using ::testing::Ref;
using ::testing::ResultOf;
using testing::Return;
using testing::SafeMatcherCast;
using ::testing::SizeIs;
using ::testing::StartsWith;
using testing::StrCaseEq;
using testing::StrCaseNe;
using testing::StrEq;
using testing::StringMatchResultListener;
using testing::StrNe;
using testing::Truly;
using ::testing::TypedEq;
using ::testing::UnorderedElementsAre;
using ::testing::UnorderedElementsAreArray;
using testing::Value;
using ::testing::WhenSorted;
using ::testing::WhenSortedBy;
using ::testing::Const;

using std::pair;
class MockTestClass : public Mock_Class {
public:
  MOCK_METHOD1(setValue, bool(int new_value));
  MOCK_METHOD1(pass_by_pointer, void(int *new_value));
  MOCK_METHOD1(pass_by_reference, void(int &new_value));
  MOCK_METHOD1(setDouble, void(double new_value));
  MOCK_METHOD1(setFloat, void(float new_value));
  MOCK_METHOD0(getValue, int());
  MOCK_METHOD1(passStruct, bool(testStruct_t struct_bla));
  MOCK_METHOD2(passMultiargs, int(int x1, int x2));
};

static bool assert_abortion = false;

//\cond
static std::string OfType(const std::string &type_name) {
#if GTEST_HAS_RTTI
  return testing::internal::IsReadableTypeName(type_name) ? " (of type " + type_name + ")" : "";
#else
  return "";
#endif
}


MATCHER(CUSTOM_MATCHER, "") { return (arg % 2) == 0; }

MATCHER_P(CUSTOM_MATCHER_P, divisor, "") { return ((arg % divisor) == 0); }

MATCHER_P2(CUSTOM_MATCHER_P2, low_limit, high_limit, "") {
  return ((arg > low_limit) && (arg < high_limit));
}


static int f_isEven(int a) {
  if (a % 2 == 0) {
    return 1;
  }
  return 0;
}


//\endcond


#endif
