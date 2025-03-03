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
/** @file gtest_validation_tests.cpp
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

#include "api_tests.hpp"

//\cond
#if GTEST_HAS_EXCEPTIONS
//\endcond

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_0080
 * \Reviewer JNI
 *
 * \hideinitializer

| Testobject  | ExpectAnyThrow.001 |
| :---------- | :----------------- |
| Author      | R. Brandner        |
| Last Change | 17.08.2018         |
| Review      | JNI, 28.08.18      |

 * Tests the function "EXPECT_ANY_THROW()", \n
 * which return "TRUE", if function "statement" throws an exception of any type
and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - Run test ExpectAnyThrow.001
 * - <b>Test-Goal:</b>
 *      - Verify the function of the API is correct: pass when exception is
thrown, fail if not or caught.
 * - <b>Test-Steps:</b>
 *      - Call a function to throw an exception.
 *      - Call a function without an exception being thrown
 *      - Call a function to throw an exception which is being caught.
 * - <b>Expected Result:</b>
 *  - Passed: exception is thrown.
 *  - Failed: no exception is thrown.
 *  - Failed: exception is caught.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectAnyThrow, 001F) {
  TP_counter = 0;
  EXPECT_ANY_THROW(TFct_Throw_Exception(5, 4)); // PASSED: exception is thrown
  TP_counter++;
  EXPECT_ANY_THROW(
      TFct_Throw_Exception(3, 4)); // FAILED: no exception is thrown
  TP_counter++;
  EXPECT_ANY_THROW(TFct_Throw_Exception(5, 4)); // FAILED: exception is caught
  TP_counter++;
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0080
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | ExpectAnyThrow.002 |
| :---------- | :----------------- |
| Author      | D. Stolp           |
| Last Change | 20.08.2018         |
| Review      | RBR, 28.08.18      |

 * Tests the function "EXPECT_PRED_FORMAT1(pred_format1, val1)", \n
 * which verifies pred_format1(val1). It returns true if the predicate
pred_format1(val1) returns true when applied to the given arguments, and fails
otherwise with only a warning issued.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectAnyThrow.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT	fail will not
abort Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of EXPECT_ANY_THROW from
ExpectAnyThrow.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 3
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectAnyThrow, 002P) {
  EXPECT_EQ(TP_counter, 3); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_0032
 * \Reviewer JNI
 *
 * \hideinitializer

| Testobject  | AssertAnyThrow.001 |
| :---------- | :----------------- |
| Author      | D. Stolp           |
| Last Change | 17.08.2018         |
| Review      | JNI, 28.08.18      |

 * Tests the function "ASSERT_ANY_THROW()", \n
 * which return "TRUE", if function "statement" throws an exception of any type
and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None.
 * - <b>Test-Goal:</b>
 *      - Verify the function of the API is correct: pass when exception is
thrown, fail if not or caught.
 * - <b>Test-Steps:</b>
 *      - Call a function to throw an exception.
 *      - Call a function without an exception being thrown
 *      - Call a function to throw an exception which is being caught.
 * - <b>Expected Result:</b>
 *  - Passed: exception is thrown.
 *  - Failed: no exception is thrown.
 *  - Failed: exception is caught., test case aborts
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertAnyThrow, 001F) {
  TP_counter = 0;
  ASSERT_ANY_THROW(TFct_Throw_Exception(5, 4)); // PASSED: exception is thrown
  TP_counter++;
  ASSERT_ANY_THROW(TFct_Throw_Exception(
      3, 4)); // FAILED: no exception is thrown, test case aborts
  TP_counter++;
  ASSERT_ANY_THROW(TFct_Throw_Exception(5, 4)); // FAILED: exception is caught
  TP_counter++;
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0032
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | AssertAnyThrow.002 |
| :---------- | :----------------- |
| Author      | D. Stolp           |
| Last Change | 20.08.2018         |
| Review      | RBR, 28.08.18      |

 * Tests the function "ASSSERT_ANY_THROW(fct)", \n
 * which return "TRUE", if function "statement" throws an exception of any type
and "FAILED" if not.
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test AssertAnyThrow.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT	fail will abort
Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was not increased after fail of ASSERT_ANY_THROW from
AssertAnyThrow.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 1
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertAnyThrow, 002P) {
  EXPECT_EQ(TP_counter, 1); // Check belongs to prev. test case.
                            // Test result PASSED
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_0081
 * \Reviewer JNI
 *
 * \hideinitializer

| Testobject  | ExpectNoThrow.001 |
| :---------- | :---------------- |
| Author      | R. Brandner       |
| Last Change | 17.08.2018        |
| Review      | JNI, 28.08.18     |

 * Tests the function "EXPECT_NO_THROW()", \n
 * which return "TRUE", if function "statement" doesn't throw an exception of
any type and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - Run test ExpectNoThrow.001
 * - <b>Test-Goal:</b>
 *      - Verify the function of the API is correct: pass when exception is
thrown, fail if not or caught.
 * - <b>Test-Steps:</b>
 *      - Call a function without an exception being thrown
 *      - Call a function to throw an exception.
 * - <b>Expected Result:</b>
 *  - Passed: no exception is thrown.
 *  - Failed: exception is thrown.
 *
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectNoThrow, 001F) {
  TP_counter = 0;
  EXPECT_NO_THROW(TFct_Throw_Exception(3, 4)); // PASSED: no exception is thrown
  TP_counter++;
  EXPECT_NO_THROW(TFct_Throw_Exception(4, 3)); // FAILED: exception is thrown
  TP_counter++;
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0081
 * \Reviewer JNI
 *
 * \hideinitializer

| Testobject  | ExpectNoThrow.002 |
| :---------- | :---------------- |
| Author      | R. Brandner       |
| Last Change | 17.08.2018        |
| Review      | JNI, 28.08.18     |

 * Tests the function "EXPECT_NO_THROW()", \n
 * which return "TRUE", if function "statement" doesn't throw an exception of
any type and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *   -<b>Test-Preconditions:</b>
 * 	- Run test ExpectNoThrow.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT	fail will not
abort Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_NO_THROW from
ExpectNoThrow.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 2
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectNoThrow, 002P) { EXPECT_EQ(TP_counter, 2); }

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_0033
 * \Reviewer JNI
 *
 * \hideinitializer

| Testobject  | AssertNoThrow.001 |
| :---------- | :---------------- |
| Author      | R. Brandner       |
| Last Change | 17.08.2018        |
| Review      | JNI, 28.08.18     |

 * Tests the function "ASSERT_NO_THROW()", \n
 * which return "TRUE", if function "statement" doesn't throw an exception of
any type and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - Run test AssertNoThrow.001
 * - <b>Test-Goal:</b>
 *      - Verify the function of the API is correct: pass when exception is
thrown, fail if not or caught.
 * - <b>Test-Steps:</b>
 *      - Call a function without an exception being thrown
 *      - Call a function to throw an exception.
 * - <b>Expected Result:</b>
 *  - Passed: no exception is thrown.
 *  - Failed: exception is thrown.
 *
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertNoThrow, 001F) {
  TP_counter = 0;
  ASSERT_NO_THROW(TFct_Throw_Exception(3, 4)); // PASSED: no exception is thrown
  TP_counter++;
  ASSERT_NO_THROW(TFct_Throw_Exception(4, 3)); // FAILED: exception is thrown
  TP_counter++;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0033
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | AssertNoThrow.003  |
| :---------- | :----------------- |
| Author      | Ho Tuan Linh       |
| Last Change | 16.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Tests the function "ASSERT_NO_THROW()", \n
 * which return "TRUE", if function "statement" doesn't throw an exception of
any type and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None
 * - <b>Test-Goal:</b>
 *      - Verify the function of the API is correct: pass when exception is
thrown, fail if not or caught.
 * - <b>Test-Steps:</b>
 *      - Call a function without an exception being thrown
 * 		- Test function for ThrowNothing(), ThrowAnInteger(),
ThrowRunTimeError().
 * - <b>Expected Result:</b>
 *  - Passed for the first test case. Failed test case is caught by
EXPECT_FATAL_FAILURE.
 *
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertNoThrow, 003P) {
  ASSERT_NO_THROW(ThrowNothing()); // Test result PASSED
  EXPECT_FATAL_FAILURE(ASSERT_NO_THROW(ThrowAnInteger()),
                       "Expected: ThrowAnInteger() doesn't throw an exception."
                       "\n  Actual: it throws."); // Test result PASSED
  EXPECT_FATAL_FAILURE(
      ASSERT_NO_THROW(ThrowRuntimeError("A description")),
      "Expected: ThrowRuntimeError(\"A description\") "
      "doesn't throw an exception.\n  "
      "Actual: it throws " ERROR_DESC " "
      "with description \"A description\"."); // Test result PASSED
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0033
 * \Reviewer JNI
 *
 * \hideinitializer

| Testobject  | ExpectNoThrow.002 |
| :---------- | :---------------- |
| Author      | R. Brandner       |
| Last Change | 17.08.2018        |
| Review      | JNI, 28.08.18     |

 * Tests the function "EXPECT_NO_THROW()", \n
 * which return "TRUE", if function "statement" doesn't throw an exception of
any type and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *   -<b>Test-Preconditions:</b>
 * 	- Run test AssertNoThrow.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will  abort
Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of ASSERT_NO_THROW from
AssertNoThrow.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 1
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertNoThrow, 002P) { ASSERT_EQ(TP_counter, 1); }

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_0078 \Req SysRS_0133
 * \Reviewer JNI
 *
 * \hideinitializer

| Testobject  | ExpectThrow.001 |
| :---------- | :-------------- |
| Author      | R. Brandner     |
| Last Change | 17.08.2018      |
| Review      | JNI, 28.08.18   |

 * Tests the function "EXPECT_THROW()", \n
 * which return "TRUE", if function "statement" throws an exception of the given
type and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None
 * - <b>Test-Goal:</b>
 *      - Verify the function of the API is correct: pass when exception is
thrown, fail if not or caught.
 * - <b>Test-Steps:</b>
 *      - Call a function which throws an exception of given type and check for
this type.
 *      - Call a function which throws an exception of given type and check for
another type.
 * - <b>Expected Result:</b>
 *  - Passed: exception of expected type is thrown.
 *  - Failed: exception of not excepted type is thrown.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectThrow, 001F) {
  TP_counter = 0;
  EXPECT_THROW(TFct_Throw_Exception(5, 4),
               int); // PASSED: Throw an exception of expected type
  TP_counter++;
  EXPECT_THROW(
      TFct_Throw_Exception(5, 4),
      std::runtime_error); // FAILED: Throw an exception of another type
  TP_counter++;
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0078 \Req SysRS_0133
 * \Reviewer JNI
 *
 * \hideinitializer

| Testobject  | ExpectThrow.002 |
| :---------- | :-------------- |
| Author      | D. Stolp        |
| Last Change | 17.08.2018      |
| Review      | JNI, 28.08.18   |

 * Tests the function "EXPECT_THROW()", \n
 * which return "TRUE", if function "statement" doesn't throw an exception of
any type and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test ExpectThrow.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT	fail will not
abort Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of EXPECT_THROW from
ExpectThrow.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 2
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectThrow, 002P) { EXPECT_EQ(TP_counter, 2); }

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_0031
 * \Reviewer NUD4HC
 *
 * \hideinitializer

| Testobject  | AssertThrow.001  |
| :---------- | :--------------- |
| Author      | D. Stolp         |
| Last Change | 17.08.2018       |
| Review      | NUD4HC, 13.07.21 |

 * Tests the function "ASSERT_THROW()", \n
 * which return "TRUE", if function "statement" throws an exception of the given
type and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None.
 * - <b>Test-Goal:</b>
 *      - Verify the function of the API is correct: pass when exception is
thrown, fail if not or caught.
 * - <b>Test-Steps:</b>
 *      - Call a function which throws an exception of given type and check for
this type.
 *      - Call a function which throws an exception of given type and check for
another type.
 * - <b>Expected Result:</b>
 *  - Passed: exception of expected type is thrown.
 *  - Failed: exception of not excepted type is thrown, test case aborts.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertThrow, 001F) {
  TP_counter = 0;
  ASSERT_THROW(TFct_Throw_Exception(5, 4),
               int); // PASSED: Throw an exception of expected type
  TP_counter++;
  ASSERT_THROW(
      TFct_Throw_Exception(5, 4),
      std::runtime_error); // FAILED: Throw an exception of another type
  TP_counter++;
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0031
 * \Reviewer NUD4HC
 *
 * \hideinitializer

| Testobject  | AssertThrow.002  |
| :---------- | :--------------- |
| Author      | D. Stolp         |
| Last Change | 17.08.2018       |
| Review      | NUD4HC, 13.07.21 |

 * Tests the function "ASSERT_THROW()", \n
 * which return "TRUE", if function "statement" doesn't throw an exception of
any type and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *   -<b>Test-Preconditions:</b>
 * 	- Run test AssertThrow.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT	fail will not
abort Test Case.
 * - <b>Test-Steps:</b>
 * 	- Test TP_counter was increased after fail of ASSERT_THROW from
AssertThrow.001.
 * - <b>Expected Result:</b>
 *  - TP_counter value is 1
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertThrow, 002P) { EXPECT_EQ(TP_counter, 1); }

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_0031
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | AssertionTest.AssertThrow |
| :---------- | :------------------------ |
| Author      | Nguyen Hoang Duy          |
| Last Change | 13.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Tests the function "ASSERT_THROW()", \n
 * which return "TRUE", if function "statement" throws an exception of the given
type and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None.
 * - <b>Test-Goal:</b>
 *      - Verify the function of the API is correct: pass when exception is
thrown, fail if not or caught.
 * - <b>Test-Steps:</b>
 *      - Call a function which throws an exception of String type.
 *      - Call a function which throws an exception of RunTime Error.
 *      - Call a function which throws nothing.
 * - <b>Expected Result:</b>
 *  - Passed: exception of expected type is thrown.
 *  - Failed: exception of not excepted type is thrown, caught by
EXPECT_FATAL_FAILURE or abort the fail test case.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(AssertionTest, AssertThrowF) {
  ASSERT_THROW(ThrowAString(), const char *);
  EXPECT_FATAL_FAILURE(
      ASSERT_THROW(ThrowNothing(), bool),
      "Expected: ThrowNothing() throws an exception of type bool.\n"
      "  Actual: it throws nothing.");
  ASSERT_THROW(ThrowRuntimeError("A description"), std::logic_error);
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0078
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectTest.ExpectThrow |
| :---------- | :--------------------- |
| Author      | OD81HC                 |
| Last Change | 19.07.2021             |
| Review      | HTR1HC, 10.08.2021     |

 * Tests the function "EXPECT_THROW()", \n
 * which return "TRUE", if function "statement" throws an exception of any type
and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None.
 * - <b>Test-Goal:</b>
 *      - Verify the function of the API is correct: pass on when exception is
thrown, fail otherwise.
 * - <b>Test-Steps:</b>
 *      - Call a function with an exception being thrown.
 * - <b>Expected Result:</b>
 *  - Passed: exception is thrown.
 *
 *  \latexonly \newpage \endlatexonly
 */

// Tests EXPECT_THROW.
TEST(ExpectTest, ExpectThrowP) {
  EXPECT_THROW(ThrowAnInteger(), int);
  EXPECT_NONFATAL_FAILURE(EXPECT_THROW(ThrowAnInteger(), bool),
                          "Expected: ThrowAnInteger() throws an exception of "
                          "type bool.\n  Actual: it throws a different type.");
  EXPECT_NONFATAL_FAILURE(
      EXPECT_THROW(ThrowNothing(), bool),
      "Expected: ThrowNothing() throws an exception of type bool.\n"
      "  Actual: it throws nothing.");
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0081
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ExpectNoThrow.001  |
| :---------- | :----------------- |
| Author      | OD81HC             |
| Last Change | 16.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Tests the function "EXPECT_NO_THROW()", \n
 * which return "TRUE", if function "statement" doesn't throw an exception of
any type and "FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None.
 * - <b>Test-Goal:</b>
 *      - Verify the function of the API is correct: pass on when exception is
not thrown, fail otherwise.
 * - <b>Test-Steps:</b>
 *      - Call a function without an exception being thrown.
 * - <b>Expected Result:</b>
 *  - Passed: no exception is thrown.
 *
 *  \latexonly \newpage \endlatexonly
 */

// Tests EXPECT_NO_THROW.
TEST(ExpectNoThrow, 001P) {
  EXPECT_NO_THROW(ThrowNothing());
  EXPECT_NONFATAL_FAILURE(EXPECT_NO_THROW(ThrowAnInteger()),
                          "Expected: ThrowAnInteger() doesn't throw an "
                          "exception.\n  Actual: it throws.");
}

//\cond
#endif // GTEST_HAS_EXCEPTIONS
//\endcond
