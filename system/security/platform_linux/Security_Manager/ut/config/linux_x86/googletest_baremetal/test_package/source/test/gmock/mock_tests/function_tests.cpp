#include "mocks.hpp"

using testing::_;
using ::testing::An;
using ::testing::Args;
using ::testing::DefaultValue;
using ::testing::Expectation;
using ::testing::Ge;
using ::testing::Mock;
using ::testing::NiceMock;
using testing::Return;
using ::testing::Sequence;
using ::testing::StrictMock;
using ::testing::Test;


/** \brief
 * This testing class is for the mocked methods which use a changed CallType
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1010 \Req SysRS_1011 \Req SysRS_1012
 * \Reviewer MRU
 *
 */
class FunctionMockerTest_sec : public testing::Test {
public:
  Mock_Class_Derived_sec mock_foo;
};

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1010
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | FunctionMockerTest.001 |
| :---------- | :--------------------- |
| Author      | D. Stolp               |
| Last Change | 14.11.2018             |

 * Test gtest's setup functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods are derived from the class to be tested.
 * 	-Mocking-testing class is derived
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects with templates work also with mocked functions
 * - <b>Test-Steps:</b>
 * 	- get the mock object of the testing class
 * 	-Call the mocked methods with template
 * - <b>Expected Result:</b>
 *  - PASS
 *  -templateFct() and templateFctConst() will be called and return an int.
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(FunctionMockerTest_sec, 001P) {
  EXPECT_CALL(mock_foo, templateFct()).WillOnce(Return(2));
  EXPECT_EQ(mock_foo.templateFct(), 2);
  EXPECT_CALL(mock_foo, templateFctConst()).WillOnce(Return(3));
  EXPECT_EQ(mock_foo.templateFctConst(), 3);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1011 \Req SysRS_1012
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | FunctionMockerTest.001 |
| :---------- | :--------------------- |
| Author      | D. Stolp               |
| Last Change | 14.11.2018             |

 * Test gtest's setup functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods are derived from the class to be tested.
 * 	-Mocking-testing class is derived
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects with changed calltype work also with mocked
functions
 * - <b>Test-Steps:</b>
 * 	- get the mock object of the testing class
 * 	-Call the mocked methods with changed calltype
 * - <b>Expected Result:</b>
 *  - PASS
 *  -changeCalltype() and changeConstCalltype() will be called and return a bool
instead of an int.
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(FunctionMockerTest_sec, 002P) {
  //	EXPECT_CALL(mock_foo,changeCalltype()).WillOnce(Return(true));
  //	EXPECT_CALL(mock_foo,changeConstCallType()).WillOnce(Return(true));
  //	EXPECT_EQ(mock_foo.changeCalltype(), true);
  //	EXPECT_EQ(mock_foo.changeConstCallType(), true);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1020,\Req SysRS_1021
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | FunctionMockerTest.003 |
| :---------- | :--------------------- |
| Author      | D. Stolp               |
| Last Change | 16.11.2018             |

 * Test gtest's setup functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects work as expected with WillRepeatedly
 * - <b>Test-Steps:</b>
 * -Expect a call which will repeatedly return 2
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(FunctionMockerTest_sec, 003P) {
  EXPECT_CALL(mock_foo, getValue()).WillRepeatedly(Return(2));
  EXPECT_EQ(mock_foo.getValue(), 2);
  EXPECT_EQ(mock_foo.getValue(), 2);
  EXPECT_EQ(mock_foo.getValue(), 2);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_1019
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | FunctionMockerTest.004 |
| :---------- | :--------------------- |
| Author      | D. Stolp               |
| Last Change | 16.11.2018             |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects work as expected with InSequence
 * - <b>Test-Steps:</b>
 * -Expect that the methods twoParams and getValue will be called in the
following sequence:
 *  1.getValue
 *  2. twoParams
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - Fail, the sequence is not as expected.
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(FunctionMockerTest_sec, 004F) {
  Sequence s1;
  Expectation e1 = EXPECT_CALL(mock_foo, twoParams(_, _)).InSequence(s1);
  Expectation e2 = EXPECT_CALL(mock_foo, getValue()).InSequence(s1);
  mock_foo.getValue();
  mock_foo.twoParams(1, 2);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1019
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | FunctionMockerTest.005 |
| :---------- | :--------------------- |
| Author      | D. Stolp               |
| Last Change | 16.11.2018             |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects work as expected with InSequence
 * - <b>Test-Steps:</b>
 * -Expect that the methods twoParams and getValue will be called in the
following sequence:
 *  1.getValue
 *  2. twoParams
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(FunctionMockerTest_sec, 005P) {
  Sequence s1;
  Expectation e1 = EXPECT_CALL(mock_foo, twoParams(_, _)).InSequence(s1);
  Expectation e2 = EXPECT_CALL(mock_foo, getValue()).InSequence(s1);
  mock_foo.twoParams(1, 2);
  mock_foo.getValue();
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1019
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | FunctionMockerTest.006 |
| :---------- | :--------------------- |
| Author      | D. Stolp               |
| Last Change | 16.11.2018             |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects work as expected with .After()
 * - <b>Test-Steps:</b>
 *  -Expect that getValue will be called after twoParams
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(FunctionMockerTest_sec, 006P) {
  Expectation e1 = EXPECT_CALL(mock_foo, twoParams(_, _));
  Expectation e2 = EXPECT_CALL(mock_foo, getValue()).After(e1);
  mock_foo.twoParams(1, 2);
  mock_foo.getValue();
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_1020, SysRS_1019
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | FunctionMockerTest.007 |
| :---------- | :--------------------- |
| Author      | D. Stolp               |
| Last Change | 16.11.2018             |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects work as expected with .After()
 * - <b>Test-Steps:</b>
 * -Expect that getValue will be called after twoParams
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - Fail, the calling sequence is not as expected.
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(FunctionMockerTest_sec, 007F) {
  Sequence s1, s2;
  Expectation e1 = EXPECT_CALL(mock_foo, twoParams(_, _)).InSequence(s1);
  Expectation e2 = EXPECT_CALL(mock_foo, getValue()).After(e1);
  mock_foo.getValue();
  mock_foo.twoParams(1, 2);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1022, SysRS_1021
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | FunctionMockerTest.008 |
| :---------- | :--------------------- |
| Author      | D. Stolp               |
| Last Change | 16.11.2018             |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects work as expected with .Times()
 * - <b>Test-Steps:</b>
 * -Expect that the called  will be called exactly 2 Times.
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - Pass
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(FunctionMockerTest_sec, 008P) {
  EXPECT_CALL(mock_foo, twoParams(_, _)).With(Ge()).Times(2);
  mock_foo.twoParams(2, 1);
  mock_foo.twoParams(2, 1);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_1022, SysRS_1021
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | FunctionMockerTest.009 |
| :---------- | :--------------------- |
| Author      | D. Stolp               |
| Last Change | 16.11.2018             |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects work as expected with .Times()
 * - <b>Test-Steps:</b>
 * -Expect that method will be called exactly 2 Times
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - Fail, the method will not be called exactly 2 times
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(FunctionMockerTest_sec, 009F) {
  EXPECT_CALL(mock_foo, twoParams(_, _)).With(Ge()).Times(2);
  mock_foo.twoParams(1, 2);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_1022, SysRS_1021
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | FunctionMockerTest.010 |
| :---------- | :--------------------- |
| Author      | D. Stolp               |
| Last Change | 16.11.2018             |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects work as expected with .WillOnce()
 * - <b>Test-Steps:</b>
 * -Expect that getValue returns one time a 1
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - Fail, the method has been called twice.
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(FunctionMockerTest_sec, 010F) {
  EXPECT_CALL(mock_foo, getValue()).WillOnce(Return(1));
  EXPECT_EQ(mock_foo.getValue(), 1);
  EXPECT_EQ(mock_foo.getValue(), 0);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1022, SysRS_1021
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | FunctionMockerTest.011 |
| :---------- | :--------------------- |
| Author      | D. Stolp               |
| Last Change | 16.11.2018             |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects work as expected with .WillOnce()
 * - <b>Test-Steps:</b>
 * -Expect that getValue returns one time a 1
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(FunctionMockerTest_sec, 011P) {
  EXPECT_CALL(mock_foo, getValue()).WillOnce(Return(1));
  EXPECT_EQ(mock_foo.getValue(), 1);
}
