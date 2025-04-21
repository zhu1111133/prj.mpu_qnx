#include "mocks.hpp"



using ::testing::AnyNumber;
using ::testing::AtLeast;
using ::testing::AtMost;
using ::testing::Between;
using ::testing::Cardinality;
using ::testing::Exactly;

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1152 \Req SysRS_1153 \Req SysRS_1154 \Req SysRS_1155 \Req
SysRS_1156
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | Cardinalities.001 |
| :---------- | :---------------- |
| Author      | D. Stolp          |
| Last Change | 16.11.2018        |

 * Test gmock's cardinality functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	-Verify that cardinalities will set the valid range for method-calls.
 * - <b>Test-Steps:</b>
 * 	-set the range
 * 	-check if the range has been setted correctly
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(Cardinality, 001P) {
  // Exactly
  Cardinality c = Exactly(1);
  EXPECT_FALSE(c.IsSatisfiedByCallCount(0));
  EXPECT_TRUE(c.IsSatisfiedByCallCount(1));
  EXPECT_FALSE(c.IsSatisfiedByCallCount(2));
  // AtMost
  c = AtMost(5);
  EXPECT_TRUE(c.IsSatisfiedByCallCount(4));
  EXPECT_TRUE(c.IsSatisfiedByCallCount(5));
  EXPECT_FALSE(c.IsSatisfiedByCallCount(6));
  // AtLeast
  c = AtLeast(5);
  EXPECT_FALSE(c.IsSatisfiedByCallCount(4));
  EXPECT_TRUE(c.IsSatisfiedByCallCount(5));
  EXPECT_TRUE(c.IsSatisfiedByCallCount(6));
  // AnyNumber
  c = AnyNumber();
  EXPECT_TRUE(c.IsSatisfiedByCallCount(3));
  EXPECT_TRUE(c.IsSatisfiedByCallCount(0));
  EXPECT_TRUE(c.IsSatisfiedByCallCount(INT16_MAX));
  // Between
  c = Between(2, 4);
  EXPECT_FALSE(c.IsSatisfiedByCallCount(1));
  EXPECT_TRUE(c.IsSatisfiedByCallCount(2));
  EXPECT_TRUE(c.IsSatisfiedByCallCount(3));
  EXPECT_TRUE(c.IsSatisfiedByCallCount(4));
  EXPECT_FALSE(c.IsSatisfiedByCallCount(5));
}



/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1001 \Req SysRS_1002 \Req SysRS_1003 \Req SysRS_1004 \Req
SysRS_1005,\Req SysRS_1023
*    \Req SysRS_1024
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | MockTest.001 |
| :---------- | :----------- |
| Author      | D. Stolp     |
| Last Change | 14.11.2018   |

 * Test gtest's setup functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods are derived from the class to be tested.
 * - <b>Test-Goal:</b>
 * 	- Verify that mocked methods will be used and not the "real" methods.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Arrange the method which will be mocked.
 * - <b>Expected Result:</b>
 *  - PASS
 *  -getValue = 6
 *  -getValue = 7
 *  -overload_fct<int> = 2
 *  -overload_fct<double> =3
 *  \latexonly \newpage \endlatexonly
 */
TEST(Mock_Test, 001P) {
  Mock_Class_Derived_sec mock_object;
  EXPECT_CALL(mock_object, getValue()).Times(1).WillOnce(Return(6));
  EXPECT_EQ(mock_object.getValue(), 6);
  EXPECT_CALL(mock_object, getValue()).Times(1).WillOnce(Return(7));
  EXPECT_EQ(mock_object.getValue(), 7);
  EXPECT_CALL(mock_object, overload_fct(An<int>())).WillOnce(Return(2));
  EXPECT_EQ(mock_object.overload_fct((int)2), 2);
  EXPECT_CALL(mock_object, overload_fct(An<double>())).WillOnce(Return(3));
  EXPECT_EQ(mock_object.overload_fct((double)2.3), 3);
  EXPECT_CALL(mock_object, constantFct()).Times(1).WillOnce(Return(1));
  EXPECT_EQ(mock_object.constantFct(), 1);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_1001 \Req SysRS_1002 \Req SysRS_1003 \Req SysRS_1004 \Req
SysRS_1005
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | MockTest.002 |
| :---------- | :----------- |
| Author      | D. Stolp     |
| Last Change | 14.11.2018   |

 * Test gtest's setup functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods are derived from the class to be tested.
 * - <b>Test-Goal:</b>
 * 	- Verify that mocked methods will be used and not the "real" methods.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Arrange the method which will be mocked.
 * - <b>Expected Result:</b>
 *  - FAIL, the expected call of setValue is missing
 *  -getValue = 6
 *  \latexonly \newpage \endlatexonly
 */
TEST(Mock_Test, 002F) {
  // Arrange
  Mock_Class_Derived_sec mock_object;
  EXPECT_CALL(mock_object, getValue()).Times(1).WillOnce(Return(6));
  EXPECT_CALL(mock_object, setValue(5));
  EXPECT_EQ(mock_object.getValue(), 6);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_1008 \Req SysRS_1009
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | StrictMock.001 |
| :---------- | :------------- |
| Author      | D. Stolp       |
| Last Change | 14.11.2018     |

 * Test gtest's setup functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods are derived from the class to be tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that strict mock just works when mocked functions are correctly
initialized
 * 	-by e.g. EXPECT_CALL
 * - <b>Test-Steps:</b>
 * 	- Define a Strict mock object
 * 	-Call a mocked method
 * - <b>Expected Result:</b>
 *  - FAIL, EXPECT_EQ is passed, but getValue is not expected.
 *  -getValue = 0
 *  \latexonly \newpage \endlatexonly
 */
TEST(StrictMock, 001F) {
  StrictMock<Mock_Class_Derived_sec>
      strict_foo; // The type is a subclass of MockFoo.
  EXPECT_EQ(strict_foo.getValue(), 0);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1008 \Req SysRS_1009
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | StrictMock.002 |
| :---------- | :------------- |
| Author      | D. Stolp       |
| Last Change | 14.11.2018     |

 * Test gtest's setup functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods are derived from the class to be tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that strict mock just works when mocked functions are correctly
initialized
 * 	-by e.g. EXPECT_CALL
 * - <b>Test-Steps:</b>
 * 	- Define a Strict mock object
 * 	-Expect some calls.
 * 	-Call a mocked method
 * - <b>Expected Result:</b>
 *  - PASS
 *  -getValue = 2
 *  -setValue = true
 *  \latexonly \newpage \endlatexonly
 */
TEST(StrictMock, 002P) {
  StrictMock<Mock_Class_Derived_sec>
      strict_foo; // The type is a subclass of MockFoo.
  EXPECT_CALL(strict_foo, getValue()).WillOnce(Return(2));
  EXPECT_EQ(strict_foo.getValue(), 2);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1006 \Req SysRS_1007
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | NiceMock.001 |
| :---------- | :----------- |
| Author      | D. Stolp     |
| Last Change | 14.11.2018   |

 * Test gtest's setup functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods are derived from the class to be tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that nice mock objects work also with mocked functions, which
 * 	 are NOT correctly initialized
 * - <b>Test-Steps:</b>
 * 	- Define a nice mock object
 * 	-Call a mocked method
 * - <b>Expected Result:</b>
 *  - PASS
 *  -getValue = 0
 *  \latexonly \newpage \endlatexonly
 */
TEST(NiceMock, 001P) {
  NiceMock<Mock_Class_Derived_sec> nice; // The type is a subclass of MockFoo.
  EXPECT_EQ(nice.getValue(), 0);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1013 \Req SysRS_1014 \Req SysRS_1015 \Req SysRS_1016 \Req
SysRS_1017
 * \Req SysRS_1018 \Req SysRS_1019
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | UsingMocks.001 |
| :---------- | :------------- |
| Author      | D. Stolp       |
| Last Change | 14.11.2018     |

 * Test gtest's setup functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods are derived from the class to be tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects will work with expect and ON_CALL
 * - <b>Test-Steps:</b>
 * -Expect getValue() call with ON_CALL and EXPECT_CALL
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(UsingMocks, 001P) {
  Mock_Class_Derived_sec mock;
  ON_CALL(mock, getValue()).WillByDefault(Return(1));
  EXPECT_EQ(mock.getValue(), 1);
  EXPECT_EQ(mock.getValue(), 1);
  EXPECT_CALL(mock, getValue()).Times(3).WillRepeatedly(Return(2));
  EXPECT_EQ(mock.getValue(), 2);
  EXPECT_EQ(mock.getValue(), 2);
  EXPECT_EQ(mock.getValue(), 2);
  EXPECT_CALL(mock, getValue()); // default value is active again
  EXPECT_EQ(mock.getValue(), 1);
  EXPECT_EQ(DefaultValue<int>::IsSet(), false);
  EXPECT_EQ(DefaultValue<int>::Exists(),
            true); // for int exists an internal built-in default value.
  DefaultValue<int>::Set(42);
  EXPECT_EQ(DefaultValue<int>::IsSet(), true);
  EXPECT_EQ(DefaultValue<int>::Exists(), true);
  EXPECT_EQ(DefaultValue<int>::Get(), 42);
  DefaultValue<int>::Clear();
  EXPECT_EQ(DefaultValue<int>::IsSet(), false);
//\cond
#ifndef UNIQUE
  DefaultValue<std::unique_ptr<int>>::SetFactory(
      [] { return std::unique_ptr<int>(new int(42)); });
  EXPECT_TRUE(DefaultValue<std::unique_ptr<int>>::Exists());
  std::unique_ptr<int> i = DefaultValue<std::unique_ptr<int>>::Get();
  EXPECT_EQ(42, *i);
#else
  // not useable with ghs compiler
#endif
  //\endcond
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_1163 \Req SysRS_1164
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | VerifyingAndResetting.001 |
| :---------- | :------------------------ |
| Author      | D. Stolp                  |
| Last Change | 16.11.2018                |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that Verify and Clear expectations checks all Expectations and
then resets it to default
 * - <b>Test-Steps:</b>
 * -Expect that getValue returns a default value 2
 * -Except that all except_calls has been resetted by calling
VerifyAndClearExpectations
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - Fail, the expected calls are not satisfied until
verifyAndClearExpectations
 *  \latexonly \newpage \endlatexonly
 */
TEST(VerifyingAndResetting, 001F) {
  Mock_Class_Derived_sec mock;
  EXPECT_CALL(mock, getValue());
  EXPECT_CALL(mock, setValue(_));
  ON_CALL(mock, getValue()).WillByDefault(Return(2));
  Mock::VerifyAndClearExpectations(&mock);
  EXPECT_EQ(2, mock.getValue());
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1163 \Req SysRS_1164
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | VerifyingAndResetting.002 |
| :---------- | :------------------------ |
| Author      | D. Stolp                  |
| Last Change | 16.11.2018                |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that Verify and Clear expectations checks all Expectations and
then resets it to default
 * - <b>Test-Steps:</b>
 * -Expect that getValue returns a default value 2
 * -Except that all except_calls has been resetted by calling
VerifyAndClearExpectations
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  -Pass
 *  \latexonly \newpage \endlatexonly
 */
TEST(VerifyingAndResetting, 002P) {
  Mock_Class_Derived_sec mock;
  EXPECT_CALL(mock, getValue());
  EXPECT_CALL(mock, setValue(_));
  ON_CALL(mock, getValue()).WillByDefault(Return(2));
  mock.getValue();
  mock.setValue(2);
  Mock::VerifyAndClearExpectations(&mock);
  EXPECT_EQ(2, mock.getValue());
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_1165 \Req SysRS_1166
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | VerifyingAndResetting.003 |
| :---------- | :------------------------ |
| Author      | D. Stolp                  |
| Last Change | 16.11.2018                |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that Verify and Clear checks all (default) Expectations and then
resets it to default
 * - <b>Test-Steps:</b>
 * -Expect that getValue does not return the default value 2
 * -Except that all except_calls and ON_CALLs has been resetted by calling
VerifyAndClear
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - Fail, the expected and default calls are not satisfied until
VerifyAndClear
 *  \latexonly \newpage \endlatexonly
 */
TEST(VerifyingAndResetting, 003F) {
  Mock_Class_Derived_sec mock;
  EXPECT_CALL(mock, getValue());
  ON_CALL(mock, getValue()).WillByDefault(Return(2));
  Mock::VerifyAndClear(&mock);
  EXPECT_EQ(2, mock.getValue());
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1165 \Req SysRS_1166
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | VerifyingAndResetting.004 |
| :---------- | :------------------------ |
| Author      | D. Stolp                  |
| Last Change | 16.11.2018                |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that Verify and Clear checks all (default) Expectations and then
resets it to default
 * - <b>Test-Steps:</b>
 * -Expect that getValue does not return the default value 2
 * -Except that all except_calls and ON_CALLs has been resetted by calling
VerifyAndClear
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - Pass
 *  \latexonly \newpage \endlatexonly
 */
TEST(VerifyingAndResetting, 004P) {
  Mock_Class_Derived_sec mock;
  EXPECT_CALL(mock, getValue());
  ON_CALL(mock, getValue()).WillByDefault(Return(2));
  EXPECT_EQ(2, mock.getValue());
  Mock::VerifyAndClear(&mock);
}

Mock_Class_Derived_sec *mock_global = new Mock_Class_Derived_sec();

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1166 \Req SysRS_1167
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | VerifyingAndResetting.005 |
| :---------- | :------------------------ |
| Author      | D. Stolp                  |
| Last Change | 16.11.2018                |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that AllowLeak leaks mocks-objects
 * - <b>Test-Steps:</b>
 * -Expect that the excepted call does not need to be satisfied here.
 * It will be satisfied in TEST(VerifyingAndResetting, 006).
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(VerifyingAndResetting, 005P) {
  EXPECT_CALL(*mock_global, getValue()).Times(2);
  Mock::AllowLeak(mock_global);
}
/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1166 \Req SysRS_1167
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | VerifyingAndResetting.006 |
| :---------- | :------------------------ |
| Author      | D. Stolp                  |
| Last Change | 16.11.2018                |

 * Test gmocks functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods and testing class are derived from the class to be
tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that AllowLeak leaks mocks-objects
 * - <b>Test-Steps:</b>
 * -Expect that the excepted call from testcase TEST(VerifyingAndResetting, 005)
 *  will be satisfied here.
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(VerifyingAndResetting, 006P) { mock_global->getValue(); }


