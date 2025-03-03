#include "matchers.hpp"

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1097
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MatchersAsPredicates.Matches001           |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 27.11.2018                                |


 * Test String Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Matches(m)(value) works as expected
 * - <b>Test-Steps:</b>
 * 	- Check whether the provided value matches the matcher
 * 	- Check whether the provided value does not match the matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MatchersAsPredicates, Matches001P) {
  EXPECT_TRUE(Matches(Ge(0))(1));
  EXPECT_FALSE(Matches(Ge(3))(1));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1098
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MatchersAsPredicates.ExplainMatchResult001|
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 27.11.2018                                |


 * Test String Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Used matcher is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher ExplainMatchResult(m, value, result_listener)
works as expected
 * - <b>Test-Steps:</b>
 *  - Instantiate the listeners
 * 	- Check whether the argument is even (use of self defined matcher)
 * 	- Check whether the listener provides information in the console
 * 	- Check whether the argument is not greater or equal to the defined
value value
 * 	- Check whether the listener provides information in the console
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MatchersAsPredicates, ExplainMatchResult001P) {
  StringMatchResultListener listener1, listener2;
  Matcher<int> m = ResultOf(f_isEven, Eq(1));
  EXPECT_TRUE(ExplainMatchResult(m, 6, &listener1));
  EXPECT_EQ("which is mapped by the given callable to 1" + OfType("int"), listener1.str());
  EXPECT_FALSE(ExplainMatchResult(Ge(7), 3, &listener2));
  EXPECT_EQ("", listener2.str());
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1099
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MatchersAsPredicates.Value001             |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 27.11.2018                                |


 * Test String Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Used function is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Value(value, m) works as expected
 * - <b>Test-Steps:</b>
 * 	- Check whether the matcher Value delivers "true" if the matcher matches
the provided value (using numbers)
 * 	- Check whether the matcher Value delivers "true" if the matcher matches
the provided value (using literals)
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MatchersAsPredicates, Value001P) {

  EXPECT_TRUE(Value(7, 7));
  EXPECT_TRUE(Value('a', 'a'));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1099
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MatchersAsPredicates.Value002             |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 27.11.2018                                |


 * Test String Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Used function is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Value(value, m) works as expected
 * - <b>Test-Steps:</b>
 * 	- Check whether the matcher Value delivers "false" if the matcher does
not match the provided value (using numbers)
 * 	- Check whether the matcher Value delivers "false" if the matcher does
not match the provided value (using literals)
 * 	- Check whether the matcher Value delivers "false" if the matcher does
not match the provided value (using return value of a function)
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MatchersAsPredicates, Value002P) {

  EXPECT_FALSE(Value(7, 3));
  EXPECT_FALSE(Value('a', 'b'));
  MockTestClass testObj;
  EXPECT_FALSE(Value(5, testObj.getValue()));
}
