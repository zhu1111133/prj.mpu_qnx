#include "mocks.hpp"

// For testing Mock with Calltype
#if GTEST_OS_WINDOWS
#define CONVENTION_METHOD STDMETHOD_
#define CONVENTION_TYPE STDMETHODCALLTYPE
#elif __ARM_PCS
#define CONVENTION_METHOD(type, menthod) virtual type __attribute__((pcs("aapcs"))) menthod
#define CONVENTION_TYPE __attribute__((pcs("aapcs")))
#else
// The Mock with Calltype requires calling convention which
// is specific for platform and compiler.
// Only qualify this feature with known attribute or specific request from project.
#endif


#if defined(CONVENTION_METHOD) && defined(CONVENTION_TYPE)

/** \brief
 * These are classes with the mocked methods which will be mocked by gmock
 *
 * \Author Nguyen Hoang Duy
 * \Status done
 * \Req SysRS_1226
 * \Reviewer OD81HC
 * \Origin Bosch
 *
 */
class InterfaceWithCallType {
public:
  virtual ~InterfaceWithCallType() {}

  CONVENTION_METHOD(int, constMethod1)(int x) const = 0;
  CONVENTION_METHOD(int, constMethod2)(int x, float y, double z) const = 0;
};

class MockMethodWithCallType : public InterfaceWithCallType {
public:
  MockMethodWithCallType() {}

  // const method (old-style: MOCK_CONST_METHODn_WITH_CALLTYPE)
  MOCK_METHOD(int, constMethod1, (int),
              (Calltype(CONVENTION_TYPE), override, const));
  MOCK_METHOD(int, constMethod2, (int, float, double),
              (Calltype(CONVENTION_TYPE), override, const));

private:
  GTEST_DISALLOW_COPY_AND_ASSIGN_(MockMethodWithCallType);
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

| Testobject  | MockMethodTest.009 |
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
MOCK_CONST_METHODn_WITH_CALLTYPE old-style.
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

TEST(MockMethodTest, 009F) {
  mockCounter = 0;
  MockMethodWithCallType mock;

  EXPECT_CALL(mock, constMethod1(2)).Times(1).WillOnce(Return(1));
  ASSERT_EQ(mock.constMethod1(2), 1);
  mockCounter++;

  EXPECT_CALL(mock, constMethod2(-1, 1.0f, 1.0))
      .WillOnce(Return(1))
      .WillOnce(Return(1));
  ASSERT_EQ(mock.constMethod2(-1, 1.0f, 1.0), 1);
  mockCounter++;

  ASSERT_EQ(mock.constMethod2(-1, 1.0f, 2.0), 1);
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

| Testobject  | MockMethodTest.010 |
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
 * 	- Run test MockMethodTest.009
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_METHOD will work same behaviours as
MOCK_CONST_METHODn_WITH_CALLTYPE old-style.
 * - <b>Test-Steps:</b>
 * 	- Check the mockCounter value from MockMethodTest.009.
 * - <b>Expected Result:</b>
 *  	- Pass
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockMethodTest, 010P) { EXPECT_EQ(mockCounter, 2); }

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
template <typename T> class InterfaceWithTemplateCallType {
public:
  virtual ~InterfaceWithTemplateCallType() {}

  CONVENTION_METHOD(T, constMethod1)(T x) const = 0;
  CONVENTION_METHOD(T, constMethod2)(T x, float y, double z) const = 0;
};

template <typename Elem>
class MockMethodWithTemplateCallType
    : public InterfaceWithTemplateCallType<Elem> {
public:
  MockMethodWithTemplateCallType() {}

  // const method (old-style: MOCK_CONST_METHODn_T_WITH_CALLTYPE)
  MOCK_METHOD(Elem, constMethod1, (Elem),
              (Calltype(CONVENTION_TYPE), override, const));
  MOCK_METHOD(Elem, constMethod2, (Elem, float, double),
              (Calltype(CONVENTION_TYPE), override, const));

private:
  GTEST_DISALLOW_COPY_AND_ASSIGN_(MockMethodWithTemplateCallType);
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

| Testobject  | MockMethodTest.011 |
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
MOCK_CONST_METHODn_T_WITH_CALLTYPE old-style.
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

TEST(MockMethodTest, 011F) {
  mockCounter = 0;
  MockMethodWithTemplateCallType<int> mock;

  EXPECT_CALL(mock, constMethod1(2)).Times(1).WillOnce(Return(1));
  ASSERT_EQ(mock.constMethod1(2), 1);
  mockCounter++;

  EXPECT_CALL(mock, constMethod2(-1, 1.0f, 1.0))
      .WillOnce(Return(1))
      .WillOnce(Return(1));
  ASSERT_EQ(mock.constMethod2(-1, 1.0f, 1.0), 1);
  mockCounter++;

  ASSERT_EQ(mock.constMethod2(-1, 1.0f, 2.0), 1);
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

| Testobject  | MockMethodTest.012 |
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
 * 	- Run test MockMethodTest.011
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_METHOD will work same behaviours as
MOCK_CONST_METHODn_T_WITH_CALLTYPE old-style.
 * - <b>Test-Steps:</b>
 * 	- Check the mockCounter value from MockMethodTest.011.
 * - <b>Expected Result:</b>
 *  	- Pass
 *  \latexonly \newpage \endlatexonly
 */

TEST(MockMethodTest, 012P) { EXPECT_EQ(mockCounter, 2); }

/** \brief
 * These are template class with the mocked methods which will be mocked by
 * gmock
 *
 * \Author HOL7HC
 * \Status done
 * \Req SysRS_1227
 * \Reviewer NUD4HC
 * \Origin Bosch
 *
 */
// Tests mocking template interfaces with calltype.

template <typename T> class StackInterfaceWithCallType {
public:
  virtual ~StackInterfaceWithCallType() {}

  // Template parameter appears in function parameter.
  CONVENTION_METHOD(void, Push)(const T &value) = 0;
  CONVENTION_METHOD(void, Pop)() = 0;
  CONVENTION_METHOD(int, GetSize)() const = 0;
  // Template parameter appears in function return type.
  CONVENTION_METHOD(const T &, GetTop)() const = 0;
};

template <typename T>
class LegacyMockStackWithCallType : public StackInterfaceWithCallType<T> {
public:
  LegacyMockStackWithCallType() {}

  MOCK_METHOD1_T_WITH_CALLTYPE(CONVENTION_TYPE, Push, void(const T &elem));
  MOCK_METHOD0_T_WITH_CALLTYPE(CONVENTION_TYPE, Pop, void());
  MOCK_CONST_METHOD0_T_WITH_CALLTYPE(CONVENTION_TYPE, GetSize, int());
  MOCK_CONST_METHOD0_T_WITH_CALLTYPE(CONVENTION_TYPE, GetTop, const T &());

private:
  GTEST_DISALLOW_COPY_AND_ASSIGN_(LegacyMockStackWithCallType);
};

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1227
 * \Reviewer NUD4HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | MockConstMethodnTWithCallType.001 |
| :---------- | :-------------------------------- |
| Author      | Ho Tuan Linh                      |
| Last Change | 04.08.2021                        |
| Review      | NUD4HC, 10.08.2021                |

 * Test MOCK_CONST_METHODn_T_WITH_CALLTYPE(CallType, MethodName,
ReturnType(Args)), \n
 * to generate mocked const methods in a template class with call type. The
range of n is from 0 to 10.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock const method in a template class with call
type.
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_CONST_METHODn_T_WITH_CALLTYPE() generates mock const
method in a class with calltype.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object.
 * 	- Tests that template mock with calltype works by EXPECT_CALL() and
EXPECT_EQ().
 * - <b>Expected Result:</b>
 *  - FAILED, the last test case is not equal values.
 *  \latexonly \newpage \endlatexonly
 */
TEST(MockConstMethodnTWithCallType, 001F) {
  LegacyMockStackWithCallType<int> mock;
  int n = 5;
  EXPECT_CALL(mock, GetTop()).WillOnce(ReturnRef(n));
  EXPECT_EQ(4, mock.GetTop());
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1227
 * \Reviewer NUD4HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | MockConstMethodnTWithCallType.002 |
| :---------- | :-------------------------------- |
| Author      | Ho Tuan Linh                      |
| Last Change | 04.08.2021                        |
| Review      | NUD4HC, 10.08.2021                |

 * Test MOCK_CONST_METHODn_T_WITH_CALLTYPE(CallType, MethodName,
ReturnType(Args)), \n
 * to generate mocked const methods in a template class with call type. The
range of n is from 0 to 10.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock const method in a template class with call
type.
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_CONST_METHODn_T_WITH_CALLTYPE() generates mock const
method in a class with calltype.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object.
 * 	- Tests that template mock with calltype works by EXPECT_CALL() and
EXPECT_EQ().
 * - <b>Expected Result:</b>
 *  - PASS for the all test case.
 *  \latexonly \newpage \endlatexonly
 */
TEST(MockConstMethodnTWithCallType, 002P) {
  LegacyMockStackWithCallType<int> mock;

  EXPECT_CALL(mock, GetSize())
      .WillOnce(Return(0))
      .WillOnce(Return(1))
      .WillOnce(Return(0));
  EXPECT_CALL(mock, Push(_));
  int n = 5;
  EXPECT_CALL(mock, GetTop()).WillOnce(ReturnRef(n));
  EXPECT_CALL(mock, Pop()).Times(AnyNumber());

  EXPECT_EQ(0, mock.GetSize());
  mock.Push(5);
  EXPECT_EQ(1, mock.GetSize());
  EXPECT_EQ(5, mock.GetTop());
  mock.Pop();
  EXPECT_EQ(0, mock.GetSize());
}

// Tests mocking template interfaces with calltype.

/** \brief
 * These are template classes with the mocked methods which will be mocked by
 * gmock
 *
 * \Author OD81HC
 * \Status done
 * \Req SysRS_1232
 * \Reviewer NUD4HC
 * \Origin Google
 *
 */

template <typename T>
class MockStackWithCallType : public StackInterfaceWithCallType<T> {
public:
  MockStackWithCallType() {}

  MOCK_METHOD1_T_WITH_CALLTYPE(CONVENTION_TYPE, Push, void(const T &elem));
  MOCK_METHOD0_T_WITH_CALLTYPE(CONVENTION_TYPE, Pop, void());
  MOCK_CONST_METHOD0_T_WITH_CALLTYPE(CONVENTION_TYPE, GetSize, int());
  MOCK_CONST_METHOD0_T_WITH_CALLTYPE(CONVENTION_TYPE, GetTop, const T &());

private:
  GTEST_DISALLOW_COPY_AND_ASSIGN_(MockStackWithCallType);
};

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1232
 * \Reviewer NUD4HC
 * \Origin Google
 *
 * \hideinitializer

 | Testobject  | TemplateMockTestWithCallType.WorksOP |
 | :---------- | :----------------------------------- |
 | Author      | OD81HC                               |
 | Last Change | 04.08.2021                           |
 | Review      | NUD4HC, 10.08.2021                   |

 * Test macro MOCK_METHOD1_T_WITH_CALLTYPE(calltype, action, method), \n
 * to generate mock method with calltype.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class has mock method with calltype inside with its old
 equivalent.
 * - <b>Test-Goal:</b>
 * 	- Verify that macro MOCK_METHOD1_T_WITH_CALLTYPE(calltype, action,
 method) generates mock method with calltype.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test mock size:
 * 	  - When nothing was pushed.
 * 	  - After pushed.
 * 	  - At top.
 * 	  - After popped.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *  \latexonly \newpage \endlatexonly
 */
// Tests that template mock with calltype works.
TEST(TemplateMockTestWithCallType, WorksOP) {
  MockStackWithCallType<int> mock;

  EXPECT_CALL(mock, GetSize())
      .WillOnce(Return(0))
      .WillOnce(Return(1))
      .WillOnce(Return(0));
  EXPECT_CALL(mock, Push(_));
  int n = 5;
  EXPECT_CALL(mock, GetTop()).WillOnce(ReturnRef(n));
  EXPECT_CALL(mock, Pop()).Times(AnyNumber());

  EXPECT_EQ(0, mock.GetSize());
  mock.Push(5);
  EXPECT_EQ(1, mock.GetSize());
  EXPECT_EQ(5, mock.GetTop());
  mock.Pop();
  EXPECT_EQ(0, mock.GetSize());
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1232
 * \Reviewer NUD4HC
 * \Origin Google
 *
 * \hideinitializer

 | Testobject  | TemplateMockTestWithCallType.WorksOF |
 | :---------- | :----------------------------------- |
 | Author      | OD81HC                               |
 | Last Change | 06.08.2021                           |
 | Review      | NUD4HC, 10.08.2021                   |

 * Test macro MOCK_METHOD1_T_WITH_CALLTYPE(calltype, action, method), \n
 * to generate mock method with calltype.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class has mock method with calltype inside with its old
 equivalent.
 * - <b>Test-Goal:</b>
 * 	- Verify that macro MOCK_METHOD1_T_WITH_CALLTYPE(calltype, action,
 method) generates mock method with calltype.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test mock size:
 * 	  - When nothing was pushed.
 * 	  - After pushed.
 * 	  - At top.
 * 	  - After popped.
 * - <b>Expected Result:</b>
 *  - FAILED. Expected value is wrong.
 *  \latexonly \newpage \endlatexonly
 */
// Tests that template mock with calltype works.
TEST(TemplateMockTestWithCallType, WorksOF) {
  MockStackWithCallType<int> mock;

  EXPECT_CALL(mock, GetSize())
      .WillOnce(Return(0))
      .WillOnce(Return(1))
      .WillOnce(Return(0));
  EXPECT_CALL(mock, Push(_));
  int n = 5;
  EXPECT_CALL(mock, GetTop()).WillOnce(ReturnRef(n));
  EXPECT_CALL(mock, Pop()).Times(AnyNumber());

  EXPECT_EQ(0, mock.GetSize());
  mock.Push(5);
  EXPECT_EQ(1, mock.GetSize());
  EXPECT_EQ(6, mock.GetTop()); // FAILED test
  mock.Pop();
  EXPECT_EQ(0, mock.GetSize());
}

/** \brief
 * These are template classes with the mocked methods which will be mocked by
 * gmock
 *
 * \Author OD81HC
 * \Status done
 * \Req SysRS_1226
 * \Reviewer NUD4HC
 * \Origin Google
 *
 */
template <typename T>
class MockStackWithCallTypeN : public StackInterfaceWithCallType<T> {
public:
  MockStackWithCallTypeN() {}

  MOCK_METHOD(void, Push, (const T &elem),
              (Calltype(CONVENTION_TYPE), override));
  MOCK_METHOD(void, Pop, (), (Calltype(CONVENTION_TYPE), override));
  MOCK_METHOD(int, GetSize, (), (Calltype(CONVENTION_TYPE), override, const));
  MOCK_METHOD(const T &, GetTop, (),
              (Calltype(CONVENTION_TYPE), override, const));

private:
  GTEST_DISALLOW_COPY_AND_ASSIGN_(MockStackWithCallTypeN);
};

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1226
 * \Reviewer NUD4HC
 * \Origin Google
 *
 * \hideinitializer

 | Testobject  | TemplateMockTestWithCallType.WorksNP |
 | :---------- | :----------------------------------- |
 | Author      | OD81HC                               |
 | Last Change | 05.08.2021                           |
 | Review      | NUD4HC, 10.08.2021                   |

 * Test macro MOCK_METHOD(return_type, method_name, (args...), (specs...)), \n
 * to generate mock method with calltype.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class has mock method with calltype inside with its new
 equivalent.
 * - <b>Test-Goal:</b>
 * 	- Verify that macro MOCK_METHOD generates mock method with calltype,
 it's the old version of MOCK_METHOD1_T_WITH_CALLTYPE.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test mock size:
 * 	  - When nothing was pushed.
 * 	  - After pushed.
 * 	  - At top.
 * 	  - After popped.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *  \latexonly \newpage \endlatexonly
 */
// Tests that template mock with calltype works.
TEST(TemplateMockTestWithCallType, WorksNP) {
  MockStackWithCallTypeN<int> mock;

  EXPECT_CALL(mock, GetSize())
      .WillOnce(Return(0))
      .WillOnce(Return(1))
      .WillOnce(Return(0));
  EXPECT_CALL(mock, Push(_));
  int n = 5;
  EXPECT_CALL(mock, GetTop()).WillOnce(ReturnRef(n));
  EXPECT_CALL(mock, Pop()).Times(AnyNumber());

  EXPECT_EQ(0, mock.GetSize());
  mock.Push(5);
  EXPECT_EQ(1, mock.GetSize());
  EXPECT_EQ(5, mock.GetTop());
  mock.Pop();
  EXPECT_EQ(0, mock.GetSize());
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1226
 * \Reviewer NUD4HC
 * \Origin Google
 *
 * \hideinitializer

 | Testobject  | TemplateMockTestWithCallType.WorksNF |
 | :---------- | :----------------------------------- |
 | Author      | OD81HC                               |
 | Last Change | 06.08.2021                           |
 | Review      | NUD4HC, 10.08.2021                   |

 * Test macro MOCK_METHOD(return_type, method_name, (args...), (specs...)), \n
 * to generate mock method with calltype.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class has mock method with calltype inside with its new
 equivalent.
 * - <b>Test-Goal:</b>
 * 	- Verify that macro MOCK_METHOD generates mock method with calltype,
 it's the old version of MOCK_METHOD1_T_WITH_CALLTYPE.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test mock size:
 * 	  - When nothing was pushed.
 * 	  - After pushed.
 * 	  - At top.
 * 	  - After popped.
 * - <b>Expected Result:</b>
 *  - FAILED. Expected value is wrong.
 *  \latexonly \newpage \endlatexonly
 */
// Tests that template mock with calltype works.
TEST(TemplateMockTestWithCallType, WorksNF) {
  MockStackWithCallTypeN<int> mock;

  EXPECT_CALL(mock, GetSize())
      .WillOnce(Return(0))
      .WillOnce(Return(1))
      .WillOnce(Return(0));
  EXPECT_CALL(mock, Push(_));
  int n = 5;
  EXPECT_CALL(mock, GetTop()).WillOnce(ReturnRef(n));
  EXPECT_CALL(mock, Pop()).Times(AnyNumber());

  EXPECT_EQ(0, mock.GetSize());
  mock.Push(5);
  EXPECT_EQ(1, mock.GetSize());
  EXPECT_EQ(6, mock.GetTop()); // FAILED test
  mock.Pop();
  EXPECT_EQ(0, mock.GetSize());
}

/** \brief
 * These are template classes with the mocked methods which will be mocked by
 * gmock
 *
 * \Author OD81HC
 * \Status done
 * \Req SysRS_1233
 * \Reviewer NUD4HC
 * \Origin Google
 *
 */
class FooInterface1C {
public:
  virtual ~FooInterface1C() {}

  CONVENTION_METHOD(int, CTNullary)() = 0;
  CONVENTION_METHOD(bool, CTUnary)(int x) = 0;
  CONVENTION_METHOD(int, CTDecimal)
  (bool b, char c, short d, int e, long f, // NOLINT
   float g, double h, unsigned i, char *j, const std::string &k) = 0;
  CONVENTION_METHOD(char, CTConst)(int x) const = 0;
};

// Const qualifiers on arguments were once (incorrectly) considered
// significant in determining whether two virtual functions had the same
// signature. This was fixed in Visual Studio 2008. However, the compiler
// still emits a warning that alerts about this change in behavior.
//\cond
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4373)
#endif
//\endcond

class MockFoo1CO : public FooInterface1C {
public:
  MockFoo1CO() {}

  MOCK_METHOD0_WITH_CALLTYPE(CONVENTION_TYPE, CTNullary, int());
  MOCK_METHOD1_WITH_CALLTYPE(CONVENTION_TYPE, CTUnary, bool(int));
  MOCK_METHOD10_WITH_CALLTYPE(CONVENTION_TYPE, CTDecimal,
                              int(bool b, char c, short d, int e, long f,
                                  float g, double h, unsigned i, char *j,
                                  const std::string &k));
  MOCK_CONST_METHOD1_WITH_CALLTYPE(CONVENTION_TYPE, CTConst, char(int));

  // Tests that the function return type can contain unprotected comma.
  MOCK_METHOD0_WITH_CALLTYPE(CONVENTION_TYPE, CTReturnTypeWithComma,
                             std::map<int, std::string>());

private:
  GTEST_DISALLOW_COPY_AND_ASSIGN_(MockFoo1CO);
};
//\cond
#ifdef _MSC_VER
#pragma warning(pop)
#endif
//\endcond

class FunctionMockerTestO : public testing::Test {
protected:
  FunctionMockerTestO() : foo_(&mock_foo_) {}

  FooInterface1C *const foo_;
  MockFoo1CO mock_foo_;
};

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1233
 * \Reviewer NUD4HC
 * \Origin Google
 *
 * \hideinitializer

 | Testobject  | FunctionMockerTestO.MocksUnaryFunctionWithCallTypeOP |
 | :---------- | :--------------------------------------------------- |
 | Author      | OD81HC                                               |
 | Last Change | 06.08.2021                                           |
 | Review      | NUD4HC, 10.08.2021                                   |

 * Test macro MOCK_METHOD1_WITH_CALLTYPE(calltype, action, method), \n
 * to generate mock method with calltype.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class has mock method with calltype inside with its old
 equivalent.
 * - <b>Test-Goal:</b>
 * 	- Verify that macro MOCK_METHOD1_WITH_CALLTYPE(calltype, action, method)
 generates mock method with calltype.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test mock unary function with CallType
 * - <b>Expected Result:</b>
 *  - PASSED.
 *  \latexonly \newpage \endlatexonly
 */
// Tests mocking a unary function with calltype.
TEST_F(FunctionMockerTestO, MocksUnaryFunctionWithCallTypeOP) {
  EXPECT_CALL(mock_foo_, CTUnary(Eq(2)))
      .Times(2)
      .WillOnce(Return(true))
      .WillOnce(Return(false));

  EXPECT_TRUE(foo_->CTUnary(2));
  EXPECT_FALSE(foo_->CTUnary(2));
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1233
 * \Reviewer NUD4HC
 * \Origin Google
 *
 * \hideinitializer

 | Testobject  | FunctionMockerTestO.MocksUnaryFunctionWithCallTypeOF |
 | :---------- | :--------------------------------------------------- |
 | Author      | OD81HC                                               |
 | Last Change | 06.08.2021                                           |
 | Review      | NUD4HC, 10.08.2021                                   |

 * Test macro MOCK_METHOD1_WITH_CALLTYPE(calltype, action, method), \n
 * to generate mock method with calltype.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class has mock method with calltype inside with its old
 equivalent.
 * - <b>Test-Goal:</b>
 * 	- Verify that macro MOCK_METHOD1_WITH_CALLTYPE(calltype, action, method)
 generates mock method with calltype.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test mock unary function with CallType
 * - <b>Expected Result:</b>
 *  - FAILED. Expected value is wrong.
 *  \latexonly \newpage \endlatexonly
 */
// Tests mocking a unary function with calltype.
TEST_F(FunctionMockerTestO, MocksUnaryFunctionWithCallTypeOF) {
  EXPECT_CALL(mock_foo_, CTUnary(Eq(2)))
      .Times(2)
      .WillOnce(Return(true))
      .WillOnce(Return(false));

  EXPECT_TRUE(foo_->CTUnary(2));
  EXPECT_FALSE(foo_->CTUnary(1)); // FAILED test
}

/** \brief
 * These are template classes with the mocked methods which will be mocked by
 * gmock
 *
 * \Author OD81HC
 * \Status done
 * \Req SysRS_1226
 * \Reviewer NUD4HC
 * \Origin Google
 *
 */
class MockFoo1CN : public FooInterface1C {
public:
  MockFoo1CN() {}

  MOCK_METHOD(int, CTNullary, (), (Calltype(CONVENTION_TYPE)));
  MOCK_METHOD(bool, CTUnary, (int), (Calltype(CONVENTION_TYPE)));
  MOCK_METHOD(int, CTDecimal,
              (bool b, char c, short d, int e, long f, float g, double h,
               unsigned i, char *j, const std::string &k),
              (Calltype(CONVENTION_TYPE)));
  MOCK_METHOD(char, CTConst, (int), (const, Calltype(CONVENTION_TYPE)));
  MOCK_METHOD((std::map<int, std::string>), CTReturnTypeWithComma, (),
              (Calltype(CONVENTION_TYPE)));

private:
  GTEST_DISALLOW_COPY_AND_ASSIGN_(MockFoo1CN);
};

class FunctionMockerTestN : public testing::Test {
protected:
  FunctionMockerTestN() : foo_(&mock_foo_) {}

  FooInterface1C *const foo_;
  MockFoo1CN mock_foo_;
};

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1226
 * \Reviewer NUD4HC
 * \Origin Google
 *
 * \hideinitializer

 | Testobject  | FunctionMockerTestN.MocksUnaryFunctionWithCallTypeNP |
 | :---------- | :--------------------------------------------------- |
 | Author      | OD81HC                                               |
 | Last Change | 06.08.2021                                           |
 | Review      | NUD4HC, 10.08.2021                                   |

 * Test macro MOCK_METHOD(return_type, method_name, (args...), (specs...)), \n
 * to generate mock method with calltype.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class has mock method with calltype inside with its new
 equivalent.
 * - <b>Test-Goal:</b>
 * 	- Verify that macro MOCK_METHOD generates mock method with calltype,
 it's the old version of MOCK_METHOD1_WITH_CALLTYPE.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test mock unary function with CallType
 * - <b>Expected Result:</b>
 *  - PASSED.
 *  \latexonly \newpage \endlatexonly
 */
// Tests mocking a unary function with calltype.
TEST_F(FunctionMockerTestN, MocksUnaryFunctionWithCallTypeNP) {
  EXPECT_CALL(mock_foo_, CTUnary(Eq(2)))
      .Times(2)
      .WillOnce(Return(true))
      .WillOnce(Return(false));

  EXPECT_TRUE(foo_->CTUnary(2));
  EXPECT_FALSE(foo_->CTUnary(2));
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1226
 * \Reviewer NUD4HC
 * \Origin Google
 *
 * \hideinitializer

 | Testobject  | FunctionMockerTestN.MocksUnaryFunctionWithCallTypeNF |
 | :---------- | :--------------------------------------------------- |
 | Author      | OD81HC                                               |
 | Last Change | 06.08.2021                                           |
 | Review      | NUD4HC, 10.08.2021                                   |

 * Test macro MOCK_METHOD(return_type, method_name, (args...), (specs...)), \n
 * to generate mock method with calltype.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class has mock method with calltype inside with its new
 equivalent.
 * - <b>Test-Goal:</b>
 * 	- Verify that macro MOCK_METHOD generates mock method with calltype,
 it's the old version of MOCK_METHOD1_WITH_CALLTYPE.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object
 * 	- Test mock unary function with CallType
 * - <b>Expected Result:</b>
 *  - FAILED. Expected value is wrong.
 *  \latexonly \newpage \endlatexonly
 */
// Tests mocking a unary function with calltype.
TEST_F(FunctionMockerTestN, MocksUnaryFunctionWithCallTypeNF) {
  EXPECT_CALL(mock_foo_, CTUnary(Eq(2)))
      .Times(2)
      .WillOnce(Return(true))
      .WillOnce(Return(false));

  EXPECT_TRUE(foo_->CTUnary(2));
  EXPECT_FALSE(foo_->CTUnary(1)); // FAILED test
}

/** \brief
 * These are template classes with the mocked methods which will be mocked by
 * gmock
 *
 * \Author HOL7HC
 * \Status done
 * \Req SysRS_1229
 * \Reviewer NUD4HC
 * \Origin Google
 *
 */
class MockConstMethodWithCallType : public testing::Test {
protected:
  MockConstMethodWithCallType() : foo_(&mock_foo_) {}

  FooInterface1C *const foo_;
  MockFoo1CN mock_foo_;
};

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1229
 * \Reviewer NUD4HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | MockConstMethodWithCallType.001 |
| :---------- | :------------------------------ |
| Author      | Ho Tuan Linh                    |
| Last Change | 06.08.2021                      |
| Review      | NUD4HC, 10.08.2021              |

 * Test MOCK_CONST_METHODn_WITH_CALLTYPE(CallType, MethodName,
ReturnType(Args)), \n
 * to generate mocked const methods with call type. The range of n is from 0
to 10.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock const method with call type.
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_CONST_METHODn_WITH_CALLTYPE() generates mock methods
const with calltype.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object.
 * 	- Tests mocking functions overloaded on the const-ness of this object.
 * - <b>Expected Result:</b>
 *  - PASS for all the test case.
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(MockConstMethodWithCallType, 001P) {
  EXPECT_CALL(Const(this->mock_foo_), CTConst(_)).WillOnce(Return('a'));

  EXPECT_EQ('a', Const(*this->foo_).CTConst(0));
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1229
 * \Reviewer NUD4HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | MockConstMethodWithCallType.002 |
| :---------- | :------------------------------ |
| Author      | Ho Tuan Linh                    |
| Last Change | 06.08.2021                      |
| Review      | NUD4HC, 10.08.2021              |

 * Test MOCK_CONST_METHODn_WITH_CALLTYPE(CallType, MethodName,
ReturnType(Args)), \n
 * to generate mocked const methods with call type. The range of n is from 0
to 10.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Define a class with Mock const method with call type.
 * - <b>Test-Goal:</b>
 * 	- Verify that MOCK_CONST_METHODn_WITH_CALLTYPE() generates mock methods
const with calltype.
 * - <b>Test-Steps:</b>
 * 	- Define a mock object.
 * 	- Tests mocking functions overloaded on the const-ness of this object.
 * - <b>Expected Result:</b>
 *  - FAILED for the last test case.
 *  \latexonly \newpage \endlatexonly
 */
TEST_F(MockConstMethodWithCallType, 002F) {
  EXPECT_CALL(Const(this->mock_foo_), CTConst(_)).WillOnce(Return('a'));

  EXPECT_EQ('a', Const(*this->foo_).CTConst(0));
  EXPECT_EQ('b', Const(*this->foo_).CTConst(0));
}

//\cond
#endif // CONVENTION_METHOD && CONVENTION_TYPE
