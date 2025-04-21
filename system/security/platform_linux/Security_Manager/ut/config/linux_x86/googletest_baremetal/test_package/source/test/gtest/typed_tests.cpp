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
/** @file typed_tests.cpp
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

#include "api_tests/api_tests.hpp"

// Same as std::is_same<>.
template <typename T, typename U> struct IsSame {
  enum { value = false };
};

template <typename T> struct IsSame<T, T> {
  enum { value = true };
};

template <typename T> class TypedTestP : public testing::Test {};

TYPED_TEST_SUITE_P(TypedTestP);

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1189 \Req SysRS_1190
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TypedTestP.SuccessP |
| :---------- | :------------------ |
| Author      | OD81HC              |
| Last Change | 20.07.2021          |
| Review      | HTR1HC, 10.08.2021  |

 * Test if gtest can execute tests at runtime (with instantiation)
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Register the Test-class with TYPED_TEST_SUITE_P(TypedTestP);
 * - <b>Test-Goal:</b>
 * 	- Test if gtest can handle template tests
 * - <b>Test-Steps:</b>
 * 	- Run a Typed test for the registered TypedTestP Class
 *  - TypeParam defines n with value: 0
 *  - Compare n with 0U.
 *  - Compare n with (int)0.
 *  - Compare n with (char)0.
 * - <b>Expected Result:</b> testify the truth of below equations
 *   -(char) n = 0
 *   -(int) n = 0
 *   -(unsigned int) n = 0
 *   - PASSED.
 *  \latexonly \newpage \endlatexonly
 */

TYPED_TEST_P(TypedTestP, SuccessP) {
  TypeParam n = 0;
  EXPECT_EQ(n, 0U);
  EXPECT_EQ(n, (int)0);
  EXPECT_EQ(n, (char)0);
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1189 \Req SysRS_1190 \Req SysRS_1191
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TypedTestP.FailureF |
| :---------- | :------------------ |
| Author      | OD81HC              |
| Last Change | 20.07.2021          |
| Review      | HTR1HC, 10.08.2021  |

 * Test if gtest can execute tests at runtime (with instantiation)
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Register the Test-class with TYPED_TEST_SUITE_P(TypedTestP);
 * - <b>Test-Goal:</b>
 * 	- Test if gtest can handle template tests
 * - <b>Test-Steps:</b>
 * 	- Run a Typed test for the registered TypedTestP Class
 *  - TypeParam defines n with value: 0
 *  - Compare n with 1U.
 * - <b>Expected Result:</b>
 *   - (1U) and (n = 0) is not equal.
 *   - FAILED.
 *  \latexonly \newpage \endlatexonly
 */

TYPED_TEST_P(TypedTestP, FailureF) {
  TypeParam n = 0;
  EXPECT_EQ(1U, n) << "Expected failure";
}

REGISTER_TYPED_TEST_SUITE_P(TypedTestP, SuccessP, FailureF);

typedef testing::Types<unsigned char, unsigned int> UnsignedTypes;
INSTANTIATE_TYPED_TEST_SUITE_P(Unsigned, TypedTestP, UnsignedTypes);

class TypedTestPNames {
public:
  template <typename T> static std::string GetName(int i) {
    std::string stored_variable;
    if (IsSame<T, unsigned char>::value) {
      stored_variable =
          std::string("unsignedChar") + ::testing::PrintToString(i);
    } else if (IsSame<T, unsigned int>::value) {
      stored_variable =
          std::string("unsignedInt") + ::testing::PrintToString(i);
    } else {
      stored_variable = "";
    }
    return stored_variable;
  }
};

INSTANTIATE_TYPED_TEST_SUITE_P(UnsignedCustomName, TypedTestP, UnsignedTypes, TypedTestPNames);
//\cond

using testing::Test;

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1205
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | InstantiateTypedTestSuitePClass |
| :---------- | :------------------------------ |
| Author      | Nguyen Hoang Duy                |
| Last Change | 15.07.2021                      |
| Review      | HTR1HC, 10.08.2021              |

 * INSTANTIATE_TYPED_TEST_SUITE_P(InstantiationName,TestSuiteName,Types) \n
 * instantiates the type-parameterized test suite TestSuiteName. The test suite
must be registered with REGISTER_TYPED_TEST_SUITE_P.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can instantiate tests with param at runtime
 * - <b>Test-Steps:</b>
 * 		- Create fixture class.
 * 		- Write test suite with TYPED_TEST_SUITE_P and increase the
INSTANTIATE_TYPED_TEST_SUITE_P_counter
 * 		- Register all test patterns using REGISTER_TYPED_TEST_SUITE_P
 * 		- Instantiates the type-parameterized test suite TestSuiteName
 * - <b>Expected Result:</b>
 * 	- Googletest instantiates automatically test suites for each registered
types.
 *  \latexonly \newpage \endlatexonly
 */

int INSTANTIATE_TYPED_TEST_SUITE_P_counter = 0;
template <typename T> class InstantiateTypedTestSuitePClass : public Test {};

TYPED_TEST_SUITE_P(InstantiateTypedTestSuitePClass);

TYPED_TEST_P(InstantiateTypedTestSuitePClass, Test1P) {
  bool x;
  if (INSTANTIATE_TYPED_TEST_SUITE_P_counter == 0) {
    x = ::std::is_same<char, TypeParam>::value;
    EXPECT_TRUE(x);
    INSTANTIATE_TYPED_TEST_SUITE_P_counter++;
  } else if (INSTANTIATE_TYPED_TEST_SUITE_P_counter == 1) {
    x = ::std::is_same<int, TypeParam>::value;
    EXPECT_TRUE(x);
    INSTANTIATE_TYPED_TEST_SUITE_P_counter++;
  } else {
    INSTANTIATE_TYPED_TEST_SUITE_P_counter++;
  }
}

REGISTER_TYPED_TEST_SUITE_P(InstantiateTypedTestSuitePClass, Test1P);

using type1 = ::testing::Types<char, int>;
INSTANTIATE_TYPED_TEST_SUITE_P(InstantiateTypedTestSuitePTest, InstantiateTypedTestSuitePClass, type1);

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1205
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | InstantiateTypedTestSuitePClass.Test2 |
| :---------- | :------------------------------------ |
| Author      | Nguyen Hoang Duy                      |
| Last Change | 15.07.2021                            |
| Review      | HTR1HC, 10.08.2021                    |

 * INSTANTIATE_TYPED_TEST_SUITE_P(InstantiationName,TestSuiteName,Types) \n
 * instantiates the type-parameterized test suite TestSuiteName. The test suite
must be registered with REGISTER_TYPED_TEST_SUITE_P.
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Run the test InstantiateTypedTestSuitePClass_CC.Test1
 * - <b>Test-Goal:</b>
 * 	- Test if gtest can create list of test suites corresponding to type
list.
 * - <b>Test-Steps:</b>
 * 		- Expect the INSTANTIATE_TYPED_TEST_SUITE_P_counter is correct
 * - <b>Expected Result:</b>
 *   - Pass.
 *  \latexonly \newpage \endlatexonly
 */

TEST(InstantiateTypedTestSuitePClass, Test2P) {
  EXPECT_EQ(INSTANTIATE_TYPED_TEST_SUITE_P_counter, 2);
}


/** \brief
 * This is the template test for gtest.
 *
 * \Author DST
 * \Status done
 * \Req SysRS_0104
 * \Reviewer RBR
 *
 */

template <typename T> class TemplateTest : public ::testing::Test {};
/** \brief
 * These are the tested types for gtest.
 *
 * \Author DST
 * \Status done
 * \Req SysRS_0104
 * \Reviewer RBR
 *
 */
using MyTypes = ::testing::Types<char, int, unsigned int>;
TYPED_TEST_SUITE(TemplateTest, MyTypes);

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0104
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | TemplateTest.001 |
| :---------- | :--------------- |
| Author      | D. Stolp         |
| Last Change | 29.10.2018       |

 * Test if gtest can execute tests at runtime (with instantiation)
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-Register the Test-class with TYPED_TEST_SUITE(TemplateTest, MyTypes);
 * - <b>Test-Goal:</b>
 * 	- Test if gtest can handle template tests
 * - <b>Test-Steps:</b>
 * 		-Run a Typed test for the registered TemplateTest Class
 * - <b>Expected Result:</b>
 *   -(char) n = 0
 *   -(int) n = 0
 *   -(unsigned int) n = 0
 *  \latexonly \newpage \endlatexonly
 */
TYPED_TEST(TemplateTest, 001P) {
  TypeParam n = 0;
  EXPECT_EQ(n, 0);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0062
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | TemplateTest.002 |
| :---------- | :--------------- |
| Author      | R. Brandner      |
| Last Change | 29.10.2018       |

 * Tests the overloaded operator "==" of the class Base_Class, \n
 * which compares two objects.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Base_Class is defined with all necessary methods and operators
 * - <b>Test-Goal:</b>
 * 	- Test if gtest can check operator overloading
 * - <b>Test-Steps:</b>
 *  - Create two objects of the class "Base_Class"
 *  - Assign the same value to the private_base_class_var of each object
 *  - CHECK with the "==" operator whether the objects are equal
 *  - Change the value for private_base_class_var for the first object
 *  - CHECK with the "==" operator whether the objects are equal
 * - <b>Expected Result:</b>
 *   - EXPECT_TRUE: PASSED - Objects are equal
 *   - EXPECT_FALSE: PASSED - Objects are not equal
 *  \latexonly \newpage \endlatexonly
 */
TYPED_TEST(TemplateTest, 002P) {
  Base_Class obj1;
  Base_Class obj2;

  obj1.f_base_set(7);
  obj2.f_base_set(7);
  EXPECT_TRUE(obj1 == obj2);
  obj1.f_base_set(3);
  EXPECT_FALSE(obj1 == obj2);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0063
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | TemplateTest.003 |
| :---------- | :--------------- |
| Author      | R. Brandner      |
| Last Change | 29.10.2018       |

 * Tests the overloaded operator "<" of the class Base_Class, \n
 * which compares two objects.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Base_Class is defined with all necessary methods and operators
 * - <b>Test-Goal:</b>
 * 	- Test if gtest can check operator overloading
 * - <b>Test-Steps:</b>
 *  - Create two objects of the class "Base_Class"
 *  - Assign two different values to the private_base_class_var for each object
 *  - CHECK with the "<" operator whether the fist object is smaller than the
second
 *  - Set the private_base_class_var to the same value for each object
 *  - CHECK with the "<" operator whether the fist object is smaller than the
second
 * - <b>Expected Result:</b>
 *   - EXPECT_TRUE: PASSED - Objects are equal
 *   - EXPECT_FALSE: PASSED - Objects are not equal
 *  \latexonly \newpage \endlatexonly
 */
TYPED_TEST(TemplateTest, 003P) {
  Base_Class obj1;
  Base_Class obj2;

  obj1.f_base_set(3);
  obj2.f_base_set(7);
  EXPECT_TRUE(obj1 < obj2);
  obj1.f_base_set(7);
  EXPECT_FALSE(obj1 < obj2);
}

template <typename T> class TypedTestClass : public ::testing::Test {};

using typeList = ::testing::Types<char, int>;

TYPED_TEST_SUITE(TypedTestClass, typeList);

int counter = 0;
int counter1 = 0;

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1209
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TypedTestClass.001 |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 20.07.2021         |
| Review      | OD81HC, 10.08.2021 |

 * Test function TYPED_TEST(TestSuiteName,TestName), \n
 * defines an individual typed test named TestName in the typed test suite
TestSuiteName. The test suite must be defined with TYPED_TEST_SUITE.
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Register the Test-class with TYPED_TEST_SUITE(TypedTestClass,
typeList);
 * - <b>Test-Goal:</b>
 * 	- Test if gtest can create list of test suites corresponding to type
list.
 * - <b>Test-Steps:</b>
 * 		- Expect the Typeparam is correct type.
 * 		- Increate the counter for each given param in typeList.
 * - <b>Expected Result:</b>
 *   - Googletest generates 2 test suite corresponding to given 2 params.
 *   - The 2 following tests run: TypedTestClass/0.001P and
TypedTestClass/1.001P
 *  \latexonly \newpage \endlatexonly
 */

TYPED_TEST(TypedTestClass, 001P) {
  const char *name =
      ::testing::UnitTest::GetInstance()->current_test_info()->name();
  const char *ctestsuite = ::testing::UnitTest::GetInstance()
                               ->current_test_info()
                               ->test_suite_name();
  if (counter == 0) {
    EXPECT_EQ("\"TypedTestClass/0\"", ::testing::PrintToString(ctestsuite));
    EXPECT_EQ("\"001P\"", ::testing::PrintToString(name));
    counter++;
  } else if (counter == 1) {
    EXPECT_EQ("\"TypedTestClass/1\"", ::testing::PrintToString(ctestsuite));
    EXPECT_EQ("\"001P\"", ::testing::PrintToString(name));
    counter++;
  } else {
    counter++;
  }
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1209
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TypedTestClass.002 |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 20.07.2021         |
| Review      | OD81HC, 10.08.2021 |

 * Test function TYPED_TEST(TestSuiteName,TestName), \n
 * Defines an individual typed test named TestName in the typed test suite
TestSuiteName. The test suite must be defined with TYPED_TEST_SUITE.
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Run the test TypedTestClass.001
 * - <b>Test-Goal:</b>
 * 	- Test if gtest can create list of test suites corresponding to type
list.
 * - <b>Test-Steps:</b>
 * 		- Check the the counter value from TypedTestClass.001.
 * - <b>Expected Result:</b>
 *   - The counter = 2;
 *  \latexonly \newpage \endlatexonly
 */

TEST(TypedTestClass, 002P) { EXPECT_EQ(counter, 2); }

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1210
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TypedTestClass.003 |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 20.07.2021         |
| Review      | OD81HC, 10.08.2021 |

 * Test function TYPED_TEST_SUITE(TestFixtureName,Types), \n
 * defines a typed test suite based on the test fixture TestFixtureName. The
test suite name is TestFixtureName.
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Register the Test-class with TYPED_TEST_SUITE(TypedTestClass,
typeList);
 * - <b>Test-Goal:</b>
 * 	- Test if gtest can create list of test suites corresponding to type
list.
 * - <b>Test-Steps:</b>
 * 		- Expect the Typeparam is correct type.
 * 		- Increate the counter1 for each given param in typeList.
 * - <b>Expected Result:</b>
 *   - Googletest generates 2 test suite corresponding to given 2 params.
 *   - Manual check: Make sure the 2 following tests run: TypedTestClass/0.003P
and TypedTestClass/1.003P
 *  \latexonly \newpage \endlatexonly
 */

TYPED_TEST(TypedTestClass, 003P) {
  bool x;
  if (counter1 == 0) {
    x = ::std::is_same<char, TypeParam>::value;
    EXPECT_TRUE(x);
    counter1++;
  } else if (counter1 == 1) {
    x = ::std::is_same<int, TypeParam>::value;
    EXPECT_TRUE(x);
    counter1++;
  } else {
    counter1++;
  }
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1210
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TypedTestClass.004 |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 20.07.2021         |
| Review      | OD81HC, 10.08.2021 |

 * Test function TYPED_TEST_SUITE(TestFixtureName,Types), \n
 * defines a typed test suite based on the test fixture TestFixtureName. The
test suite name is TestFixtureName.
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Run the test TypedTestClass.003
 * - <b>Test-Goal:</b>
 * 	- Test if gtest can create list of test suites corresponding to type
list.
 * - <b>Test-Steps:</b>
 * 		- Expect the counter1 value from TypedTestClass.003.
 * - <b>Expected Result:</b>
 *   - The counter1 = 2.
 *  \latexonly \newpage \endlatexonly
 */

TEST(TypedTestClass, 004P) { EXPECT_EQ(counter1, 2); }
