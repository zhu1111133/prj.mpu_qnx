// Copyright 2008, Google Inc.
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are
// met:
//
//     * Redistributions of source code must retain the above copyright
// notice, this list of conditions and the following disclaimer.
//     * Redistributions in binary form must reproduce the above
// copyright notice, this list of conditions and the following disclaimer
// in the documentation and/or other materials provided with the
// distribution.
//     * Neither the name of Google Inc. nor the names of its
// contributors may be used to endorse or promote products derived from
// this software without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.


// Tests the --gtest_repeat=number flag.

#include <stdlib.h>
#include <iostream>
#include "gtest/gtest.h"
#include "src/gtest-internal-inl.h"

namespace testing {

GTEST_DECLARE_string_(death_test_style);
GTEST_DECLARE_string_(filter);
GTEST_DECLARE_int32_(repeat);

}  // namespace testing

using testing::GTEST_FLAG(death_test_style);
using testing::GTEST_FLAG(filter);
using testing::GTEST_FLAG(repeat);

namespace {
 
// We need this when we are testing Google Test itself and therefore
// cannot use Google Test assertions.
#define GTEST_CHECK_INT_EQ_(expected, actual) \
  do {\
    const int expected_val = (expected);\
    const int actual_val = (actual);\
    if (::testing::internal::IsTrue(expected_val != actual_val)) {\
      ::std::cout << "Value of: " #actual "\n"\
                  << "  Actual: " << actual_val << "\n"\
                  << "Expected: " #expected "\n"\
                  << "Which is: " << expected_val << "\n"\
                  << "\n\n[==========] Overall result\n"\
                  << "[  FAILED  ]\n";\
      ::testing::internal::posix::Abort();\
    }\
  } while (::testing::internal::AlwaysFalse())


// Used for verifying that global environment set-up and tear-down are
// inside the --gtest_repeat loop.

int g_environment_set_up_count = 0;
int g_environment_tear_down_count = 0;


class MyEnvironment : public testing::Environment {
 public:
  MyEnvironment() {}
  void SetUp() override { g_environment_set_up_count++; }
  void TearDown() override { g_environment_tear_down_count++; }
};

// A test that should fail.

int g_should_fail_count = 0;

TEST(FooTest, ShouldFail) {
  g_should_fail_count++;
  EXPECT_EQ(0, 1) << "Expected failure.";
}

// A test that should pass.

int g_should_pass_count = 0;

TEST(FooTest, ShouldPass) {
  g_should_pass_count++;
}

int g_death_test_count = 0;

TEST(BarDeathTest, DeathTest) {
  g_death_test_count++;

  GTEST_FLAG(death_test_style) = "threadsafe";
  EXPECT_DEATH_IF_SUPPORTED(::testing::internal::posix::Abort(), "");

  GTEST_FLAG(death_test_style) = "fast";
  EXPECT_DEATH_IF_SUPPORTED(::testing::internal::posix::Abort(), "");
}

int g_param_test_count = 0;

const int kNumberOfParamTests = 10;

class MyParamTest : public testing::TestWithParam<int> {};

TEST_P(MyParamTest, ShouldPass) {
  GTEST_CHECK_INT_EQ_(g_param_test_count % kNumberOfParamTests, GetParam());
  g_param_test_count++;
}
INSTANTIATE_TEST_SUITE_P(MyParamSequence,
                         MyParamTest,
                         testing::Range(0, kNumberOfParamTests));

// Resets the count for each test.
void ResetCounts() {
  g_environment_set_up_count = 0;
  g_environment_tear_down_count = 0;
  g_should_fail_count = 0;
  g_should_pass_count = 0;
  g_death_test_count = 0;
  g_param_test_count = 0;
}

// Checks that the count for each test is expected.
void CheckCounts(int expected) {
  GTEST_CHECK_INT_EQ_(expected, g_environment_set_up_count);
  GTEST_CHECK_INT_EQ_(expected, g_environment_tear_down_count);
  GTEST_CHECK_INT_EQ_(expected, g_should_fail_count);
  GTEST_CHECK_INT_EQ_(expected, g_should_pass_count);
  GTEST_CHECK_INT_EQ_(expected, g_death_test_count);
  GTEST_CHECK_INT_EQ_(expected * kNumberOfParamTests, g_param_test_count);
}

/** @brief
 *
 * \Author DOL9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0111
 * \Reviewer OD81HC
 * \Origin Bosch
 * \hideinitializer

| Testobject  | TestRepeatUnspecifiedP    |
| :---------- | :-------------------------|
| Author      | DOL9HC                    |
| Last Change | 07.12.2021                |
| Review      | OD81HC, 13.12.2021        |

 * Test for the API function "myTestExecutable.exe --gtest_repeat=N":
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Push '--gtest_flag' to GTEST_FLAG() function with no additional argument.
 * - <b>Test-Goal:</b>
 * 	- Check if the --gtest_flag with no additional argument leads to malfunction.
 * - <b>Test-Steps:</b>
 * 	- The function runs the ResetCounts() function which reset the counter of the test case.
 *  - The function checks if all the test run.
 *  - The function compares the test value of the test counter with the pre-defined expectation number of the test.
 * - <b>Expected Result:</b>
 *  - PASS.
 *  - Manual check: make sure the TestRepeatUnspecifiedP is runnable.
 *
 *  \latexonly \newpage \endlatexonly
 */
void TestRepeatUnspecifiedP() {
  ResetCounts();
  GTEST_CHECK_INT_EQ_(1, RUN_ALL_TESTS());
  CheckCounts(1);
}

/** @brief
 *
 * \Author DOL9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0111
 * \Reviewer OD81HC
 * \Origin Bosch
 * \hideinitializer

| Testobject  | TestRepeatP                |
| :---------- | :------------------------- |
| Author      | DOL9HC                     |
| Last Change | 07.12.2021                 |
| Review      | OD81HC, 13.12.2021         |

 * Test for the API function "myTestExecutable.exe --gtest_repeat=N":
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Push '--gtest_flag=number' with 'number' is an integer to GTEST_FLAG() function.
 * - <b>Test-Goal:</b>
 * 	- Push only the --gtest_repeat flag in the command line and with specifying the number of repeat times.
 * - <b>Test-Steps:</b>
 * 	- The function runs the ResetCounts() function which reset the counter of the tests.
 *  - The function checks if all the tests run.
 *  - The function compares the value of the test counter with the pre-defined number.
 * - <b>Expected Result:</b>
 *  - PASS.
 *  - Manual check: make sure the TestRepeatP is run.
 *
 *  \latexonly \newpage \endlatexonly
 */
void TestRepeatP(int repeat) {
  GTEST_FLAG(repeat) = repeat;

  ResetCounts();
  GTEST_CHECK_INT_EQ_(repeat > 0 ? 1 : 0, RUN_ALL_TESTS());
  CheckCounts(repeat);
}

/** @brief
 *
 * \Author DOL9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0111
 * \Reviewer OD81HC
 * \Origin Bosch
 * \hideinitializer

| Testobject  | TestRepeatWithEmptyFilterP    |
| :---------- | :-----------------------------|
| Author      | DOL9HC                        |
| Last Change | 07.12.2021                    |
| Review      | OD81HC, 13.12.2021            |

 * Test for the API function "myTestExecutable.exe --gtest_repeat=N":
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Check if all the tests repeat with correct value when combine with --gtest_filter=''.
 * - <b>Test-Steps:</b>
 * 	- The function runs the ResetCounts() function which reset the counter of the test case.
 *  - The function checks if all the tests run.
 *  - The function compares the test value of the test counter with the pre-defined expectation number of the test.
 * - <b>Expected Result:</b>
 *  - PASS.
 *  - Manual check: make sure the TestRepeatWithEmptyFilterP is runnable.
 *
 *  \latexonly \newpage \endlatexonly
 */
void TestRepeatWithEmptyFilterP(int repeat) {
  GTEST_FLAG(repeat) = repeat;
  GTEST_FLAG(filter) = "None";

  ResetCounts();
  GTEST_CHECK_INT_EQ_(0, RUN_ALL_TESTS());
  CheckCounts(0);
}

/** @brief
 *
 * \Author DOL9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0111
 * \Reviewer OD81HC
 * \Origin Bosch
 * \hideinitializer

| Testobject  | TestRepeatWithFilterForSuccessfulTestsP    |
| :---------- | :------------------------------------------|
| Author      | DOL9HC                                     |
| Last Change | 07.12.2021                                 |
| Review      | OD81HC, 13.12.2021                         |

 * Test for the API function "myTestExecutable.exe --gtest_repeat=N":
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Push '--gtest_flag=number --gtest_filter='*-*ShouldFail' '  with 'number' is an integer to GTEST_FLAG() function.
 * - <b>Test-Goal:</b>
 * 	- Check if all the test repeats with the correct value when combine with --gtest_filter='*-*ShouldFail' which eliminate all the failed test.
 * - <b>Test-Steps:</b>
 * 	- The function runs the ResetCounts() function which reset the counter of the test case.
 *  - The function checks if all the tests run.
 *  - The function compares the number of the failed test, passed tests, death tests, and test param to the number of tests in a global variable.
 * - <b>Expected Result:</b>
 *  - PASS.
 *  - Manual check: make sure the TestRepeatWithFilterForSuccessfulTestsP is runnable.
 *
 *  \latexonly \newpage \endlatexonly
 */
void TestRepeatWithFilterForSuccessfulTestsP(int repeat) {
  GTEST_FLAG(repeat) = repeat;
  GTEST_FLAG(filter) = "*-*ShouldFail";

  ResetCounts();
  GTEST_CHECK_INT_EQ_(0, RUN_ALL_TESTS());
  GTEST_CHECK_INT_EQ_(repeat, g_environment_set_up_count);
  GTEST_CHECK_INT_EQ_(repeat, g_environment_tear_down_count);
  GTEST_CHECK_INT_EQ_(0, g_should_fail_count);
  GTEST_CHECK_INT_EQ_(repeat, g_should_pass_count);
  GTEST_CHECK_INT_EQ_(repeat, g_death_test_count);
  GTEST_CHECK_INT_EQ_(repeat * kNumberOfParamTests, g_param_test_count);
}

/** @brief
 *
 * \Author DOL9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_0111
 * \Reviewer OD81HC
 * \Origin Bosch
 * \hideinitializer

| Testobject  | TestRepeatWithFilterForFailedTestsP        |
| :---------- | :------------------------------------------|
| Author      | DOL9HC                                     |
| Last Change | 07.12.2021                                 |
| Review      | OD81HC, 13.12.2021                         |

 * Test for the API function "myTestExecutable.exe --gtest_repeat=N":
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Push '--gtest_flag=number --gtest_filter='*ShouldFail' '  with 'number' is an integer to GTEST_FLAG() function.
 * - <b>Test-Goal:</b>
 * 	- Check if all the test repeats with the correct value when combine with --gtest_filter='*-*ShouldFail' which only runs the failed test.
 * - <b>Test-Steps:</b>
 * 	- The function runs the ResetCounts() function which reset the counter of the test case.
 *  - The function checks if all the tests run.
 *  - The function compares the number of the failed test, passed tests, death tests, and test param to the number of tests in a global variable.
 * - <b>Expected Result:</b>
 *  - PASS.
 *  - Manual check: make sure the TestRepeatWithFilterForFailedTestsP is runnable.
 *
 *  \latexonly \newpage \endlatexonly
 */
void TestRepeatWithFilterForFailedTestsP(int repeat) {
  GTEST_FLAG(repeat) = repeat;
  GTEST_FLAG(filter) = "*ShouldFail";

  ResetCounts();
  GTEST_CHECK_INT_EQ_(1, RUN_ALL_TESTS());
  GTEST_CHECK_INT_EQ_(repeat, g_environment_set_up_count);
  GTEST_CHECK_INT_EQ_(repeat, g_environment_tear_down_count);
  GTEST_CHECK_INT_EQ_(repeat, g_should_fail_count);
  GTEST_CHECK_INT_EQ_(0, g_should_pass_count);
  GTEST_CHECK_INT_EQ_(0, g_death_test_count);
  GTEST_CHECK_INT_EQ_(0, g_param_test_count);
}

}  // namespace

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  testing::AddGlobalTestEnvironment(new MyEnvironment);

  TestRepeatUnspecifiedP();
  TestRepeatP(0);
  TestRepeatP(1);
  TestRepeatP(5);

  TestRepeatWithEmptyFilterP(1);
  TestRepeatWithEmptyFilterP(3);

  TestRepeatWithFilterForSuccessfulTestsP(3);

  TestRepeatWithFilterForFailedTestsP(4);

  // It would be nice to verify that the tests indeed loop forever
  // when GTEST_FLAG(repeat) is negative, but this test will be quite
  // complicated to write.  Since this flag is for interactive
  // debugging only and doesn't affect the normal test result, such a
  // test would be an overkill.

  printf("\n\n[==========] Overall result\n[  PASSED  ]\n");
  return 0;
}
