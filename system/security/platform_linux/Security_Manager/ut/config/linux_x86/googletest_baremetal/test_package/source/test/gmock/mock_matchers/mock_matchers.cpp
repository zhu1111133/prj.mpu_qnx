#include "matchers.hpp"

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1026 \Req SysRS_1106
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | Matchers.AssertThat001 |
| :---------- | :--------------------- |
| Author      | R.Brandner             |
| Last Change | 14.11.2018             |

 * Test of the GMock basic functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Defined class with the used methods 
 * - <b>Test-Goal:</b>
 * 	- Check whether a value matches the "matcher"
 * - <b>Test-Steps:</b>
 * 	- Define an object
 * 	- Set the private variable of the object
 * 	- Check whether the value of the set variable is within certain limits
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(Matchers, AssertThat001P) {
  MockTestClass obj;
  EXPECT_CALL(obj, getValue()).WillOnce(Return(7));
  ASSERT_THAT(obj.getValue(),
              AllOf(Ge(5), Le(10))); // returns a number in a range of 5-10
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1026 \Req SysRS_1106
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | Matchers.AssertThat002 |
| :---------- | :--------------------- |
| Author      | R.Brandner             |
| Last Change | 14.11.2018             |

 * Test of the GMock basic functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Defined class with the used methods
 * - <b>Test-Goal:</b>
 * 	- Check whether a value do not matches the "matcher" and generaits a
fatal error
 * - <b>Test-Steps:</b>
 * 	- Define an object
 * 	- Set the private variable of the object
 * 	- Check whether the value of the set variable exceeds certain limits
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(Matchers, AssertThat002F) {
  MockTestClass obj;
  EXPECT_CALL(obj, getValue()).WillOnce(Return(15));
  assert_abortion = true;
  ASSERT_THAT(obj.getValue(), AllOf(Ge(5), Le(10)));
  assert_abortion = false;
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1026
 * \Reviewer DST
 *
 * \hideinitializer


| Testobject  | Matchers.AssertThat003 |
| :---------- | :--------------------- |
| Author      | R.Brandner             |
| Last Change | 14.11.2018             |

 * Tests the function "ASSERT_THAT(value, matcher)", \n
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test Matchers.AssertThat002
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: ASSERT fail will abort Test
Case.
 * - <b>Test-Steps:</b>
 * 	- CHECK whether ASSERT statement aborts the test case.
 * - <b>Expected Result:</b>
 *  - PASS: assert_abortion is true.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(Matchers, AssertThat003P) { EXPECT_EQ(assert_abortion, true); }

using testing::_;
using testing::AnyNumber;
using testing::Ge;
using testing::InSequence;
using testing::NaggyMock;
using testing::Ref;
using testing::Return;
using testing::Sequence;
using testing::Value;

class MockFoo {
public:
  MockFoo() {}

  MOCK_METHOD3(Bar, char(const std::string &s, int i, double x));
  MOCK_METHOD2(Bar2, bool(int x, int y));
  MOCK_METHOD2(Bar3, void(int x, int y));

private:
  GTEST_DISALLOW_COPY_AND_ASSIGN_(MockFoo);
};

// BuiltInDefaultValueGetter<T, true>::Get() returns a
// default-constructed T value.  BuiltInDefaultValueGetter<T,
// false>::Get() crashes with an error.
//
// This primary template is used when kDefaultConstructible is true.
template <typename T, bool kDefaultConstructible>
struct BuiltInDefaultValueGetter {
  static T Get() { return T(); }
};

// BuiltInDefaultValue<T>::Get() returns the "built-in" default value
// for type T, which is NULL when T is a raw pointer type, 0 when T is
// a numeric type, false when T is bool, or "" when T is string or
// std::string.  In addition, in C++11 and above, it turns a
// default-constructed T value if T is default constructible.  For any
// other type T, the built-in default T value is undefined, and the
// function will abort the process.
//\cond
template <typename T> class BuiltInDefaultValue {
public:
  // This function returns true iff type T has a built-in default value.
  static bool Exists() { return ::std::is_default_constructible<T>::value; }

  static T Get() {
    return BuiltInDefaultValueGetter<
        T, ::std::is_default_constructible<T>::value>::Get();
  }
};
//\endcond

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1184
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | BuiltInDefaultValueTest.IsFalseForBoolP |
| :---------- | :-------------------------------------- |
| Author      | OD81HC                                  |
| Last Change | 14.07.2021                              |
| Review      | HTR1HC, 10.08.2021                      |

 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API EXPECT_FALSE is correct: pass on when
BuiltInDefaultValue<bool>::Get() returns false.
 * - <b>Test-Steps:</b>
 * 	- Tests the function EXPECT_FALSE(BuiltInDefaultValue<bool>::Get());
 *  - BuiltInDefaultValue<bool>::Get() returns false.
 * - <b>Expected Result:</b>
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */

// Tests that BuiltInDefaultValue<bool>::Get() returns false.
TEST(BuiltInDefaultValueTest, IsFalseForBoolP) {
  EXPECT_FALSE(BuiltInDefaultValue<bool>::Get());
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1184
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | BuiltInDefaultValueTest.IsFalseForBoolF |
| :---------- | :-------------------------------------- |
| Author      | OD81HC                                  |
| Last Change | 14.07.2021                              |
| Review      | HTR1HC, 10.08.2021                      |

 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API EXPECT_FALSE is correct: fail on when
BuiltInDefaultValue<T>::Get() compared with NULL returns true.
 * - <b>Test-Steps:</b>
 * 	- Tests the function EXPECT_FALSE(BuiltInDefaultValue<T>::Get() ==
NULL);
 *  - BuiltInDefaultValue<T>::Get() compared with NULL returns true.
 * - <b>Expected Result:</b>
 *  - FAILED

 *  \latexonly \newpage \endlatexonly
 */

// Tests that BuiltInDefaultValue<T>::Get() compared with NULL returns true.
TEST(BuiltInDefaultValueTest, IsFalseForBoolF) {
  EXPECT_FALSE(BuiltInDefaultValue<int *>::Get() == NULL);
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1185
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

 |Testobject   |BuiltInDefaultValueTest|
 |             | IsNullForPointerTypesP|
 | :---------- | :-------------------- |
 | Author      | OD81HC                |
 | Last Change | 14.07.2021            |
 | Review      | HTR1HC, 10.08.2021    |

 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API EXPECT_TRUE is correct: pass on when
BuiltInDefaultValue<T>::Get() compared with NULL returns true.
 * - <b>Test-Steps:</b>
 * 	- Tests the function EXPECT_TRUE(BuiltInDefaultValue<T>::Get() == NULL);
 *  - BuiltInDefaultValue<T>::Get() compared with NULL returns true.
 * - <b>Expected Result:</b>
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */

// Tests that BuiltInDefaultValue<T*>::Get() compared with NULL returns NULL.
TEST(BuiltInDefaultValueTest, IsNullForPointerTypesP) {
  EXPECT_TRUE(BuiltInDefaultValue<int *>::Get() == NULL);
  EXPECT_TRUE(BuiltInDefaultValue<const char *>::Get() == NULL);
  EXPECT_TRUE(BuiltInDefaultValue<void *>::Get() == NULL);
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1185
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

 |Testobject   |BuiltInDefaultValueTest|
 |             | ExistsForPointerTypesP|
 | :---------- | :-------------------- |
 | Author      | OD81HC                |
 | Last Change | 14.07.2021            |
 | Review      | HTR1HC, 10.08.2021    |

 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API EXPECT_TRUE is correct: pass on when
BuiltInDefaultValue<T>::Exists() returns true.
 * - <b>Test-Steps:</b>
 * 	- Tests the function EXPECT_TRUE(BuiltInDefaultValue<T>::Exists());
 *  - BuiltInDefaultValue<T>::Exists() returns true.
 * - <b>Expected Result:</b>
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */

// Tests that BuiltInDefaultValue<T*>::Exists() return true.
TEST(BuiltInDefaultValueTest, ExistsForPointerTypesP) {
  EXPECT_TRUE(BuiltInDefaultValue<int *>::Exists());
  EXPECT_TRUE(BuiltInDefaultValue<const char *>::Exists());
  EXPECT_TRUE(BuiltInDefaultValue<void *>::Exists());
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1185
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | BuiltInDefaultValueTest.IsTrueForBoolF |
| :---------- | :------------------------------------- |
| Author      | OD81HC                                 |
| Last Change | 14.07.2021                             |
| Review      | HTR1HC, 10.08.2021                     |

 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API EXPECT_TRUE is correct: fail on when
BuiltInDefaultValue<bool>::Get() returns false.
 * - <b>Test-Steps:</b>
 * 	- Tests the function EXPECT_TRUE(BuiltInDefaultValue<bool>::Get());
 *  - BuiltInDefaultValue<bool>::Get() returns false.
 * - <b>Expected Result:</b>
 *  - FAILED

 *  \latexonly \newpage \endlatexonly
 */

// Tests that BuiltInDefaultValue<bool>::Get() returns false.
TEST(BuiltInDefaultValueTest, IsTrueForBoolF) {
  EXPECT_TRUE(BuiltInDefaultValue<bool>::Get());
}

namespace testing {
namespace internal {
// Args<N1, N2, ..., Nk>(a_matcher) matches a tuple if the selected
// fields of it matches a_matcher.  C++ doesn't support default
// arguments for function templates, so we have to overload it.
template <typename InnerMatcher>
inline internal::ArgsMatcher<InnerMatcher> Args(const InnerMatcher &matcher) {
  return internal::ArgsMatcher<InnerMatcher>(matcher);
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1025
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | ArgsTest.AcceptsZeroTemplateArgP |
| :---------- | :------------------------------  |
| Author      | OD81HC                           |
| Last Change | 19.07.2021                       |
| Review      | HTR1HC, 10.08.2021               |

 * Tests the function "EXPECT_THAT(value, matcher)", \n
 * which return "TRUE", if function's "value" matches with the "matcher" and
"FAILED" if not.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None.
 * - <b>Test-Goal:</b>
 *      - Verify the function of the API is correct: pass on when "value" and
"matcher" are matched, fail otherwise. Use ZeroTemplate to check the matching
between it and a tuple (t).
 * - <b>Test-Steps:</b>
 *      - Call a function with "Zero Template Arg".
 *      - Check (tuple, ZeroTemplate) are matched or not.
 * - <b>Expected Result:</b>
 *  - Passed.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(ArgsTest, AcceptsZeroTemplateArgP) {
  const tuple<int, bool> t(5, true);
  EXPECT_THAT(t, Args<>(Eq(tuple<>())));
  EXPECT_THAT(t, Not(Args<>(Ne(tuple<>()))));
}

MATCHER(IsEven, "") { return (arg % 2) == 0; }

// Returns the description of the given matcher.
template <typename T> std::string Describe(const Matcher<T> &m) {
  stringstream ss;
  m.DescribeTo(&ss);
  return ss.str();
}

// Returns the reason why x matches, or doesn't match, m.
template <typename MatcherType, typename Value>
std::string Explain(const MatcherType &m, const Value &x) {
  stringstream ss;
  m.ExplainMatchResultTo(x, &ss);
  return ss.str();
}

// Returns the description of the negation of the given matcher.
template <typename T> string DescribeNegation(const Matcher<T> &m) {
  stringstream ss;
  m.DescribeNegationTo(&ss);
  return ss.str();
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1195
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MatcherMacroTest.MatcherP |
| :---------- | :------------------------ |
| Author      | OD81HC                    |
| Last Change | 23.07.2021                |
| Review      | HTR1HC, 10.08.2021        |

 * Test the MATCHER functionality, this API can be used as another logical
definition.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function MATCHER defines a
matcher `IsEven()` to match an even number.
 * - <b>Test-Steps:</b>
 * 	- Run tests MatcherMacroTest.MatcherP, where matcher IsEven() is
used.
 *  - Others API (EXPECT_TRUE, EXPECT_FALSE, EXPECT_EQ) check matcher's output.
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MatcherMacroTest, MatcherP) {
  const Matcher<int> m = IsEven();
  EXPECT_TRUE(m.Matches(6));
  EXPECT_FALSE(m.Matches(7));

  EXPECT_EQ("is even", Describe(m));
  EXPECT_EQ("not (is even)", DescribeNegation(m));
  EXPECT_EQ("", Explain(m, 6));
  EXPECT_EQ("", Explain(m, 7));
}

template <typename T>::std::string PrintToString(const T &value) {
  ::std::stringstream ss;
  internal::UniversalTersePrinter<T>::Print(value, &ss);
  return ss.str();
}

// This also tests that the description string can reference matcher
// parameters.
MATCHER_P2(EqSumOf, x, y,
           std::string(negation ? "doesn't equal" : "equals") + " the sum of " +
               PrintToString(x) + " and " + PrintToString(y)) {
  if (arg == (x + y)) {
    *result_listener << "OK";
    return true;
  } else {
    // Verifies that we can stream to the underlying stream of
    // result_listener.
    if (result_listener->stream() != NULL) {
      *result_listener->stream() << "diff == " << (x + y - arg);
    }
    return false;
  }
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1196
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MatcherMacroTest.MatcherP2P |
| :---------- | :-------------------------- |
| Author      | OD81HC                      |
| Last Change | 26.07.2021                  |
| Review      | HTR1HC, 10.08.2021          |

 * Test the MATCHER_P2 functionality, this API can be used as another logical
definition.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function MATCHER_P2 defines a
matcher `EqSumOf()` to check the equality of sum two integers with other one.
 * - <b>Test-Steps:</b>
 * 	- Run tests MatcherMacroTest.MatcherP2P, where matcher EqSumOf() is
used.
 *  - Other API (EXPECT_EQ) checks matcher's behaviour via Describe(matcher) and
DescribeNegation(matcher).
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */

// Tests that the matcher description can reference 'negation' and the
// matcher parameters.
TEST(MatcherMacroTest, MatcherP2P) {
  const Matcher<int> m2 = EqSumOf(5, 9);
  EXPECT_TRUE(m2.Matches(14));
  EXPECT_FALSE(m2.Matches(13));
  EXPECT_EQ("equals the sum of 5 and 9", Describe(m2));
  EXPECT_EQ("doesn't equal the sum of 5 and 9", DescribeNegation(m2));
}

// Tests that a simple MATCHER_P() definition works.

MATCHER_P(IsGreaterThan32And, n, "") { return arg > 32 && arg > n; }

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1197
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | MatcherMacroTest.MatcherPP |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 26.07.2021                 |
| Review      | HTR1HC, 10.08.2021         |

 * Test the MATCHER_P functionality, this API can be used as another logical
definition.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function MATCHER_P defines a
matcher `IsGreaterThan32And(intVal)` to compare intVal argument with two others
value.
 * - <b>Test-Steps:</b>
 * 	- Run tests MatcherMacroTest.MatcherPP, where matcher
IsGreaterThan32And(intVal) is used.
 *  - Others API (EXPECT_TRUE, EXPECT_FALSE, EXPECT_EQ) check matcher's output
and its behaviour via Describe(matcher) and DescribeNegation(matcher).
 * - <b>Expected Result:</b>
 *  - PASSED.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(MatcherMacroTest, MatcherPP) {
  const Matcher<int> m = IsGreaterThan32And(5);
  EXPECT_TRUE(m.Matches(36));
  EXPECT_FALSE(m.Matches(5));

  EXPECT_EQ("is greater than 32 and 5", Describe(m));
  EXPECT_EQ("not (is greater than 32 and 5)", DescribeNegation(m));
  EXPECT_EQ("", Explain(m, 36));
  EXPECT_EQ("", Explain(m, 5));
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1194
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AllOfTest.ScopedTraceP |
| :---------- | :--------------------- |
| Author      | OD81HC                 |
| Last Change | 22.07.2021             |
| Review      | HTR1HC, 10.08.2021     |

 * Test the extra logging functionality of an application, when sub-routine is
called from several places.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function SCOPED_TRACE used in
defined function which is used inside testcase,
 * 	when sub-routine is called from several places, API is used as an extra
logging, support print-out the message, filename, line number when failure.
 * - <b>Test-Steps:</b>
 * 	- Run tests AllOfTest.ScopedTraceP, where function AllOfMatches(_,_) is
used, and SCOPED_TRACE is used inside it.
 * 	- For the passed cases, manual review is needed but in the cases of
failure, console presents the log-trace.
 * - <b>Expected Result:</b>
 *  - PASSED. Defined conditions in AllOfMatches() are satisfied, manual review
required.
 *
 *  \latexonly \newpage \endlatexonly
 */
// Helper to allow easy testing of AllOf matchers with num parameters.
void AllOfMatches(int num, const Matcher<int> &m) {
  SCOPED_TRACE(Describe(m));
  EXPECT_TRUE(m.Matches(0));
  for (int i = 1; i <= num; ++i) {
    EXPECT_FALSE(m.Matches(i));
  }
  EXPECT_TRUE(m.Matches(num + 1));
}

// Tests that AllOf(m1, ..., mn) matches any value that matches all of
// the given matchers.
TEST(AllOfTest, ScopedTraceP) {
  Matcher<int> m;
  m = AllOf(Le(2), Ge(1));
  EXPECT_TRUE(m.Matches(1));
  EXPECT_TRUE(m.Matches(2));
  EXPECT_FALSE(m.Matches(0));
  EXPECT_FALSE(m.Matches(3));

  m = AllOf(Gt(0), Ne(1), Ne(2));
  EXPECT_TRUE(m.Matches(3));
  EXPECT_FALSE(m.Matches(2));
  EXPECT_FALSE(m.Matches(1));
  EXPECT_FALSE(m.Matches(0));

  m = AllOf(Gt(0), Ne(1), Ne(2), Ne(3));
  EXPECT_TRUE(m.Matches(4));
  EXPECT_FALSE(m.Matches(3));
  EXPECT_FALSE(m.Matches(2));
  EXPECT_FALSE(m.Matches(1));
  EXPECT_FALSE(m.Matches(0));

  m = AllOf(Ge(0), Lt(10), Ne(3), Ne(5), Ne(7));
  EXPECT_TRUE(m.Matches(0));
  EXPECT_TRUE(m.Matches(1));
  EXPECT_FALSE(m.Matches(3));

  // The following tests for varying number of sub-matchers. Due to the way
  // the sub-matchers are handled it is enough to test every sub-matcher once
  // with sub-matchers using the same matcher type. Varying matcher types are
  // checked for above.
  AllOfMatches(2, AllOf(Ne(1), Ne(2)));
  AllOfMatches(3, AllOf(Ne(1), Ne(2), Ne(3)));
  AllOfMatches(4, AllOf(Ne(1), Ne(2), Ne(3), Ne(4)));
  AllOfMatches(5, AllOf(Ne(1), Ne(2), Ne(3), Ne(4), Ne(5)));
  AllOfMatches(6, AllOf(Ne(1), Ne(2), Ne(3), Ne(4), Ne(5), Ne(6)));
  AllOfMatches(7, AllOf(Ne(1), Ne(2), Ne(3), Ne(4), Ne(5), Ne(6), Ne(7)));
  AllOfMatches(8,
               AllOf(Ne(1), Ne(2), Ne(3), Ne(4), Ne(5), Ne(6), Ne(7), Ne(8)));
  AllOfMatches(
      9, AllOf(Ne(1), Ne(2), Ne(3), Ne(4), Ne(5), Ne(6), Ne(7), Ne(8), Ne(9)));
  AllOfMatches(10, AllOf(Ne(1), Ne(2), Ne(3), Ne(4), Ne(5), Ne(6), Ne(7), Ne(8),
                         Ne(9), Ne(10)));
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1194
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | AllOfTest.ScopedTraceF |
| :---------- | :--------------------- |
| Author      | OD81HC                 |
| Last Change | 05.08.2021             |
| Review      | HTR1HC, 10.08.2021     |

 * Test the extra logging functionality of an application, when sub-routine is
called from several places.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function SCOPED_TRACE used in
defined function which is used inside testcase,
 * 	when sub-routine is called from several places, API is used as an extra
logging, support print-out the message, filename, line number when failure.
 * - <b>Test-Steps:</b>
 * 	- Run tests AllOfTest.ScopedTraceF, where function AllOfMatches(_,_) is
used, and SCOPED_TRACE is used inside it.
 * 	- For the passed cases, manual review is needed but in the cases of
failure, console presents the log-trace.
 * - <b>Expected Result:</b>
 *  - FAILED. Defined condition in AllOfMatches() is not satisfied, log-trace
shown.
 *
 *  \latexonly \newpage \endlatexonly
 */

// Tests that AllOf(m1, ..., mn) matches any value that matches all of
// the given matchers.
TEST(AllOfTest, ScopedTraceF) {
  Matcher<int> m;
  m = AllOf(Le(2), Ge(1));
  EXPECT_TRUE(m.Matches(1));
  EXPECT_TRUE(m.Matches(2));
  EXPECT_FALSE(m.Matches(0));
  EXPECT_FALSE(m.Matches(3));

  m = AllOf(Gt(0), Ne(1), Ne(2));
  EXPECT_TRUE(m.Matches(3));
  EXPECT_FALSE(m.Matches(2));
  EXPECT_FALSE(m.Matches(1));
  EXPECT_FALSE(m.Matches(0));

  m = AllOf(Gt(0), Ne(1), Ne(2), Ne(3));
  EXPECT_TRUE(m.Matches(4));
  EXPECT_FALSE(m.Matches(3));
  EXPECT_FALSE(m.Matches(2));
  EXPECT_FALSE(m.Matches(1));
  EXPECT_FALSE(m.Matches(0));

  m = AllOf(Ge(0), Lt(10), Ne(3), Ne(5), Ne(7));
  EXPECT_TRUE(m.Matches(0));
  EXPECT_TRUE(m.Matches(1));
  EXPECT_FALSE(m.Matches(3));

  // The following tests for varying number of sub-matchers. Due to the way
  // the sub-matchers are handled it is enough to test every sub-matcher once
  // with sub-matchers using the same matcher type. Varying matcher types are
  // checked for above.
  AllOfMatches(2, AllOf(Ne(1), Ne(2)));
  AllOfMatches(3, AllOf(Ne(1), Ne(2), Ne(3)));
  AllOfMatches(4, AllOf(Ne(1), Ne(2), Ne(3), Ne(4)));
  AllOfMatches(5, AllOf(Ne(1), Ne(2), Ne(3), Ne(4), Ne(5)));
  AllOfMatches(5, AllOf(Ne(1), Ne(2), Ne(3), Ne(4), Ne(5), Ne(6)));
  AllOfMatches(7, AllOf(Ne(1), Ne(2), Ne(3), Ne(4), Ne(5), Ne(6), Ne(7)));
  AllOfMatches(8,
               AllOf(Ne(1), Ne(2), Ne(3), Ne(4), Ne(5), Ne(6), Ne(7), Ne(8)));
  AllOfMatches(
      8, AllOf(Ne(1), Ne(2), Ne(3), Ne(4), Ne(5), Ne(6), Ne(7), Ne(8), Ne(9)));
  AllOfMatches(10, AllOf(Ne(1), Ne(2), Ne(3), Ne(4), Ne(5), Ne(6), Ne(7), Ne(8),
                         Ne(9), Ne(10)));
}

}; // namespace internal
}; // namespace testing

// AddFatalFailure() and AddNonfatalFailure() must be stand-alone
// functions (i.e. their definitions cannot be inlined at the call
// sites), or C++Builder won't compile the code.
static void AddFatalFailure() { FAIL() << "Expected fatal failure."; }

static void AddNonfatalFailure() {
  ADD_FAILURE() << "Expected non-fatal failure.";
}
enum FailureMode { FATAL_FAILURE, NONFATAL_FAILURE };
static void AddFailure(FailureMode failure) {
  if (failure == FATAL_FAILURE) {
    AddFatalFailure();
  } else {
    AddNonfatalFailure();
  }
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1230
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

 | Testobject  | ExpectFailureTest.ExpectFatalFailureOnAllThreadsF |
 | :---------- | :------------------------------------------------ |
 | Author      | OD81HC                                            |
 | Last Change | 02.08.2021                                        |
 | Review      | HTR1HC, 10.08.2021                                |

 * Only failures in the current thread are checked to determine the result of
 this
 * type of expectations. If 'statement' creates new threads, failures in these
 * threads are also ignored. Using EXPECT_FATAL_FAILURE_ON_ALL_THREADS to catch
 failures in other threads as
 * well.
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function works correct: API function
 EXPECT_FATAL_FAILURE_ON_ALL_THREADS used to catch failures in other threads,
 * 	which were created by a 'statement'.
 * - <b>Test-Steps:</b>
 * 	- Run tests ExpectFailureTest.ExpectFatalFailureOnAllThreadsF.
 *  - Expected fatal failure, but succeeds.
 *  - Expected fatal failure, but got a non-fatal failure.
 *  - Wrong message.
 * - <b>Expected Result:</b>
 *  - FAILED.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(ExpectFailureTest, ExpectFatalFailureOnAllThreadsF) {
  // Expected fatal failure, but succeeds.
  printf("(expecting 1 failure)\n");
  EXPECT_FATAL_FAILURE_ON_ALL_THREADS(SUCCEED(), "Expected fatal failure.");
  // Expected fatal failure, but got a non-fatal failure.
  printf("(expecting 1 failure)\n");
  EXPECT_FATAL_FAILURE_ON_ALL_THREADS(AddFailure(NONFATAL_FAILURE),
                                      "Expected non-fatal failure.");
  // Wrong message.
  printf("(expecting 1 failure)\n");
  EXPECT_FATAL_FAILURE_ON_ALL_THREADS(AddFailure(FATAL_FAILURE),
                                      "Some other fatal failure expected.");
}

/** @brief
 *
 * \Author NUD4HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1026
 * \Reviewer HTR1HC
 * \Origin Modified_Google
 *
 * \hideinitializer

| Testobject  | MatcherAssertionTest.004 |
| :---------- | :----------------------- |
| Author      | Nguyen Hoang Duy         |
| Last Change | 13.07.2021               |
| Review      | HTR1HC, 10.08.2021       |

 * Test ASSERT_THAT(expression, m) generates a fatal failure if the value of
expression doesn't match matcher m.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Check whether a value do not matches the "matcher" and generaits a
fatal error
 * - <b>Test-Steps:</b>
 *  - Tests that ASSERT_THAT() work when the value matches the matcher.
 *  - Tests that ASSERT_THAT() work when the value doesn't match the matcher.
 *  - Tests that ASSERT_THAT() work when the argument has a reference type.
 *  - Tests that ASSERT_THAT() work when when the matcher is monomorphic.
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(MatcherAssertionTest, 004P) {
  // 1
  ASSERT_THAT("Foo", EndsWith("oo"));
  EXPECT_THAT("Hello", StartsWith("Hell"));

  // 2
  static unsigned short n; // NOLINT
  n = 5;

  EXPECT_FATAL_FAILURE(ASSERT_THAT(n, Gt(10)), "Value of: n\n"
                                               "Expected: is > 10\n"
                                               "  Actual: 5" +
                                                   OfType("unsigned short"));
  // 3
  static int x;
  x = 0;
  EXPECT_FATAL_FAILURE(ASSERT_THAT(x, Not(Ref(x))),
                       "Value of: x\n"
                       "Expected: does not reference the variable @");
  // Tests the "Actual" part.
  EXPECT_FATAL_FAILURE(ASSERT_THAT(x, Not(Ref(x))),
                       "Actual: 0" + OfType("int") + ", which is located @");

  // 4
  Matcher<const char *> starts_with_he = StartsWith("he");
  ASSERT_THAT("hello", starts_with_he);

  Matcher<const std::string &> ends_with_ok = EndsWith("ok");
  ASSERT_THAT("book", ends_with_ok);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1025 \Req SysRS_1107
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | Matchers.ExpectThat001 |
| :---------- | :--------------------- |
| Author      | R.Brandner             |
| Last Change | 14.11.2018             |

 * Test of the GMock basic functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Defined class with the used methods
 * - <b>Test-Goal:</b>
 * 	- Check whether a value matches the "matcher"
 * - <b>Test-Steps:</b>
 * 	- Define an object
 * 	- Set the private variable of the object
 * 	- Check whether the value of the set variable is higher as certain value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(Matchers, ExpectThat001P) {
  MockTestClass obj;
  EXPECT_CALL(obj, getValue()).WillOnce(Return(7));
  EXPECT_THAT(obj.getValue(), Gt(5));
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1025 \Req SysRS_1107
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | Matchers.ExpectThat002 |
| :---------- | :--------------------- |
| Author      | R.Brandner             |
| Last Change | 14.11.2018             |

 * Test of the GMock basic functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Defined class with the used methods
 * - <b>Test-Goal:</b>
 * 	- Check whether a value matches the "matcher"
 * - <b>Test-Steps:</b>
 * 	- Define an object
 * 	- Set a the private variable of the object
 * 	- Check whether the value of the set variable is not higher as expected
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(Matchers, ExpectThat002F) {
  MockTestClass obj;
  EXPECT_CALL(obj, getValue()).WillOnce(Return(3));
  assert_abortion = true;
  EXPECT_THAT(obj.getValue(), Gt(5));
  assert_abortion = false;
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1026 \Req SysRS_1025
 * \Reviewer DST
 *
 * \hideinitializer


| Testobject            |Matchers.ExpectThat003                   |
| :------------------- 	| :---------------------------------------|
| Author               	| R.Brandner                              |
| Last Change          	| 14.11.2018                              |


 * Tests the function "EXPECT_THAT(value, matcher)", \n
 *
 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- Run test Matchers.ExpectThat002
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API is correct: EXPECT fail will not abort
the Test Case.
 * - <b>Test-Steps:</b>
 * 	- CHECK whether EXPECT statement does not abort the test case.
 * - <b>Expected Result:</b>
 *  - PASS: assert_abortion is false.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(Matchers, ExpectThat003P) { EXPECT_EQ(assert_abortion, false); }



// needs an argument
int tf(int a) { return a; }

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1081
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MatchingResultFunction.ResultOf001        |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Checks if each element matches a expected statement.
 * - <b>Test-Steps:</b>
 * 	- Instantiate two containers with some values
 *  - Check if matcher matches a function.
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MatchingResultFunction, ResultOf001P) {

  Matcher<int> matcher = ResultOf(tf, Ge(4));

  EXPECT_TRUE(matcher.Matches(4)); // 1 is the argument of tf function
  EXPECT_FALSE(matcher.Matches(2));
}
