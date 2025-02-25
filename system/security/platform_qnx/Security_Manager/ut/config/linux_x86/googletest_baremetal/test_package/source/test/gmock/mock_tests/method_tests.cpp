#include "mocks.hpp"


/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1217
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MockConstMethodn.001 |
| :---------- | :------------------- |
| Author      | Nguyen Hoang Duy     |
| Last Change | 23/07/2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Test macro MOCK_CONST_METHODn(MethodName, ReturnType(Args)), \n
 * to generate mocked const methods. The range of n is from 0 to 10.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock const method
 * - <b>Test-Goal:</b>
 * 	- Verify that mocked methods will be used and not the "real" methods.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test foo function that has one expected argument.
 * 	- Test bar function that has ten expected argument.
 * 	- Test bar function that has ten argument but different expected
argument.
 * - <b>Expected Result:</b>
 *  - PASS, the expected call of foo and bar function with exptected argument.
FAIL, for the different argument
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockConstMethodn, 001F) {
  mockCounter = 0;
  MockWithConstMethods mock;

  EXPECT_CALL(mock, foo(2)).Times(1).WillOnce(Return(1));
  ASSERT_EQ(mock.foo(2), 1);
  mockCounter++;

  EXPECT_CALL(mock, bar(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 1))
      .WillOnce(Return(1))
      .WillOnce(Return(1));
  ASSERT_EQ(mock.bar(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 1), 1);
  mockCounter++;

  ASSERT_EQ(mock.bar(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 2), 1);
  mockCounter++;
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1217
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MockConstMethodn.002 |
| :---------- | :------------------- |
| Author      | Nguyen Hoang Duy     |
| Last Change | 23/07/2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Test macro MOCK_CONST_METHODn(MethodName, ReturnType(Args)), \n
 * to generate mocked const methods. The range of n is from 0 to 10.
 * - <b>Assumptions:</b>
 * 	- Test function having one and ten argument
 * - <b>Test-Preconditions:</b>
 * 	- Run the test MockConstMethodn.001
 * - <b>Test-Goal:</b>
 * 	- Verify that mocked methods will be used and not the "real" methods.
 * - <b>Test-Steps:</b>
 * 	- Check the mockCounter is correct.
 * - <b>Expected Result:</b>
 *  - Pass
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockConstMethodn, 002P) { EXPECT_EQ(mockCounter, 2); }

/** \brief
 * These are the mocked methods which will be mocked by gmock
 *
 * \Author Nguyen Hoang Duy
 * \Status done
 * \Req SysRS_1218
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 */
class MockWithMethods {
public:
  MOCK_METHOD1(foo, int(int));
  MOCK_METHOD10(bar, int(int, float, double, unsigned int, int, int, int, int,
                         int, int));
};

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1218
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MockMethodn.001    |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 23/07/2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Test MOCK_METHODn(MethodName, ReturnType(Args)), \n
 * to generate mocked methods. The range of n is from 0 to 10.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock method
 * - <b>Test-Goal:</b>
 * 	- Verify that mocked methods will be used and not the "real" methods.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test foo function that has one expected argument.
 * 	- Test bar function that has ten expected argument.
 * 	- Test bar function that has ten argument but different expected
argument.
 * - <b>Expected Result:</b>
 *  - PASS, the expected call of foo and bar function with expected argument.
FAIL, for the different argument
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockMethodn, 001F) {
  mockCounter = 0;
  MockWithMethods mock;

  EXPECT_CALL(mock, foo(2)).Times(1).WillOnce(Return(1));
  ASSERT_EQ(mock.foo(2), 1);
  mockCounter++;

  EXPECT_CALL(mock, bar(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 1))
      .WillOnce(Return(1))
      .WillOnce(Return(1));
  ASSERT_EQ(mock.bar(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 1), 1);
  mockCounter++;

  ASSERT_EQ(mock.bar(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 2), 1);
  mockCounter++;
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1218
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MockMethodn.002    |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 23/07/2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Test MOCK_METHODn(MethodName, ReturnType(Args)), \n
 * to generate mocked methods. The range of n is from 0 to 10.
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Run the test MockMethodn.001
 * - <b>Test-Goal:</b>
 * 	- Verify that mocked methods will be used and not the "real" methods.
 * - <b>Test-Steps:</b>
 * 	- Check the mockCounter is correct.
 * - <b>Expected Result:</b>
 *  - Pass
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockMethodn, 002P) { EXPECT_EQ(mockCounter, 2); }

/** \brief
 * These are the mocked methods which will be mocked by gmock
 *
 * \Author Nguyen Hoang Duy
 * \Status done
 * \Req SysRS_1219 \Req SysRS_1220
 * \Reviewer HTR1HC
 * \Origin Google
 *
 */
template <typename T> class StackInterface {
public:
  virtual ~StackInterface() {}

  // Template parameter appears in function parameter.
  virtual void Push(const T &value) = 0;
  virtual void Pop() = 0;
  virtual int GetSize() const = 0;
  // Template parameter appears in function return type.
  virtual const T &GetTop() const = 0;
};

template <typename T> class MockStack : public StackInterface<T> {
public:
  MockStack() {}

  MOCK_METHOD1_T(Push, void(const T &elem));
  MOCK_METHOD0_T(Pop, void());
  MOCK_CONST_METHOD0_T(GetSize, int()); // NOLINT
  MOCK_CONST_METHOD0_T(GetTop, const T &());

  // Tests that the function return type can contain unprotected comma.
  MOCK_METHOD0_T(ReturnTypeWithComma, std::map<int, int>());
  MOCK_CONST_METHOD1_T(ReturnTypeWithComma, std::map<int, int>(int)); // NOLINT

private:
  GTEST_DISALLOW_COPY_AND_ASSIGN_(MockStack);
};

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1219
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | MockConstMethodnT.001 |
| :---------- | :-------------------- |
| Author      | Nguyen Hoang Duy      |
| Last Change | 26/07/2021            |
| Review      | HTR1HC, 10.08.2021    |

 * Test MOCK_CONST_METHODn_T(MethodName, ReturnType(Args)), \n
 * to generate mocked const methods in a template class. The range of n is from
0 to 10.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock method in a template class.
 * - <b>Test-Goal:</b>
 * 	- Verify that mocked methods will be used and not the "real" methods.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test ReturnTypeWithComma function that has one argument but different
expected argument.
 * - <b>Expected Result:</b>
 *  - FAIL, the ReturnTypeWithComma function call with different argument
 *  \latexonly \newpage \endlatexonly
 */
TEST(MockConstMethodnT, 001F) {
  MockStack<int> mock;
  const std::map<int, int> a_map;
  EXPECT_CALL(mock, ReturnTypeWithComma(1)).WillOnce(Return(a_map));

  EXPECT_EQ(a_map, mock.ReturnTypeWithComma(2));
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1219
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | MockConstMethodnT.002 |
| :---------- | :-------------------- |
| Author      | Nguyen Hoang Duy      |
| Last Change | 26/07/2021            |
| Review      | HTR1HC, 10.08.2021    |

 * Test MOCK_CONST_METHODn_T(MethodName, ReturnType(Args)), \n
 * to generate mocked const methods in a template class. The range of n is from
0 to 10.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock method in a template class.
 * - <b>Test-Goal:</b>
 * 	- Verify that mocked methods will be used and not the "real" methods.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test ReturnTypeWithComma function that has expected argument.
 * - <b>Expected Result:</b>
 *  - PASS, the expected fisrt ReturnTypeWithComma function call.
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockConstMethodnT, 002P) {
  MockStack<int> mock;
  const std::map<int, int> a_map;
  EXPECT_CALL(mock, ReturnTypeWithComma(1)).WillOnce(Return(a_map));

  EXPECT_EQ(a_map, mock.ReturnTypeWithComma(1));
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1220
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | MockMethodnT.001   |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 26/07/2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Test MOCK_METHODn_T(MethodName, ReturnType(Args)), \n
 * to generate mocked methods in a template class. The range of n is from 0
to 10.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock method in a template class.
 * - <b>Test-Goal:</b>
 * 	- Verify that mocked methods will be used and not the "real" methods.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test Push function that has one argument but different expected
argument.
 * - <b>Expected Result:</b>
 *  - FAIL, the Push function call with different argument
 *  \latexonly \newpage \endlatexonly
 */
TEST(MockMethodnT, 001F) {
  MockStack<int> mock;
  EXPECT_CALL(mock, Push(5));
  mock.Push(4);
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1219
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | MockMethodnT.002   |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 26/07/2021         |
| Review      | HTR1HC, 10.08.2021 |

 * Test MOCK_METHODn_T(MethodName, ReturnType(Args)), \n
 * to generate mocked methods in a template class. The range of n is from 0
to 10.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock method in a template class.
 * - <b>Test-Goal:</b>
 * 	- Verify that mocked methods will be used and not the "real" methods.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test Push function that has expected argument.
 * - <b>Expected Result:</b>
 *  - PASS, the expected Push function call.
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockMethodnT, 002P) {
  MockStack<int> mock;
  EXPECT_CALL(mock, Push(5));
  mock.Push(5);
}

/** \brief
 * These are usual classes with the mocked methods which will be mocked by gmock
 *
 * \Author Nguyen Hoang Duy
 * \Status done
 * \Req SysRS_1226
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 */
class FooInterface {
public:
  virtual ~FooInterface() {}
  virtual int normalMethod1(int a) = 0;
  virtual int normalMethod2(int a, float b, double c, unsigned int d, int e,
                            int f, int g, int h, int i, int j) = 0;
  virtual int constMethod1(int a) const = 0;
  virtual int constMethod2(int a, float b, double c, unsigned int d, int e,
                           int f, int g, int h, int i, int j) const = 0;
};

class MockMethodClass : public FooInterface {
public:
  MockMethodClass(){};
  // normal method (old-style: MOCK_METHOD_Tn)
  MOCK_METHOD(int, normalMethod1, (int), (override));
  MOCK_METHOD(int, normalMethod2,
              (int, float, double, unsigned int, int, int, int, int, int, int),
              (override));

  // const method (old-style: MOCK_CONST_METHODn)
  MOCK_METHOD(int, constMethod1, (int), (const, override));
  MOCK_METHOD(int, constMethod2,
              (int, float, double, unsigned int, int, int, int, int, int, int),
              (const, override));
};

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1226
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MockMethodTest.001 |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 04/08/2021         |
| Review      | OD81HC, 10.08.2021 |

 * Test MOCK_METHOD(return_type, method_name, (args...), (specs...)), \n
 * defines a mock method method_name with arguments (args...) and return type
return_type within a mock class. The optional
 * fourth parameter specs... is a comma-separated list of qualifiers
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock method in a class.
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_METHOD will work same behaviour as MOCK_METHODn
old-style.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test normalMethod1 function that has one expected argument.
 * 	- Test normalMethod2 function that has ten expected argument.
 * 	- Test normalMethod2 function that has ten argument but different
expected argument.
 * - <b>Expected Result:</b>
 *  - PASS, the expected call of normalMethod1 and normalMethod2 function with
expected argument. FAIL, for the different argument
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockMethodTest, 001F) {
  mockCounter = 0;
  MockMethodClass mock;

  EXPECT_CALL(mock, normalMethod1(2)).Times(1).WillOnce(Return(1));
  ASSERT_EQ(mock.normalMethod1(2), 1);
  mockCounter++;

  EXPECT_CALL(mock, normalMethod2(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 1))
      .WillOnce(Return(1))
      .WillOnce(Return(1));
  ASSERT_EQ(mock.normalMethod2(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 1), 1);
  mockCounter++;

  ASSERT_EQ(mock.normalMethod2(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 2), 1);
  mockCounter++;
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1226
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MockMethodTest.002 |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 04/08/2021         |
| Review      | OD81HC, 10.08.2021 |

 * Test MOCK_METHOD(return_type, method_name, (args...), (specs...)), \n
 * defines a mock method method_name with arguments (args...) and return type
return_type within a mock class. The optional
 * fourth parameter specs... is a comma-separated list of qualifiers
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Run test MockMethodTest.001
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_METHOD will work same behaviour as MOCK_METHODn
old-style.
 * - <b>Test-Steps:</b>
 * 	- Check the mockCounter value from MockMethodTest.001.
 * - <b>Expected Result:</b>
 *  	- Pass
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockMethodTest, 002P) { EXPECT_EQ(mockCounter, 2); }

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1226
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MockMethodTest.003 |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 04/08/2021         |
| Review      | OD81HC, 10.08.2021 |

 * Test MOCK_METHOD(return_type, method_name, (args...), (specs...)), \n
 * defines a mock method method_name with arguments (args...) and return type
return_type within a mock class. The optional
 * fourth parameter specs... is a comma-separated list of qualifiers
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock method in a class.
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_METHOD will work same behaviours as
MOCK_CONST_METHODn old-style.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test constMethod1 function that has one expected argument.
 * 	- Test constMethod2 function that has ten expected argument.
 * 	- Test constMethod2 function that has ten argument but different
expected argument.
 * - <b>Expected Result:</b>
 *  - PASS, the expected call of constMethod1 and constMethod2 function with
expected argument. FAIL, for the different argument
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockMethodTest, 003F) {
  mockCounter = 0;
  MockMethodClass mock;

  EXPECT_CALL(mock, constMethod1(2)).Times(1).WillOnce(Return(1));
  ASSERT_EQ(mock.constMethod1(2), 1);
  mockCounter++;

  EXPECT_CALL(mock, constMethod2(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 1))
      .WillOnce(Return(1))
      .WillOnce(Return(1));
  ASSERT_EQ(mock.constMethod2(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 1), 1);
  mockCounter++;

  ASSERT_EQ(mock.constMethod2(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 2), 1);
  mockCounter++;
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1226
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MockMethodTest.004 |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 04/08/2021         |
| Review      | OD81HC, 10.08.2021 |

 * Test MOCK_METHOD(return_type, method_name, (args...), (specs...)), \n
 * defines a mock method method_name with arguments (args...) and return type
return_type within a mock class. The optional
 * fourth parameter specs... is a comma-separated list of qualifiers
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Run test MockMethodTest.003
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_METHOD will work same behaviours as
MOCK_CONST_METHODn old-style.
 * - <b>Test-Steps:</b>
 * 	- Check the mockCounter value from MockMethodTest.003.
 * - <b>Expected Result:</b>
 *  	- Pass
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockMethodTest, 004P) { EXPECT_EQ(mockCounter, 2); }

/** \brief
 * These are template classes with the mocked methods which will be mocked by
 * gmock
 *
 * \Author Nguyen Hoang Duy
 * \Status done
 * \Req SysRS_1226
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 */
template <typename T> class BarInterface {
public:
  virtual ~BarInterface() {}
  virtual T normalMethod1(T a) = 0;
  virtual T normalMethod2(T a, float b, double c, unsigned int d, int e, int f,
                          int g, int h, int i, int j) = 0;
  virtual T constMethod1(T a) const = 0;
  virtual T constMethod2(T a, float b, double c, unsigned int d, int e, int f,
                         int g, int h, int i, int j) const = 0;
};

template <typename Elem>
class MockMethodTemplateClass : public BarInterface<Elem> {
public:
  MockMethodTemplateClass(){};
  // normal method (old-style: MOCK_METHODn_T)
  MOCK_METHOD(Elem, normalMethod1, (Elem), (override));
  MOCK_METHOD(Elem, normalMethod2,
              (Elem, float, double, unsigned int, int, int, int, int, int, int),
              (override));

  // const method (old-style: MOCK_CONST_METHODn_T)
  MOCK_METHOD(Elem, constMethod1, (Elem), (const, override));
  MOCK_METHOD(Elem, constMethod2,
              (Elem, float, double, unsigned int, int, int, int, int, int, int),
              (const, override));
};

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req _________fail
 * \Req SysRS_1226
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MockMethodTest.005 |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 04/08/2021         |
| Review      | OD81HC, 10.08.2021 |

 * Test MOCK_METHOD(return_type, method_name, (args...), (specs...)), \n
 * defines a mock method method_name with arguments (args...) and return type
return_type within a mock class. The optional
 * fourth parameter specs... is a comma-separated list of qualifiers
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock method in a template class.
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_METHOD will work same behaviours as
MOCK_CONST_METHODn_T old-style.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test constMethod1 function that has one expected argument.
 * 	- Test constMethod2 function that has ten expected argument.
 * 	- Test constMethod2 function that has ten argument but different
expected argument.
 * - <b>Expected Result:</b>
 *  - PASS, the expected call of constMethod1 and constMethod2 function with
expected argument. FAIL, for the different argument
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockMethodTest, 005F) {
  mockCounter = 0;
  MockMethodTemplateClass<int> mock;

  EXPECT_CALL(mock, constMethod1(2)).Times(1).WillOnce(Return(1));
  ASSERT_EQ(mock.constMethod1(2), 1);
  mockCounter++;

  EXPECT_CALL(mock, constMethod2(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 1))
      .WillOnce(Return(1))
      .WillOnce(Return(1));
  ASSERT_EQ(mock.constMethod2(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 1), 1);
  mockCounter++;

  ASSERT_EQ(mock.constMethod2(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 2), 1);
  mockCounter++;
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1226
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MockMethodTest.006 |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 04/08/2021         |
| Review      | OD81HC, 10.08.2021 |

 * Test MOCK_METHOD(return_type, method_name, (args...), (specs...)), \n
 * defines a mock method method_name with arguments (args...) and return type
return_type within a mock class. The optional
 * fourth parameter specs... is a comma-separated list of qualifiers
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Run test MockMethodTest.005
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_METHOD will work same behaviours as
MOCK_CONST_METHODn_T old-style.
 * - <b>Test-Steps:</b>
 * 	- Check the mockCounter value from MockMethodTest.005.
 * - <b>Expected Result:</b>
 *  	- Pass
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockMethodTest, 006P) { EXPECT_EQ(mockCounter, 2); }

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1226
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MockMethodTest.007 |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 04/08/2021         |
| Review      | OD81HC, 10.08.2021 |

 * Test MOCK_METHOD(return_type, method_name, (args...), (specs...)), \n
 * defines a mock method method_name with arguments (args...) and return type
return_type within a mock class. The optional
 * fourth parameter specs... is a comma-separated list of qualifiers
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock method in a template class.
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_METHOD will work same behaviours as MOCK_METHODn_T
old-style.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test normalMethod1 function that has one expected argument.
 * 	- Test normalMethod2 function that has ten expected argument.
 * 	- Test normalMethod2 function that has ten argument but different
expected argument.
 * - <b>Expected Result:</b>
 *  - PASS, the expected call of normalMethod1 and normalMethod2 function with
expected argument. FAIL, for the different argument
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockMethodTest, 007F) {
  mockCounter = 0;
  MockMethodTemplateClass<int> mock;

  EXPECT_CALL(mock, normalMethod1(2)).Times(1).WillOnce(Return(1));
  ASSERT_EQ(mock.normalMethod1(2), 1);
  mockCounter++;

  EXPECT_CALL(mock, normalMethod2(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 1))
      .WillOnce(Return(1))
      .WillOnce(Return(1));
  ASSERT_EQ(mock.normalMethod2(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 1), 1);
  mockCounter++;

  ASSERT_EQ(mock.normalMethod2(-1, 1.0f, 1.0, 1, 1, 1, 1, 1, 1, 2), 1);
  mockCounter++;
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1226
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MockMethodTest.008 |
| :---------- | :----------------- |
| Author      | Nguyen Hoang Duy   |
| Last Change | 04/08/2021         |
| Review      | OD81HC, 10.08.2021 |

 * Test MOCK_METHOD(return_type, method_name, (args...), (specs...)), \n
 * defines a mock method method_name with arguments (args...) and return type
return_type within a mock class. The optional
 * fourth parameter specs... is a comma-separated list of qualifiers
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Run test MockMethodTest.007
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_METHOD will work same behaviours as MOCK_METHODn_T
old-style.
 * - <b>Test-Steps:</b>
 * 	- Check the mockCounter value from MockMethodTest.007.
 * - <b>Expected Result:</b>
 *  	- Pass
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockMethodTest, 008P) { EXPECT_EQ(mockCounter, 2); }
