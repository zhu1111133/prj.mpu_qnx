// Copyright 2005, Google Inc.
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

//
// Tests for death tests.
#include "gtest/gtest.h"
#include "gtest/internal/gtest-filepath.h"
#include <iostream>
#include <stdio.h>
#include <sys/types.h>
using testing::internal::AlwaysTrue;

#if GTEST_HAS_DEATH_TEST

# if GTEST_OS_LINUX
#  include <sys/time.h>
# endif  // GTEST_OS_LINUX

# include "gtest/gtest-spi.h"
# include "src/gtest-internal-inl.h"

namespace posix = ::testing::internal::posix;

using testing::Message;
using testing::internal::DeathTest;
using testing::internal::DeathTestFactory;
using testing::internal::FilePath;
using testing::internal::GetUnitTestImpl;
using testing::internal::InDeathTestChild;

namespace {

void DieWithMessage(const ::std::string& message) {
  fprintf(stderr, "%s", message.c_str());
  fflush(stderr);  // Make sure the text is printed before the process exits.

  // We call _exit() instead of exit(), as the former is a direct
  // system call and thus safer in the presence of threads.  exit()
  // will invoke user-defined exit-hooks, which may do dangerous
  // things that conflict with death tests.
  //
  // Some compilers can recognize that _exit() never returns and issue the
  // 'unreachable code' warning for code following this function, unless
  // fooled by a fake condition.
  if (AlwaysTrue())
    _exit(1);
}

void DieInside(const ::std::string& function) {
  DieWithMessage("death inside " + function + "().");
}

// Tests that death tests work.

class TestForDeathTestStyle : public testing::Test {
 protected:
  TestForDeathTestStyle() : original_dir_(FilePath::GetCurrentDir()) {}

  ~TestForDeathTestStyle() override { posix::ChDir(original_dir_.c_str()); }

  // A static member function that's expected to die.
  static void StaticMemberFunction() { DieInside("StaticMemberFunction"); }

  // A method of the test fixture that may die.
  void MemberFunction() {
    if (should_die_)
      DieInside("MemberFunction");
  }

  // True if and only if MemberFunction() should die.
  bool should_die_;
  const FilePath original_dir_;
};

// A class with a member function that may die.
class MayDie {
 public:
  explicit MayDie(bool should_die) : should_die_(should_die) {}

  // A member function that may die.
  void MemberFunction() const {
    if (should_die_)
      DieInside("MayDie::MemberFunction");
  }

 private:
  // True if and only if MemberFunction() should die.
  bool should_die_;
};

/** @brief
 *
 * \Author RTR9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer NYD6HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.StaticMemberFunctionFastStyleP |
| :---------- | :--------------------------------------------------- |
| Author      | RTR9HC                                               |
| Last Change | 13.04.2022                                           |
| Review      | NYD6HC, 26.04.22                                     |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Tests that a static member function can be used in a "fast" style death test.
 * - <b>Test-Steps:</b>
 * 	- Setting the flag gtest_death_test_style to fast style.
 *  - Call the SUT and expect it death.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(TestForDeathTestStyle, StaticMemberFunctionFastStyleP) {
  testing::GTEST_FLAG(death_test_style) = "fast";
  ASSERT_DEATH(StaticMemberFunction(), "death.*StaticMember");
}

/** @brief
 *
 * \Author RTR9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer NYD6HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.MemberFunctionFastStyleP |
| :---------- | :--------------------------------------------- |
| Author      | RTR9HC                                         |
| Last Change | 13.04.2022                                     |
| Review      | NYD6HC, 26.04.22                               |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Tests that a method of the test fixture can be used in a "fast" style death test.
 * - <b>Test-Steps:</b>
 * 	- Setting the flag gtest_death_test_style to fast style.
 *  - Call the SUT and expect it death.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(TestForDeathTestStyle, MemberFunctionFastStyleP) {
  testing::GTEST_FLAG(death_test_style) = "fast";
  should_die_ = true;
  EXPECT_DEATH(MemberFunction(), "inside.*MemberFunction");
}

void ChangeToRootDir() { posix::ChDir(GTEST_PATH_SEP_); }

/** @brief
 *
 * \Author RTR9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer NYD6HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.FastDeathTestInChangedDirP |
| :---------- | :----------------------------------------------- |
| Author      | RTR9HC                                           |
| Last Change | 13.04.2022                                       |
| Review      | NYD6HC, 26.04.22                                 |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Tests that death tests work even if the current directory has been changed.
 * - <b>Test-Steps:</b>
 * 	- Setting the flag gtest_death_test_style to fast style.
 *  - Call function ChangeToRootDir() and expect it death.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(TestForDeathTestStyle, FastDeathTestInChangedDirP) {
  testing::GTEST_FLAG(death_test_style) = "fast";

  ChangeToRootDir();
  EXPECT_EXIT(_exit(1), testing::ExitedWithCode(1), "");

  ChangeToRootDir();
  ASSERT_DEATH(_exit(1), "");
}

/** @brief
 *
 * \Author RTR9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer NYD6HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.StaticMemberFunctionThreadsafeStyleP |
| :---------- | :--------------------------------------------------------- |
| Author      | RTR9HC                                                     |
| Last Change | 13.04.2022                                                 |
| Review      | NYD6HC, 26.04.22                                           |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Tests that a static member function can be used in a "threadsafe" style death test.
 * - <b>Test-Steps:</b>
 * 	- Setting the flag gtest_death_test_style to threadsafe style.
 *  - Call the SUT and expect it death.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(TestForDeathTestStyle, StaticMemberFunctionThreadsafeStyleP) {
  testing::GTEST_FLAG(death_test_style) = "threadsafe";
  ASSERT_DEATH(StaticMemberFunction(), "death.*StaticMember");
}

/** @brief
 *
 * \Author RTR9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer NYD6HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.MemberFunctionThreadsafeStyleP |
| :---------- | :--------------------------------------------------- |
| Author      | RTR9HC                                               |
| Last Change | 13.04.2022                                           |
| Review      | NYD6HC, 26.04.22                                     |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Tests that a method of the test fixture can be used in a "threadsafe" style death test.
 * - <b>Test-Steps:</b>
 * 	- Setting the flag gtest_death_test_style to threadsafe style.
 *  - Call the SUT and expect it death.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(TestForDeathTestStyle, MemberFunctionThreadsafeStyleP) {
  testing::GTEST_FLAG(death_test_style) = "threadsafe";
  should_die_ = true;
  EXPECT_DEATH(MemberFunction(), "inside.*MemberFunction");
}

/** @brief
 *
 * \Author RTR9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer NYD6HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.ThreadsafeDeathTestInLoopP |
| :---------- | :----------------------------------------------- |
| Author      | RTR9HC                                           |
| Last Change | 13.04.2022                                       |
| Review      | NYD6HC, 26.04.22                                 |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Tests that death test in loop can be test in a "threadsafe" style death test.
 * - <b>Test-Steps:</b>
 * 	- Setting the flag gtest_death_test_style to threadsafe style.
 *  - Create a loop and expect exit inside it.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(TestForDeathTestStyle, ThreadsafeDeathTestInLoopP) {
  testing::GTEST_FLAG(death_test_style) = "threadsafe";

  for (int i = 0; i < 3; ++i)
    EXPECT_EXIT(_exit(i), testing::ExitedWithCode(i), "") << ": i = " << i;
}

/** @brief
 *
 * \Author RTR9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer NYD6HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.FastDeathTestInLoopP |
| :---------- | :----------------------------------------- |
| Author      | RTR9HC                                     |
| Last Change | 13.04.2022                                 |
| Review      | NYD6HC, 26.04.22                           |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Tests that death test in loop can be test in a "fast" style death test.
 * - <b>Test-Steps:</b>
 * 	- Setting the flag gtest_death_test_style to fast style.
 *  - Create a loop and expect exit inside it.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(TestForDeathTestStyle, FastDeathTestInLoopP) {
  testing::GTEST_FLAG(death_test_style) = "fast";

  for (int i = 0; i < 3; ++i)
    EXPECT_EXIT(_exit(i), testing::ExitedWithCode(i), "") << ": i = " << i;
}

/** @brief
 *
 * \Author RTR9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer NYD6HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.ThreadsafeDeathTestInChangedDirP |
| :---------- | :----------------------------------------------------- |
| Author      | RTR9HC                                                 |
| Last Change | 13.04.2022                                             |
| Review      | NYD6HC, 26.04.22                                       |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Tests that death tests work even if the current directory has been changed.
 * - <b>Test-Steps:</b>
 * 	- Setting the flag gtest_death_test_style to threadsafe style.
 *  - Call function ChangeToRootDir() and expect it death.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(TestForDeathTestStyle, ThreadsafeDeathTestInChangedDirP) {
  testing::GTEST_FLAG(death_test_style) = "threadsafe";

  ChangeToRootDir();
  EXPECT_EXIT(_exit(1), testing::ExitedWithCode(1), "");

  ChangeToRootDir();
  ASSERT_DEATH(_exit(1), "");
}

/** @brief
 *
 * \Author RTR9HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer NYD6HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.MixedStylesP |
| :---------- | :--------------------------------- |
| Author      | RTR9HC                             |
| Last Change | 13.04.2022                         |
| Review      | NYD6HC, 26.04.22                   |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Tests that death tests work with both "fast" and "threadsafe" stype.
 * - <b>Test-Steps:</b>
 * 	- Setting the flag gtest_death_test_style to fast style.
 *  - Expect death.
 *  - Setting the flag gtest_death_test_style to threadsafe style.
 *  - Expect death.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(TestForDeathTestStyle, MixedStylesP) {
  testing::GTEST_FLAG(death_test_style) = "threadsafe";
  EXPECT_DEATH(_exit(1), "");
  testing::GTEST_FLAG(death_test_style) = "fast";
  EXPECT_DEATH(_exit(1), "");
}

/** @brief
 *
 * \Author NYD6HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer RTR9HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.InvalidStyleP |
| :---------- | :---------------------------------- |
| Author      | NYD6HC                              |
| Last Change | 13.04.2022                          |
| Review      | RTR9HC, 26.04.22                    |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 *  - Verify the function works correct: API function EXPECT_DEATH failed when setting the value
 *  of gtest_death_test_style is invalid.
 * - <b>Test-Steps:</b>
 *  - Set the value of gtest_death_test_style equal to "rococo".
 * 	- Run tests TestForDeathTestStyle.InvalidStyleP with statement EXPECT_DEATH(_exit(0), "") << "This failure is expected.".
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST_F(TestForDeathTestStyle, InvalidStyleP) {
  testing::GTEST_FLAG(death_test_style) = "rococo";
  EXPECT_NONFATAL_FAILURE({  // NOLINT
    EXPECT_DEATH(_exit(1), "") << "This failure is expected.";
  }, "This failure is expected.");
}

/** @brief
 *
 * \Author NYD6HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer RTR9HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.DeathTestFailedOutputFastP |
| :---------- | :----------------------------------------------- |
| Author      | NYD6HC                                           |
| Last Change | 13.04.2022                                       |
| Review      | RTR9HC, 26.04.22                                 |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 *  - Evaluate when setting the value of gtest_death_test_style equal to "fast".
 *  The API function EXPECT_DEATH work correctly.
 * - <b>Test-Steps:</b>
 *  - Set the value of gtest_death_test_style equal to "fast".
 * 	- Run tests TestForDeathTestStyle.DeathTestFailedOutputFastP with statement EXPECT_DEATH(DieWithMessage("death\n"),"expected message").
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST_F(TestForDeathTestStyle, DeathTestFailedOutputFastP) {
  testing::GTEST_FLAG(death_test_style) = "fast";
  EXPECT_NONFATAL_FAILURE(
      EXPECT_DEATH(DieWithMessage("death\n"),
                   "expected message"),
      "Actual msg:\n"
      "[  DEATH   ] death\n");
}

/** @brief
 *
 * \Author NYD6HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer RTR9HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.DeathTestFailedOutputThreadsafeP |
| :---------- | :----------------------------------------------------- |
| Author      | NYD6HC                                                 |
| Last Change | 13.04.2022                                             |
| Review      | RTR9HC, 26.04.22                                       |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 *  - Evaluate when setting the value of gtest_death_test_style equal to "threadsafe".
 *  The API function EXPECT_DEATH work correctly.
 * - <b>Test-Steps:</b>
 *  - Set the value of gtest_death_test_style equal to "fast".
 * 	- Run tests TestForDeathTestStyle.DeathTestFailedOutputThreadsafeP with statement EXPECT_DEATH(DieWithMessage("death\n"),"expected message").
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST_F(TestForDeathTestStyle, DeathTestFailedOutputThreadsafeP) {
  testing::GTEST_FLAG(death_test_style) = "threadsafe";
  EXPECT_NONFATAL_FAILURE(
      EXPECT_DEATH(DieWithMessage("death\n"),
                   "expected message"),
      "Actual msg:\n"
      "[  DEATH   ] death\n");
}

/** @brief
 *
 * \Author NYD6HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer RTR9HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.DeathTestMultiLineMatchFailFastP |
| :---------- | :----------------------------------------------------- |
| Author      | NYD6HC                                                 |
| Last Change | 13.04.2022                                             |
| Review      | RTR9HC, 26.04.22                                       |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 *  - Evaluate when setting the value of gtest_death_test_style equal to "fast".
 *  The API function EXPECT_DEATH work correctly.
 * - <b>Test-Steps:</b>
 *  - Set the value of gtest_death_test_style equal to "fast".
 * 	- Run tests TestForDeathTestStyle.DeathTestMultiLineMatchFailFastP with statement 
 *  EXPECT_DEATH(DieWithMessage("line 1\nline 2\nline 3\n"),"line 1\nxyz\nline 3\n");
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(TestForDeathTestStyle, DeathTestMultiLineMatchFailFastP) {
  testing::GTEST_FLAG(death_test_style) = "fast";
  EXPECT_NONFATAL_FAILURE(
      EXPECT_DEATH(DieWithMessage("line 1\nline 2\nline 3\n"),
                   "line 1\nxyz\nline 3\n"),
      "Actual msg:\n"
      "[  DEATH   ] line 1\n"
      "[  DEATH   ] line 2\n"
      "[  DEATH   ] line 3\n");
}

/** @brief
 *
 * \Author NYD6HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer RTR9HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.DeathTestMultiLineMatchFailThreadSafeP |
| :---------- | :----------------------------------------------------------- |
| Author      | NYD6HC                                                       |
| Last Change | 13.04.2022                                                   |
| Review      | RTR9HC, 26.04.22                                             |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 *  - Evaluate when setting the value of gtest_death_test_style equal to "threadsafe".
 *  The API function EXPECT_DEATH work correctly.
 * - <b>Test-Steps:</b>
 *  - Set the value of gtest_death_test_style equal to "threadsafe".
 * 	- Run tests TestForDeathTestStyle.DeathTestMultiLineMatchFailThreadSafeP with statement 
 *  EXPECT_DEATH(DieWithMessage("line 1\nline 2\nline 3\n"),"line 1\nxyz\nline 3\n");
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(TestForDeathTestStyle, DeathTestMultiLineMatchFailThreadSafeP) {
  testing::GTEST_FLAG(death_test_style) = "threadsafe";
  EXPECT_NONFATAL_FAILURE(
      EXPECT_DEATH(DieWithMessage("line 1\nline 2\nline 3\n"),
                   "line 1\nxyz\nline 3\n"),
      "Actual msg:\n"
      "[  DEATH   ] line 1\n"
      "[  DEATH   ] line 2\n"
      "[  DEATH   ] line 3\n");
}

/** @brief
 *
 * \Author NYD6HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer RTR9HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.DeathTestMultiLineMatchPassFastP |
| :---------- | :----------------------------------------------------- |
| Author      | NYD6HC                                                 |
| Last Change | 13.04.2022                                             |
| Review      | RTR9HC, 26.04.22                                       |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 *  - Evaluate that when setting the value of gtest_death_test_style equal to "fast".
 *  The API function EXPECT_DEATH work correctly.
 * - <b>Test-Steps:</b>
 *  - Set the value of gtest_death_test_style equal to "fast".
 * 	- Run tests TestForDeathTestStyle.DeathTestMultiLineMatchPassFastP with statement 
 *  DieWithMessage("line 1\nline 2\nline 3\n"),"line 1\nline 2\nline 3\n";
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST_F(TestForDeathTestStyle, DeathTestMultiLineMatchPassFastP) {
  testing::GTEST_FLAG(death_test_style) = "fast";
  EXPECT_DEATH(DieWithMessage("line 1\nline 2\nline 3\n"),
               "line 1\nline 2\nline 3\n");
}

/** @brief
 *
 * \Author NYD6HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1250
 * \Reviewer RTR9HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestForDeathTestStyle.DeathTestMultiLineMatchPassThreadSafeP |
| :---------- | :----------------------------------------------------------- |
| Author      | NYD6HC                                                       |
| Last Change | 13.04.2022                                                   |
| Review      | RTR9HC, 26.04.22                                             |

 * Tests the function "DEATH TEST STYLE", \n
 * which can be used to test the exit functionality of an application.
 * This is only usable with threads!
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 *  - Evaluate that when setting the value of gtest_death_test_style equal to "threadsafe".
 *  The API function EXPECT_DEATH work correctly.
 * - <b>Test-Steps:</b>
 *  - Set the value of gtest_death_test_style equal to "threadsafe".
 * 	- Run tests TestForDeathTestStyle.DeathTestMultiLineMatchPassThreadSafeP with statement 
 *  DieWithMessage("line 1\nline 2\nline 3\n"),"line 1\nline 2\nline 3\n";
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST_F(TestForDeathTestStyle, DeathTestMultiLineMatchPassThreadSafeP) {
  testing::GTEST_FLAG(death_test_style) = "threadsafe";
  EXPECT_DEATH(DieWithMessage("line 1\nline 2\nline 3\n"),
               "line 1\nline 2\nline 3\n");
}

}
#endif  // !GTEST_HAS_DEATH_TEST

