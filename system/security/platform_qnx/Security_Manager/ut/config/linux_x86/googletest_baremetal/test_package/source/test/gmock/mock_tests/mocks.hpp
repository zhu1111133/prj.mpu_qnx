#ifndef MOCKS_HPP
#define MOCKS_HPP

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


using testing::_;
using ::testing::Action;
using ::testing::An;
using ::testing::Args;
using ::testing::Assign;
using ::testing::DefaultValue;
using ::testing::DeleteArg;
using ::testing::DoAll;
using ::testing::Expectation;
using ::testing::Ge;
using ::testing::Mock;
using ::testing::NiceMock;
using testing::Return;
using ::testing::ReturnArg;
using ::testing::ReturnNew;
using ::testing::ReturnPointee;
using ::testing::ReturnRef;
using ::testing::ReturnRefOfCopy;
using ::testing::SaveArg;
using ::testing::SaveArgPointee;
using ::testing::Sequence;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;
using ::testing::SetArrayArgument;
using ::testing::SetErrnoAndReturn;
using ::testing::StrictMock;
using ::testing::Test;
// using ::testing::Throw;
using ::testing::ByRef;
using ::testing::DoDefault;
using ::testing::IgnoreResult;
using ::testing::Invoke;
using ::testing::InvokeArgument;
using ::testing::InvokeWithoutArgs;
using ::testing::Unused;
using ::testing::WithArg;
using ::testing::WithArgs;
using ::testing::WithoutArgs;


using testing::_;
using testing::AnyNumber;
using testing::Ge;
using testing::InSequence;
using testing::NaggyMock;
using testing::Ref;
using testing::Return;
using testing::Sequence;
using testing::Value;


// Added from matchers
using ::testing::Const;
using ::testing::Eq;

class MockFoo {
public:
  MockFoo() {}

  MOCK_METHOD3(Bar, char(const std::string &s, int i, double x));
  MOCK_METHOD2(Bar2, bool(int x, int y));
  MOCK_METHOD2(Bar3, void(int x, int y));

private:
  GTEST_DISALLOW_COPY_AND_ASSIGN_(MockFoo);
};

class GMockOutputTest : public testing::Test {
protected:
  NaggyMock<MockFoo> foo_;
};

// Added from matchers

/** \brief
 * These are the mocked methods which will be mocked by gmock
 *
 * \Author Nguyen Hoang Duy
 * \Status done
 * \Req SysRS_1217
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 */
static int mockCounter;
class MockWithConstMethods {
public:
  MOCK_CONST_METHOD1(foo, int(int));
  MOCK_CONST_METHOD10(bar, int(int, float, double, unsigned int, int, int, int,
                               int, int, int));
};


/** \brief
 * This is the mock-class derived from the class Mock_Class
 * \Author DST
 * \Status done
 * \Req SysRS_1001
 * \Reviewer MRU
 *
 */
class Mock_Class_DerivedActions : public Mock_Class {

public:
  MOCK_METHOD1(setValue, bool(int newValue));
  MOCK_METHOD0(getValue, int());
  MOCK_METHOD0(voidfct, void());
  MOCK_METHOD0(pointerfct, int *());
  MOCK_METHOD1(overload_fct, int(int x));
  MOCK_METHOD1(overload_fct, int(double x));
  MOCK_CONST_METHOD0(constantFct, int());
  MOCK_METHOD0_T(templateFct, int());
  MOCK_CONST_METHOD0_T(templateFctConst, int());
  MOCK_METHOD2(twoParams, int(int x, int y));
  MOCK_METHOD1(VoidFromString, void(char *str));
};


/** \brief
 * This is the mock-class derived from the class Mock_Class
 * \Author DST
 * \Status done
 * \Req SysRS_1001
 * \Reviewer MRU
 *
 */
class Mock_Class_Derived_sec : public Mock_Class {

  /** \brief
   * These are the mocked methods which will be mocked by gmock
   *
   * \Author DST
   * \Status done
   * \Req SysRS_1001
   * \Reviewer MRU
   *
   */
public:
  MOCK_METHOD1(setValue, bool(int newValue));
  MOCK_METHOD0(getValue, int());
  MOCK_METHOD1(overload_fct, int(int x));
  MOCK_METHOD1(overload_fct, int(double x));
  MOCK_CONST_METHOD0(constantFct, int());
  //	MOCK_METHOD0_T_WITH_CALLTYPE(CONVENTION_TYPE, changeCalltype,
  // bool(void));
  //	MOCK_CONST_METHOD0_WITH_CALLTYPE(CONVENTION_TYPE,changeConstCallType,
  // bool(void));
  MOCK_METHOD0_T(templateFct, int());
  MOCK_CONST_METHOD0_T(templateFctConst, int());
  MOCK_METHOD2(twoParams, int(int x, int y));
};


#endif
