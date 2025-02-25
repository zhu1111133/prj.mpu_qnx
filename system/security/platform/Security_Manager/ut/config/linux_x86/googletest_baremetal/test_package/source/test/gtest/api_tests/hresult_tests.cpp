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
#if GTEST_OS_WINDOWS
#include "src/gtest-internal-inl.h"
//\endcond

static HRESULT UnexpectedHRESULTFailure() { return E_UNEXPECTED; }

static HRESULT OkHRESULTSuccess() { return S_OK; }

static HRESULT FalseHRESULTSuccess() { return S_FALSE; }
/** @brief
 *
 * \Author HOL7HC
 * \Status doing
 * \Req __________pass
 * \Req SysRS_1221
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | HRESULTAssertionTest.AssertHRESULTSucceeded |
| :---------- | :------------------------------------------ |
| Author      | Ho Tuan Linh                                |
| Last Change | 19.07.2021                                  |
| Review      | HTR1HC, 10.08.2021                          |

 * Tests the function "ASSERT_HRESULT_SUCCEEDED(expression)", \n
 * which verifies ASSERT_HRESULT_SUCCEEDED(expression).The generated output
contains the human-readable error message associated with the `HRESULT` code
returned by `expression`.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct:
ASSERT_HRESULT_SUCCEEDED(expression)
 *  - When expression unexpectedly success, Google Test prints the expected
result and the actual result
 *    with both a human-readable string representation of the error,
 *    if available, as well as the hex result code.
 * - <b>Test-Steps:</b>
 * 	- Verify with some HRESULT such as E_UNEXPECTED, S_FALSE, S_OK
 * 	- If failed, generate fatal failures and abort the current function.
 * - <b>Expected Result:</b>
 * 	- PASSED.
 *  - Passed for first 2 test. Failed test case is caught by
EXPECT_FATAL_FAILURE.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(HRESULTAssertionTest, AssertHRESULTSucceededP) {
  ASSERT_HRESULT_SUCCEEDED(S_OK);
  ASSERT_HRESULT_SUCCEEDED(S_FALSE);

  EXPECT_FATAL_FAILURE(ASSERT_HRESULT_SUCCEEDED(UnexpectedHRESULTFailure()),
                       "Expected: (UnexpectedHRESULTFailure()) succeeds.\n"
                       "  Actual: 0x8000FFFF");
}

/** @brief
 *
 * \Author NUD4HC
 * \Status doing
 * \Req __________pass
 * \Req SysRS_1201
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | HRESULTAssertionTest.ExpectHRESULTFailed |
| :---------- | :--------------------------------------- |
| Author      | Nguyen Hoang Duy                         |
| Last Change | 09.07.2021                               |
| Review      | HTR1HC, 10.08.2021                       |

 * Tests the function "EXPECT_HRESULT_FAILED(expression)", \n
 * which verifies EXPECT_HRESULT_FAILED(expression).The generated output
contains the human-readable error message associated with the `HRESULT` code
returned by `expression`.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct:
EXPECT_HRESULT_FAILED(expression)
 * - <b>Test-Steps:</b>
 * 	- Verify with some HRESULT like: E_UNEXPECTED, S_FALSE, S_OK
 * - <b>Expected Result:</b>
 *  - Passed for the all Test.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(HRESULTAssertionTest, ExpectHRESULTFailedP) {
  EXPECT_HRESULT_FAILED(E_UNEXPECTED);

  EXPECT_NONFATAL_FAILURE(EXPECT_HRESULT_FAILED(OkHRESULTSuccess()),
                          "Expected: (OkHRESULTSuccess()) fails.\n"
                          "  Actual: 0x0");
  EXPECT_NONFATAL_FAILURE(EXPECT_HRESULT_FAILED(FalseHRESULTSuccess()),
                          "Expected: (FalseHRESULTSuccess()) fails.\n"
                          "  Actual: 0x1");
}

/** @brief
 *
 * \Author NUD4HC
 * \Status doing
 * \Req __________pass
 * \Req SysRS_1202
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | HRESULTAssertionTest.ExpectHRESULTSucceeded |
| :---------- | :------------------------------------------ |
| Author      | Nguyen Hoang Duy                            |
| Last Change | 09.07.2021                                  |
| Review      | HTR1HC, 10.08.2021                          |

 * Tests the function "EXPECT_HRESULT_SUCCEEDED(expression)", \n
 * which verifies EXPECT_HRESULT_SUCCEEDED(expression).The generated output
contains the human-readable error message associated with the `HRESULT` code
returned by `expression`.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct:
EXPECT_HRESULT_SUCCEEDED(expression)
 * - <b>Test-Steps:</b>
 * 	- Verify with some HRESULT such as E_UNEXPECTED, S_FALSE, S_OK
 * - <b>Expected Result:</b>
 *  - Passed for the all Test.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(HRESULTAssertionTest, ExpectHRESULTSucceededP) {
  EXPECT_HRESULT_SUCCEEDED(S_OK);
  EXPECT_HRESULT_SUCCEEDED(S_FALSE);

  EXPECT_NONFATAL_FAILURE(EXPECT_HRESULT_SUCCEEDED(UnexpectedHRESULTFailure()),
                          "Expected: (UnexpectedHRESULTFailure()) succeeds.\n"
                          "  Actual: 0x8000FFFF");
}

//\cond
#endif // GTEST_OS_WINDOWS
//\endcond
