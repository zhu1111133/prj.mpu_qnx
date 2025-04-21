#include "mocks.hpp"


/** \brief
 * This testing class is for the mocked methods which use a changed CallType
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1010 \Req SysRS_1011 \Req SysRS_1012
 * \Reviewer MRU
 *
 */
class FunctionMockerTest {
public:
  int Nullary() { return 123; }
  bool Unary(int x) { return x > 0; }
};

bool globalVar = false;
class ActionClass {
public:
  ActionClass() : val(1) { globalVar = true; }
  ~ActionClass() { globalVar = false; }
  int val;
  void setVal(int x) { val = x; }
};

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1109 \Req SysRS_1110 \Req SysRS_1111 \Req SysRS_1112 \Req
SysRS_1113 \Req SysRS_1114 \Req SysRS_1115 \Req SysRS_1116
 * \Req SysRS_1117 \Req SysRS_1118
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | DefaultActions.001 |
| :---------- | :----------------- |
| Author      | D. Stolp           |
| Last Change | 16.11.2018         |

 * Test gtest's setup functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods are derived from the class to be tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects will work with actions for returning a value
 * - <b>Test-Steps:</b>
 * 	-Call the mocked methods.
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(DefaultActions, 001P) {
  Mock_Class_DerivedActions mock;
  int x = 5;
  EXPECT_CALL(mock, getValue()).WillOnce(Return(23)); // SysRS_1110
  EXPECT_EQ(mock.getValue(), 23);
  // SysRS_1111
  EXPECT_CALL(mock, getValue()).WillOnce(Return('A'));
  EXPECT_EQ(mock.getValue(),
            65); //'A' will be converted to the "real" return value
  EXPECT_CALL(mock, voidfct()).WillOnce(Return()); // SysRS_1109
  mock.voidfct();
  EXPECT_CALL(mock, pointerfct())
      .WillOnce(::testing::ReturnNull()); // SysRS_1114
  EXPECT_EQ(mock.pointerfct(), nullptr);
  const Action<int()> a = ReturnPointee(&x); // SysRS_1115
  EXPECT_EQ(5, a.Perform(std::make_tuple()));
  x = 6;
  EXPECT_EQ(6, a.Perform(std::make_tuple()));
  const Action<const int &(bool)> b = ReturnRef(x); // SysRS_1116
  EXPECT_EQ(&x, &b.Perform(std::make_tuple(true)));
  const Action<const int &()> c = ReturnRefOfCopy(x); // SysRS_1117,//SysRS_1118
  EXPECT_NE(&x, &c.Perform(std::make_tuple()));
  EXPECT_EQ(6, c.Perform(std::make_tuple()));
  x = 7;
  EXPECT_NE(&x, &c.Perform(std::make_tuple()));
  EXPECT_EQ(6, c.Perform(std::make_tuple()));
  const Action<int(int, int, int)> d = ReturnArg<0>(); // SysRS_1112
  EXPECT_EQ(5, d.Perform(std::make_tuple(5, 4, 2)));
  Action<ActionClass *()> e = ReturnNew<ActionClass>(); // SysRS_1113
  ActionClass *ac = e.Perform(std::make_tuple());
  EXPECT_EQ(1, ac->val);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1119 \Req SysRS_1120 \Req SysRS_1121 \Req SysRS_1122 \Req
SysRS_1123
 * \Req SysRS_1124 \Req SysRS_1125 \Req SysRS_1126 \Req SysRS_1127 ,\Req
SysRS_1128
 * \Req SysRS_1129 \Req SysRS_1130
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | SideEffects.001 |
| :---------- | :-------------- |
| Author      | D. Stolp        |
| Last Change | 16.11.2018      |

 * Test gtest's setup functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock Methods are derived from the class to be tested.
 * - <b>Test-Goal:</b>
 * 	-Verify that mock objects will work with actions regarding side effects
 * - <b>Test-Steps:</b>
 * 	- Define an action.
 * 	- Perform the action
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(SideEffects, 001P) {
  Mock_Class_DerivedActions mock;
  ActionClass *ac = new ActionClass();
  char ch = 'x';
  EXPECT_CALL(mock, VoidFromString(_)).WillOnce(Assign(&ch, 'y')); // SysRS_1119
  mock.VoidFromString(nullptr);
  EXPECT_EQ(ch, 'y');

  const Action<void(ActionClass *)> a1 = DeleteArg<0>(); // SysRS_1120
  EXPECT_EQ(globalVar, true);
  a1.Perform(std::make_tuple(ac));
  EXPECT_EQ(globalVar, false);

  int result = 0;
  const Action<void(int n)> a2 = SaveArg<0>(&result); // SysRS_1121
  a2.Perform(std::make_tuple(5));
  EXPECT_EQ(5, result);

  result = 0;
  const int value = 5;
  const Action<void(const int *)> a3 = SaveArgPointee<0>(&result); // SysRS_1122
  a3.Perform(std::make_tuple(&value));
  EXPECT_EQ(5, result);
  result = 0;
  const Action<void(int &)> a4 = SetArgReferee<0>(1); // SysRS_1123
  a4.Perform(std::tuple<int &>(result));
  EXPECT_EQ(1, result);
  result = 0;
  Action<int(int *)> a5 = DoAll(SetArgPointee<0>(1), // SysRS_1124
                                Return(2));
  EXPECT_EQ(2, a5.Perform(std::make_tuple(&result)));
  EXPECT_EQ(1, result);

  typedef void MyFunction(bool, int *);
  int numbers[] = {1, 2, 3};
  Action<MyFunction> a6 =
      SetArrayArgument<1>(numbers, numbers + 3); // SysRS_1126, SysRS_1127

  int n[4] = {};
  int *pn = n;
  a6.Perform(std::make_tuple(true, pn));
  EXPECT_EQ(1, n[0]);
  EXPECT_EQ(2, n[1]);
  EXPECT_EQ(3, n[2]);
  EXPECT_EQ(0, n[3]);

  Action<int(void)> a7 = SetErrnoAndReturn(ENOTTY, -5); // SysRS_1129
  EXPECT_EQ(-5, a7.Perform(std::make_tuple()));
  EXPECT_EQ(ENOTTY, errno);

  // NC	const Action<void(int n)> a8 = Throw('a');//SysRS_1130
  // NC	EXPECT_THROW(a8.Perform(std::make_tuple(0)), char);
}

/** \brief
 * These are  methods for testing gmock-actions
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1131 \Req SysRS_1132 \Req SysRS_1133 \Req SysRS_1134 \Req
 * SysRS_1135 \Reviewer MRU
 *
 */
bool Unary(int x) { return x < 0; }
/** \brief
 * These are  methods for testing gmock-actions
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1131 \Req SysRS_1132 \Req SysRS_1133 \Req SysRS_1134 \Req
 * SysRS_1135 \Reviewer MRU
 *
 */
int Nullary() { return 1; }
/** \brief
 * These are  methods for testing gmock-actions
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1131 \Req SysRS_1132 \Req SysRS_1133 \Req SysRS_1134 \Req
 * SysRS_1135 \Reviewer MRU
 *
 */
struct IncrArgFunctor {
  int operator()(int a) { return (a + 1); }
};

/** \brief
 * This is a method with unused parameters for testing gmock-actions
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1136
 * \Reviewer MRU
 *
 */
int unusedPars(int x, int y, Unused) { return x + y; }

/** \brief
 * This is a global parameter used for testing gmock-actions (ByRef)
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1136
 * \Reviewer MRU
 *
 */
const double doubleRef = 0;
/** \brief
 * This is a method wich returns true if the adress of the given parameter
 * is equal to the global parameter doubleRef
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1136
 * \Reviewer MRU
 *
 */
bool ReferencesGlobalDouble(const double &x) { return &x == &doubleRef; }

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 *  \Req SysRS_1131 \Req SysRS_1132 \Req SysRS_1133 \Req SysRS_1134 \Req
SysRS_1135
 *  \Req SysRS_1136 \Req SysRS_1137
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | ActionUsingFunction.001 |
| :---------- | :---------------------- |
| Author      | D. Stolp                |
| Last Change | 19.11.2018              |

 * Test gmock's action functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-Functions for invoking are defined.
 * - <b>Test-Goal:</b>
 * 	-Verify that Invoking of functions work with gmock.
 * - <b>Test-Steps:</b>
 * 	-Define Invoke-Functions.
 * 	-Perform the invoked action
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ActionUsingFunction, 001P) {
  FunctionMockerTest foo;
  // Invoke function
  Action<bool(int)> a1 = Invoke(Unary); // SysRS_1131
  EXPECT_FALSE(a1.Perform(std::make_tuple(1)));
  EXPECT_TRUE(a1.Perform(std::make_tuple(-1)));
  // Invoke Pointer
  Action<bool(int)> a2 = Invoke(&foo, &FunctionMockerTest::Unary); // SysRS_1132
  EXPECT_TRUE(a2.Perform(std::make_tuple(1)));
  EXPECT_FALSE(a2.Perform(std::make_tuple(-1)));
  // InvokeWithoutArgs function
  Action<int(int)> b = InvokeWithoutArgs(Nullary); // SysRS_1133
  EXPECT_EQ(1, b.Perform(std::make_tuple(2)));
  // InvokeWithoutArgs Pointer
  Action<int(bool, char)> c = InvokeWithoutArgs(&foo, // SysRS_1134
                                                &FunctionMockerTest::Nullary);
  EXPECT_EQ(123, c.Perform(std::make_tuple(true, 'a')));
  // InvokeArgument
  Action<int(IncrArgFunctor)> d = InvokeArgument<0>(1); // SysRS_1135
  EXPECT_EQ(2, d.Perform(std::make_tuple(IncrArgFunctor())));
  // Unused
  Action<int(int, int, double)> e = Invoke(unusedPars); // SysRS_1136
  std::tuple<int, int, double> dummy = std::make_tuple(10, 2, 5.6);
  EXPECT_EQ(12, e.Perform(dummy));
  // ByRef
  Action<bool(bool (*)(const double &x))> f = InvokeArgument<0>( // SysRS_1137
      ByRef(doubleRef));
  EXPECT_TRUE(f.Perform(std::make_tuple(&ReferencesGlobalDouble)));
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 *  \Req SysRS_1138 \Req SysRS_1139
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | DefaultAction.001 |
| :---------- | :---------------- |
| Author      | D. Stolp          |
| Last Change | 19.11.2018        |

 * Test gmock's DoDefault() functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-Mock is derived from a class.
 * - <b>Test-Goal:</b>
 * 	-Verify that DoDefault performs default gmock-actions.
 * - <b>Test-Steps:</b>
 * 	-Expect a call with DoDefault.
 * 	1. For the built-in default value
 * 	2. For a specified default value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(DefaultAction, 001P) {
  Mock_Class_DerivedActions mock;
  // Default built-in value = 0
  EXPECT_CALL(mock, getValue()).WillOnce(DoDefault());
  EXPECT_EQ(0, mock.getValue());
  // Default value specified by ONCALL
  ON_CALL(mock, getValue()).WillByDefault(Return(42));
  EXPECT_CALL(mock, getValue()).WillOnce(DoDefault());
  EXPECT_EQ(42, mock.getValue());
}

/** \brief
 * This is a global Parameter wich will be setted by moduloFct or moduloBy2
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1140 \Req SysRS_1141 \Req SysRS_1142 \Req SysRS_1143 \Req
 * SysRS_1144 \Req SysRS_1145 \Req SysRS_1146 \Reviewer MRU
 *
 */
int globalModulo;
/** \brief
 * This is a method for checking composite actions
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1140 \Req SysRS_1141 \Req SysRS_1142 \Req SysRS_1143 \Req
 * SysRS_1144 \Req SysRS_1145 \Req SysRS_1146 \Reviewer MRU
 *
 */
int moduloFct(int x, int y) {
  globalModulo = x % y;
  return globalModulo;
}
/** \brief
 * This is a method for checking composite actions
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1140 \Req SysRS_1141 \Req SysRS_1142 \Req SysRS_1143 \Req
 * SysRS_1144 \Req SysRS_1145 \Req SysRS_1146 \Reviewer MRU
 *
 */
int moduloBy2(int x) {
  globalModulo = x % 2;
  return globalModulo;
}
/** \brief
 * This is a method for checking composite actions
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1140 \Req SysRS_1141 \Req SysRS_1142 \Req SysRS_1143 \Req
 * SysRS_1144 \Req SysRS_1145 \Req SysRS_1146 \Reviewer MRU
 *
 */
int fctWithoutArgs() { return 13; }

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 *  \Req SysRS_1140 \Req SysRS_1141 \Req SysRS_1142 \Req SysRS_1143 \Req
SysRS_1144
 *   \Req SysRS_1145 \Req SysRS_1146
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | CompositeActions.001 |
| :---------- | :------------------- |
| Author      | D. Stolp             |
| Last Change | 20.11.2018           |

 * Test gmock's DoDefault() functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-Mock is derived from a class.
 * - <b>Test-Goal:</b>
 * 	-Verify that gmocks can work with composite gmock-actions.
 * - <b>Test-Steps:</b>
 * 	-Call Composite Actions.
 * 	-Check the results of the functions
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(CompositeActions, 001P) {
  int m, n = 0;
  Mock_Class_DerivedActions mock;
  // DoAll
  Action<int(int *, int *)> a =
      DoAll(SetArgPointee<0>(1), SetArgPointee<1>(2), Return(3));
  EXPECT_EQ(3, a.Perform(std::make_tuple(&m, &n)));
  EXPECT_EQ(1, m);
  EXPECT_EQ(2, n);
  // IgnoreResult
  Action<int(int, int)> b = Invoke(moduloFct);
  IgnoreResult(b);
  b.Perform(std::make_tuple(5, 4));
  EXPECT_EQ(globalModulo, 1);
  // WithArg
  Action<int(int)> c = WithArg<0>(Invoke(moduloBy2));
  m = 2;
  c.Perform(std::make_tuple(m));
  EXPECT_EQ(globalModulo, 0);
  // WithArgs
  Action<int(int, int)> d = WithArgs<0, 1>(Invoke(moduloFct));
  m = 7;
  n = 4;
  d.Perform(std::make_tuple(m, n));
  EXPECT_EQ(globalModulo, 3);
  // WithoutArgs
  Action<int()> e = WithoutArgs(Invoke(fctWithoutArgs));
  EXPECT_EQ(13, e.Perform(std::make_tuple()));
  // Default Return values
  EXPECT_CALL(mock, voidfct());
  EXPECT_CALL(mock, setValue(_));
  EXPECT_CALL(mock, getValue());
  mock.voidfct();
  EXPECT_FALSE(mock.setValue(2));
  EXPECT_EQ(0, mock.getValue());
}

/** \brief
 * This is a method for checking self-defined actions
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1147 \Req SysRS_1148
 * \Reviewer MRU
 *
 */
// Tests that ACTION() can define an action that doesn't reference the mock
// function arguments.
ACTION(Return5) { return 5; }
/** \brief
 * This is a method for checking self-defined actions
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1147 \Req SysRS_1149
 * \Reviewer MRU
 *
 */

ACTION_P(Plus, n) { return 5 + n; }
/** \brief
 * This is a method for checking self-defined actions
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1147 \Req SysRS_1149
 * \Reviewer MRU
 *
 */
ACTION_P2(Plus2, n, m) { return 5 + n + m; }
/** \brief
 * This is a method for checking self-defined actions
 *
 * \Author DST
 * \Status done
 * \Req SysRS_1147 \Req SysRS_1150
 * \Reviewer MRU
 *
 */
ACTION_P5(Plus5, n, m, o, p, q) { return 5 + n + m + o + p + q; }

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1147 \Req SysRS_1148 \Req SysRS_1149 \Req SysRS_1150 \Req
SysRS_1151
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | DefiningActions.001 |
| :---------- | :------------------ |
| Author      | D. Stolp            |
| Last Change | 20.11.2018          |

 * Test gmock's Define-Actions() functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-Mock is derived from a class.
 * - <b>Test-Goal:</b>
 * 	-Verify that gmocks can work with "self-defined" gmock-actions.
 * - <b>Test-Steps:</b>
 * 	-Call self-defined Actions.
 * 	-Check the results of the defined actions
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(DefiningActions, 001P) {
  // ACTION
  Action<int()> a = Return5();
  EXPECT_EQ(5, a.Perform(std::make_tuple()));
  // ACTION_P
  Action<int(int m)> a1 = Plus(9);
  EXPECT_EQ(14, a1.Perform(std::make_tuple(1)));
  // ACTION_P 2 Params
  Action<int(int m, int n)> a2 = Plus2(9, 1);
  EXPECT_EQ(15, a2.Perform(std::make_tuple(1, 2)));
  // ACTION_P 5 Params
  Action<int(int m, int n, int o, int p, int q)> a3 = Plus5(9, 1, 2, 3, 4);
  EXPECT_EQ(24, a3.Perform(std::make_tuple(1, 2, 3, 4, 5)));
}

char Char(char ch) { return ch; }
inline const char *CharPtr(const char *s) { return s; }
/** \brief
 * This is a method for checking self-defined actions
 *
 * \Author HOL7HC
 * \Status done
 * \Req SysRS_1147 \Req SysRS_1148
 * \Reviewer HTR1HC
 * \Origin Google
 */
// Tests that ACTION() can define an action that returns void.
ACTION(IncrementArg1) { (*arg1)++; }

// Tests that the body of ACTION() can reference the type of the argument.
using testing::StaticAssertTypeEq;
ACTION(IncrementArg2) {
  StaticAssertTypeEq<int *, arg2_type>();
  arg2_type temp = arg2;
  (*temp)++;
}

// Tests that the body of ACTION() can reference the argument tuple via
// args_type and args.
ACTION(Sum2) {
  StaticAssertTypeEq<std::tuple<int, char, int *>, args_type>();
  args_type args_copy = args;
  return std::get<0>(args_copy) + std::get<1>(args_copy);
}

namespace {

// Tests that the body of ACTION() can reference the mock function type.
int Dummy(bool flag) { return flag ? 1 : 0; }

} // namespace

ACTION(InvokeDummy) {
  StaticAssertTypeEq<int(bool), function_type>();
  function_type *fp = &Dummy;
  return (*fp)(true);
}

// Tests that the body of ACTION() can reference the mock function's return
// type.
ACTION(InvokeDummy2) {
  StaticAssertTypeEq<int, return_type>();
  return_type result = Dummy(true);
  return result;
}

// Tests that ACTION() works for arguments passed by non-const reference.
ACTION(ReturnAddrOfIntReferenceArg) {
  StaticAssertTypeEq<int &, arg0_type>();
  return &arg0;
}

// Tests that ACTION() works for arguments passed by const reference.
ACTION(ReturnAddrOfConstBoolReferenceArg) {
  StaticAssertTypeEq<const bool &, arg1_type>();
  return &arg1;
}

// Tests that ACTION() can be used in a namespace.
namespace action_test {
ACTION(Sum) { return arg0 + arg1; }
} // namespace action_test

// Tests that the same ACTION definition works for mock functions with different
// argument numbers.
ACTION(PlusTwo) { return arg0 + 2; }

// Tests that we can use ACTION() to define actions overloaded on the number of
// parameters.
ACTION(OverloadedAction) { return arg0 ? arg1 : "hello"; }

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1147 \Req SysRS_1148 \Req SysRS_1151
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | ActionPMacroTest.001 |
| :---------- | :------------------- |
| Author      | Ho Tuan Linh         |
| Last Change | 20.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Test gmock's ACTION() functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-Mock is derived from a class.
 * - <b>Test-Goal:</b>
 * 	-Verify that gmocks can work with "self-defined" gmock-actions.
 * - <b>Test-Steps:</b>
 * 	-Call self-defined Actions such as:
 * 		+ Tests that ACTION() can define an action that doesn't
reference the mock function arguments.
 * 		+ Tests that ACTION() can define an action that returns void.
 * 		+ Tests that the body of ACTION() can reference the type of the
argument.
 * 		+ Tests that the body of ACTION() can reference the argument
tuple via args_type and args.
 * 		+ Tests that the body of ACTION() can reference the mock
function type.
 * 		+ Tests that the body of ACTION() can reference the mock
function's return type.
 * 		+ Tests that ACTION() works for arguments passed by non-const
reference.
 * 		+ Tests that ACTION() works for arguments passed by const
reference.
 * 		+ Tests that ACTION() can be used in a namespace.
 * 		+ Tests that the same ACTION definition works for mock functions
with different argument numbers.
 * 		+ Tests that we can use ACTION() to define actions overloaded on
the number of parameters.
 * 	-Check the results of the defined actions
 * - <b>Expected Result:</b>
 *  - PASSED.
 *  \latexonly \newpage \endlatexonly
 */
TEST(ActionMacroTest, 001P) {
  // Works When Not Referencing Arguments
  Action<double()> a = Return5();
  EXPECT_DOUBLE_EQ(5, a.Perform(std::make_tuple()));

  Action<int(double, bool)> a1 = Return5();
  EXPECT_EQ(5, a1.Perform(std::make_tuple(1, true)));

  // Works When Returning Void
  Action<void(int, int *)> a2 = IncrementArg1();
  int n = 0;
  a2.Perform(std::make_tuple(5, &n));
  EXPECT_EQ(1, n);

  // Can Reference Argument Type
  Action<void(int, bool, int *)> a3 = IncrementArg2();
  int n1 = 0;
  a3.Perform(std::make_tuple(5, false, &n1));
  EXPECT_EQ(1, n1);

  // Can Reference Argument Tuple
  Action<int(int, char, int *)> a4 = Sum2();
  int dummy = 0;
  EXPECT_EQ(11, a4.Perform(std::make_tuple(5, Char(6), &dummy)));

  // Can Reference Mock Function Type
  Action<int(bool)> a5 = InvokeDummy();
  EXPECT_EQ(1, a5.Perform(std::make_tuple(true)));
  EXPECT_EQ(1, a5.Perform(std::make_tuple(false)));

  // CanReferenceMockFunctionReturnType
  Action<int(bool)> a6 = InvokeDummy2();
  EXPECT_EQ(1, a6.Perform(std::make_tuple(true)));
  EXPECT_EQ(1, a6.Perform(std::make_tuple(false)));

  // Works For Const Reference Arg
  Action<const bool *(int, const bool &)> a7 =
      ReturnAddrOfConstBoolReferenceArg();
  const bool b = false;
  EXPECT_EQ(&b, a7.Perform(std::tuple<int, const bool &>(0, b)));

  // Works For Non Const Reference Arg
  Action<int *(int &, bool, int)> a8 = ReturnAddrOfIntReferenceArg();
  int n2 = 0;
  EXPECT_EQ(&n2, a8.Perform(std::tuple<int &, bool, int>(n2, true, 1)));

  // Works In Namespace
  Action<int(int, int)> a9 = action_test::Sum();
  EXPECT_EQ(3, a9.Perform(std::make_tuple(1, 2)));

  // Works For Different Argument Numbers
  Action<int(int)> a10 = PlusTwo();
  EXPECT_EQ(4, a10.Perform(std::make_tuple(2)));

  Action<double(float, void *)> a11 = PlusTwo();
  int dummy1;
  EXPECT_DOUBLE_EQ(6, a11.Perform(std::make_tuple(4.0f, &dummy1)));

  // Can Define Overloaded Actions
  using MyAction = Action<const char *(bool, const char *)>;
  const MyAction a12 = OverloadedAction();
  EXPECT_STREQ("hello", a12.Perform(std::make_tuple(false, CharPtr("world"))));
  EXPECT_STREQ("world", a12.Perform(std::make_tuple(true, CharPtr("world"))));
}

/** \brief
 * This is a method for checking self-defined actions
 *
 * \Author HOL7HC
 * \Status done
 * \Req SysRS_1147 \Req SysRS_1149
 * \Reviewer HTR1HC
 * \Origin Google
 */
// Tests that ACTION_P can define a parameterized action.
ACTION_P(PlusNew, n) { return arg0 + n; }

// Tests that the body of ACTION_P can reference the argument types and the
// parameter type.
ACTION_P(TypedPlus, n) {
  arg0_type t1 = arg0;
  n_type t2 = n;
  return t1 + t2;
}

// Tests that we can use ACTION_P() to define actions overloaded on the number
// of parameters.
ACTION_P(OverloadedAction, default_value) {
  return arg0 ? arg1 : default_value;
}

// Tests that an ACTION_P() action can be explicitly instantiated with
// reference-typed parameters.
ACTION_P(Plus1, x) { return x; }

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1147 \Req SysRS_1148 \Req SysRS_1149 \Req SysRS_1151
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | ActionPMacroTest.001 |
| :---------- | :------------------- |
| Author      | Ho Tuan Linh         |
| Last Change | 20.07.2021           |
| Review      | HTR1HC, 10.08.2021   |

 * Test gmock's ACTION_P() functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-Mock is derived from a class.
 * - <b>Test-Goal:</b>
 * 	-Verify that gmocks can work with "self-defined" gmock-actions.
 * - <b>Test-Steps:</b>
 * 	-Call self-defined Actions such as:
 * 		+ Tests that ACTION_P can define a parameterized action.
 * 		+ Tests that the body of ACTION_P can reference the argument
types and the parameter type.
 * 		+ Tests that we can use ACTION_P() to define actions overloaded
on the number of parameters.
 * 		+ Tests that an ACTION_P() action can be explicitly instantiated
with reference-typed parameters.
 * 	-Check the results of the defined actions
 * - <b>Expected Result:</b>
 *  - PASSED.
 *  \latexonly \newpage \endlatexonly
 */
TEST(ActionPMacroTest, 001P) {
  // Defines Parameterized Action
  Action<int(int m, bool t)> a = PlusNew(9);
  EXPECT_EQ(10, a.Perform(std::make_tuple(1, true)));

  // Can Reference Argument And Parameter Types
  Action<int(char m, bool t)> a2 = TypedPlus(9);
  EXPECT_EQ(10, a2.Perform(std::make_tuple(Char(1), true)));

  // Can Define Overloaded Actions
  using MyAction = Action<const char *(bool, const char *)>;
  const MyAction a3 = OverloadedAction("hi");
  EXPECT_STREQ("hi", a3.Perform(std::make_tuple(false, CharPtr("world"))));
  EXPECT_STREQ("world", a3.Perform(std::make_tuple(true, CharPtr("world"))));

  // Can Explicitly Instantiate With Reference Types
  int x = 1;
  const std::tuple<> empty = std::make_tuple();

  Action<int()> a4 = Plus1<int &>(x);
  EXPECT_EQ(1, a4.Perform(empty));
}

/** \brief
 * This is a method for checking self-defined actions
 *
 * \Author HOL7HC
 * \Status done
 * \Req SysRS_1147 \Req SysRS_1149
 * \Reviewer HTR1HC
 * \Origin Google
 */
// Tests that we can use ACTION*() to define actions overloaded on the number of
// parameters.
ACTION_P2(OverloadedAction, true_value, false_value) {
  return arg0 ? true_value : false_value;
}

// Tests that the action body can promote the parameter types.
ACTION_P2(PadArgument, prefix, suffix) {
  // The following lines promote the two parameters to desired types.
  std::string prefix_str(prefix);
  char suffix_char = static_cast<char>(suffix);
  return prefix_str + arg0 + suffix_char;
}

// Tests that an ACTION_P*() action can be explicitly instantiated with
// reference-typed parameters.
ACTION_P2(Plus2New, x, y) { return x + y; }

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1147 \Req SysRS_1148 \Req SysRS_1150 \Req SysRS_1151
 * \Reviewer HTR1HC
 * \Origin Google_Modified
 *
 * \hideinitializer

| Testobject  | ActionP2MacroTest.001 |
| :---------- | :-------------------- |
| Author      | Ho Tuan Linh          |
| Last Change | 21.07.2021            |
| Review      | HTR1HC, 10.08.2021    |

 * Test gmock's ACTION_P2() functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-Mock is derived from a class.
 * - <b>Test-Goal:</b>
 * 	-Verify that gmocks can work with "self-defined" gmock-actions.
 * - <b>Test-Steps:</b>
 * 	-Call self-defined Actions such as:
 * 		+ Tests that we can use ACTION_P2() to define actions overloaded
on the number of parameters.
 * 		+ Tests that the action body can promote the parameter types.
 * 		+ Tests that an ACTION_P2() action can be explicitly
instantiated with reference-typed parameters.
 * 	-Check the results of the defined actions
 * - <b>Expected Result:</b>
 *  - PASSED.
 *  \latexonly \newpage \endlatexonly
 */
TEST(ActionP2MacroTest, 001P) {
  // Can Define Overloaded Actions
  using MyAction = Action<const char *(bool, const char *)>;
  const MyAction a = OverloadedAction("hi", "you");
  EXPECT_STREQ("hi", a.Perform(std::make_tuple(true, CharPtr("world"))));
  EXPECT_STREQ("you", a.Perform(std::make_tuple(false, CharPtr("world"))));

  // Simple Type Promotion
  Action<std::string(const char *)> no_promo =
      PadArgument(std::string("foo"), 'r');
  Action<std::string(const char *)> promo =
      PadArgument("foo", static_cast<int>('r'));
  EXPECT_EQ("foobar", no_promo.Perform(std::make_tuple(CharPtr("ba"))));
  EXPECT_EQ("foobar", promo.Perform(std::make_tuple(CharPtr("ba"))));

  // Can Explicitly Instantiate With Reference Types
  int x = 1, y = 2;
  const std::tuple<> empty = std::make_tuple();
  Action<int()> a1 = Plus1<int &>(x);
  a1 = Plus2New<const int &, int &>(x, y);
  EXPECT_EQ(3, a1.Perform(empty));
}

/** \brief
 * This is a method for checking self-defined actions
 *
 * \Author HOL7HC
 * \Status done
 * \Req SysRS_1147 \Req SysRS_1222
 * \Reviewer HTR1HC
 * \Origin Google
 */
// Tests that ACTION_TEMPLATE works when there is no value parameter.
ACTION_TEMPLATE(CreateNew, HAS_1_TEMPLATE_PARAMS(typename, T),
                AND_0_VALUE_PARAMS()) {
  return new T;
}

// Tests that ACTION_TEMPLATE works when there are value parameters.
ACTION_TEMPLATE(CreateNew, HAS_1_TEMPLATE_PARAMS(typename, T),
                AND_1_VALUE_PARAMS(a0)) {
  return new T(a0);
}

// Tests that ACTION_TEMPLATE works for integral template parameters.
ACTION_TEMPLATE(MyDeleteArg, HAS_1_TEMPLATE_PARAMS(int, k),
                AND_0_VALUE_PARAMS()) {
  delete std::get<k>(args);
}

// Resets a bool variable in the destructor.
class BoolResetter {
public:
  explicit BoolResetter(bool *value) : value_(value) {}
  ~BoolResetter() { *value_ = false; }

private:
  bool *value_;
};

// Tests that ACTION_TEMPLATES works for template template parameters.
ACTION_TEMPLATE(ReturnSmartPointer,
                HAS_1_TEMPLATE_PARAMS(template <typename Pointee> class,
                                      Pointer),
                AND_1_VALUE_PARAMS(pointee)) {
  return Pointer<pointee_type>(new pointee_type(pointee));
}

// Tests that ACTION_TEMPLATE works for 10 template parameters.
template <typename T1, typename T2, typename T3, int k4, bool k5,
          unsigned int k6, typename T7, typename T8, typename T9>
struct GiantTemplate {
public:
  explicit GiantTemplate(int a_value) : value(a_value) {}
  int value;
};

ACTION_TEMPLATE(ReturnGiant,
                HAS_10_TEMPLATE_PARAMS(typename, T1, typename, T2, typename, T3,
                                       int, k4, bool, k5, unsigned int, k6,
                                       class, T7, class, T8, class, T9,
                                       template <typename T> class, T10),
                AND_1_VALUE_PARAMS(value)) {
  return GiantTemplate<T10<T1>, T2, T3, k4, k5, k6, T7, T8, T9>(value);
}

// Tests that ACTION_TEMPLATE works for 10 value parameters.
ACTION_TEMPLATE(ReturnSum, HAS_1_TEMPLATE_PARAMS(typename, Number),
                AND_10_VALUE_PARAMS(v1, v2, v3, v4, v5, v6, v7, v8, v9, v10)) {
  return static_cast<Number>(v1) + v2 + v3 + v4 + v5 + v6 + v7 + v8 + v9 + v10;
}

/** @brief
 *
 * \Author HOL7HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1147 \Req SysRS_1148 \Req SysRS_1222 \Req SysRS_1223 \Req
SysRS_1224
 * \Reviewer HTR1HC
 * \Origin Google
 *
 * \hideinitializer

| Testobject  | ActionTemplateTest.001 |
| :---------- | :--------------------- |
| Author      | Ho Tuan Linh           |
| Last Change | 26.07.2021             |
| Review      | HTR1HC, 10.08.2021     |

 * Test gmock's ACTION_TEMPLATE(), AND_n_VALUE_PARAMS() and
HAS_m_TEMPLATE_PARAMS()  functionality
 * Sometimes you want to give an action explicit template parameters that cannot
be inferred from its value parameters.
 * ACTION_TEMPLATE() supports that and can be viewed as an extension to ACTION()
and ACTION_P*().
 *
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-Mock is derived from a class.
 * - <b>Test-Goal:</b>
 * 	-Verify that gmocks can work with "self-defined" gmock-actions.
 * 	-Verify that "self-defined" gmock-actions can call template parameters
and value parameters
 *   from API HAS_m_TEMPLATE_PARAMS and AND_n_VALUE_PARAMS.
 * - <b>Test-Steps:</b>
 * 	-Call self-defined Actions such as:
 * 		+ Tests that ACTION_TEMPLATE works when there is no value
parameter.
 * 		+ Tests that ACTION_TEMPLATE works when there are value
parameters.
 * 		+ Tests that ACTION_TEMPLATE works for integral template
parameters.
 * 		+ Tests that ACTION_TEMPLATE works for template template
parameters.
 * 		+ Tests that ACTION_TEMPLATE works for 10 template parameters.
 * 		+ Tests that ACTION_TEMPLATE works for 10 value parameters.
 * 	-Check the results of the defined actions
 * - <b>Expected Result:</b>
 *  - PASSED.
 *  \latexonly \newpage \endlatexonly
 */
TEST(ActionTemplateTest, 001P) {
  // Works WithoutValue Param
  const Action<int *()> a = CreateNew<int>();
  int *p = a.Perform(std::make_tuple());
  delete p;

  // Works With Value Params
  const Action<int *()> a1 = CreateNew<int>(42);
  int *p1 = a1.Perform(std::make_tuple());
  EXPECT_EQ(42, *p1);
  delete p1;

  // Works For Integral Template Params
  const Action<void(int *, BoolResetter *)> a2 = MyDeleteArg<1>();
  int n = 0;
  bool b = true;
  auto *resetter = new BoolResetter(&b);
  a2.Perform(std::make_tuple(&n, resetter));
  EXPECT_FALSE(b); // Verifies that resetter is deleted.

  // Works For Template Template Parameters
  const Action<std::shared_ptr<int>()> a3 =
      ReturnSmartPointer<std::shared_ptr>(42);
  std::shared_ptr<int> p2 = a3.Perform(std::make_tuple());
  EXPECT_EQ(42, *p2);

  // Works For 10 Template Parameters
  using Giant = GiantTemplate<std::shared_ptr<int>, bool, double, 5, true, 6,
                              char, unsigned, int>;
  const Action<Giant()> a4 = ReturnGiant<int, bool, double, 5, true, 6, char,
                                         unsigned, int, std::shared_ptr>(42);
  Giant giant = a4.Perform(std::make_tuple());
  EXPECT_EQ(42, giant.value);

  // Works For 10 Value Parameters
  const Action<int()> a5 = ReturnSum<int>(1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
  EXPECT_EQ(55, a5.Perform(std::make_tuple()));
}
