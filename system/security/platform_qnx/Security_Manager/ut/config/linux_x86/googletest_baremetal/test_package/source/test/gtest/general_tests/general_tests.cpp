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

#include "../api_tests/api_tests.hpp"

/****** GENERAL *********************************/

class myClass {
public:
  void PrintTo(myClass &c, ::std::ostream *os);
};

int tearDown = -1;
static int staticSetupTearDown = -1;

/** @brief
 *
 * \Author MRU
 * \Status done
 * \Req __________pass
 * \Req SysRS_0037
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject | PrintTo.001 |
| :--------- | :---------- |
| Author     | M. Ruebesam |

 * Tests the function "::testing::PrintToString(object)", \n
 * which shall write the (object) parameter in a human readable manner to the
log file.\n
 * Furthermore, "void myClass::PrintTo(myClass& c, ::std::ostream* os)" shall
indicate, \n
 * that thereby the Function "PrintTo" of the class (myClass) can be
overloaded..
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function writes to std::out and is overloadable.
 * - <b>Test-Steps:</b>
 * 	- Write a sample text to the log.
 * 	- Write an additional text after overloading the function.
 * - <b>Expected Result:</b>
 *  - Texts are reported in the log file.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(PrintTo, 001P) {
  typedef std::uint8_t myType;
  const myType &x = 123;
  std::cout << ::testing::PrintToString(x);
  std::cout << "\n "
               "#--------------------------------------------------------------"
               "-----done\n";
}

namespace {

/** \brief
 * This is a class which provides a default function call of SetUp and TearDown.
 *
 * \Author DST
 * \Status done
 * \Req SysRS_0051
 * \Reviewer RBR
 *
 */
class MyFixtureClass : public ::testing::Test {

public:
  int var; // var will be declared automatically in SetUp by calling a TEST for
           // MyFixtureClass

  MyFixtureClass() {
    var = 1;
    tearDown = 2;
  }

  ~MyFixtureClass() {}

  /** \brief
   * This is a derived function from the gtest environment which provides a
   * default setup for MyFixtureClass
   *
   * \Author DST
   * \Status done
   * \Req SysRS_0051
   * \Reviewer RBR
   *
   */
  void SetUp() {
    var = 2;
    tearDown = 0;
  }
  /** \brief
   * This is a derived function from the gtest environment which provides a
   * default tear down for MyFixtureClass
   *
   * \Author DST
   * \Status done
   * \Req SysRS_0051
   * \Reviewer RBR
   *
   */
  void TearDown() {
    var = 3;
    tearDown = 1;
  }

  /** \brief
   * This is a derived function from the gtest environment which provides a
   * default setup for static variables
   *
   * \Author DST
   * \Status done
   * \Req SysRS_0051
   * \Reviewer RBR
   *
   */
  static void SetUpTestCase() { staticSetupTearDown = 1; }

  /** \brief
   * This is a derived function from the gtest environment which provides a
   * default tear down for static variables
   *
   * \Author DST
   * \Status done
   * \Req SysRS_0051
   * \Reviewer RBR
   *
   */
  static void TearDownTestCase() { staticSetupTearDown = 0; }
};

/** @brief
*
* \Author DST
* \Status done
* \Req __________pass
* \Req SysRS_0051
* \Reviewer RBR
*
* \hideinitializer

| Testobject  | MyFixtureClass.001 |
| :---------- | :----------------- |
| Author      | D. Stolp           |
| Last Change | 26.10.2018         |

* Test gtest's setup functionality
*
* - <b>Assumptions:</b>
* 	- None
* - <b>Test-Preconditions:</b>
* 	- None.
* - <b>Test-Goal:</b>
* 	- Verify if gtest environment automatically calls the  Setup and static
setup function on Startup
* - <b>Test-Steps:</b>
* 	- Define a Test with its name of the corresponding class.
* 	- Check if SetUp Function sets int var and tearDown correctly
* - <b>Expected Result:</b>
*  -var = 2
*  -teardown = 0
*  -staticSetupTearDown = 1
*
*  \latexonly \newpage \endlatexonly
*/
TEST_F(MyFixtureClass, 001P) {
  EXPECT_EQ(MyFixtureClass::var, 2); // set-up will be executed automatically.
  EXPECT_EQ(tearDown, 0);
  EXPECT_EQ(staticSetupTearDown, 1);
}

} // Namespace

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0051
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | MyFixtureClassDestroyed.001 |
| :---------- | :-------------------------- |
| Author      | D. Stolp                    |
| Last Change | 26.10.2018                  |

 * Test gtest's setup functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Call TEST_F(MyFixtureClass, 001) first
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest environment automatically calls the  teardown and
static teardown function on exiting
 * - <b>Test-Steps:</b>
 * 	- Check if the tear down functions set automatically the global
variables
 * - <b>Expected Result:</b>
 *  -teardown = 1
 *  -staticSetupTearDown = 0
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(MyFixtureClassDestroyed, 001P) {
  EXPECT_EQ(tearDown, 1);
  EXPECT_EQ(staticSetupTearDown, 0);
}

class FRIEND_TEST_CC {

private:
  FRIEND_TEST(FriendTest, 001P);
  int privateInt() { return 1; }
};

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0061
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | FriendTest.001 |
| :---------- | :------------- |
| Author      | D. Stolp       |
| Last Change | 29.10.2018     |

 * Test gtest's private-member access functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-ADD a private TEST to the class which gtest want to test
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest environment can test private functions
 * - <b>Test-Steps:</b>
 *
 * 	- Declare an object of the class with private member
 * - <b>Expected Result:</b>
 *  -fr.privateInt = 1
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(FriendTest, 001P) {
  FRIEND_TEST_CC fr;
  EXPECT_EQ(1, fr.privateInt());
}
//\cond
//\endcond
/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_0109
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | BrokenTest.001 |
| :---------- | :------------- |
| Author      | D. Stolp       |
| Last Change | 29.10.2018     |

 * Test gtest's disable-test functionality for broken tests.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-The test header is "TEST(<NAME1>,DISABLED_<NAME2>)".
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest environment can exclude tests. (e.g. broken tests).
 * - <b>Test-Steps:</b>
 * 		-None.
 * - <b>Expected Result:</b>
 *  -fr.privateInt = 1
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(BrokenTest, DISABLED_001) { EXPECT_EQ(0, 1); }

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0088
 * \Reviewer RBR
 *
 * \hideinitializer

| Testobject  | GetTestInfos.001 |
| :---------- | :--------------- |
| Author      | D. Stolp         |
| Last Change | 29.10.2018       |

 * Test if gtest can show some informations about the test cases
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can show some informations about the test.
 * - <b>Test-Steps:</b>
 * 		-Get the Name and the test case of the current test.
 * 		-Check if its the expected name and test case
 * - <b>Expected Result:</b>
 *  - Name = \"001\"
 *  - Test case = \"GET_TEST_INFOS_CC\"
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(GetTestInfos, 001P) {
  const char *cname =
      ::testing::UnitTest::GetInstance()->current_test_info()->name();
  const char *ctestcase =
      ::testing::UnitTest::GetInstance()->current_test_info()->test_case_name();
  EXPECT_EQ("\"001P\"", ::testing::PrintToString(cname));
  EXPECT_EQ("\"GetTestInfos\"", ::testing::PrintToString(ctestcase));
}


/** \brief
 * TestFClass class is used for testing the TEST_F
 *
 * \Author Nguyen Hoang Duy
 * \Status done
 * \Req SysRS_1212
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 */
class TestFClass : public ::testing::Test {
protected:
  void SetUp() override {
    _counter = 0;
    increaseCounter();
    increaseCounter();
  };
  void increaseCounter() { _counter++; };
  int counter() { return _counter; };

private:
  int _counter;
};

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1212
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestFClass.001     |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 20.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Test function TEST_F(TestFixtureName, TestName), \n
 * defines an individual test named TestName in the test fixture class.
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define fixture class
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correctly: The TEST_F() function must be
called in the Fixture class.
 * - <b>Test-Steps:</b>
 *  - Call counter function in TestFClass class.
 * 	- Increate the TP_counter when the TestFclass testsuite is run.
 * - <b>Expected Result:</b>
 *  - The Test suite name is TestFClass and the test name is 001P.
 *  \latexonly \newpage \endlatexonly
 */

TEST_F(TestFClass, 001P) {
  const char *cname =
      ::testing::UnitTest::GetInstance()->current_test_info()->name();
  const char *ctestsuite = ::testing::UnitTest::GetInstance()
                               ->current_test_info()
                               ->test_suite_name();
  EXPECT_EQ("\"001P\"", ::testing::PrintToString(cname));
  EXPECT_EQ("\"TestFClass\"", ::testing::PrintToString(ctestsuite));

  TP_counter = 0;
  EXPECT_EQ(counter(), 2);
  TP_counter++;
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1212
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | TestFClass.002     |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 20.07.2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Test function TEST_F(TestFixtureName, TestName), \n
 * defines an individual test named TestName in the test fixture class.
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Run the test TestFClass.001
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correctly: The TEST_F() function must be
called in the Fixture class.
 * - <b>Test-Steps:</b>
 * 	- Check the TP_counter value from the test TestFClass.001.
 * - <b>Expected Result:</b>
 *   - Pass.
 1   - Manual check: make sure the TestSuite TestFClass.002P run.
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(TestFClass, 002P) { EXPECT_EQ(TP_counter, 1); }
