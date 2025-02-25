#include "matchers.hpp"

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1094
* \Reviewer DST
*
* \hideinitializer

| Testobject            | AdaptersForMatchers.MatcherCast001        |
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
 * 	- Check whether matcher MatcherCast<T>(m) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define an Eq() matcher for the double type
 * 	- Cast the double type matcher to int type matcher
 * 	- Check whether the expected int value matches the matcher
 * 	- Check whether a not expected int value does not match the matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(AdaptersForMatchers, MatcherCast001P) {

  Matcher<double> md = Eq(7.0);
  Matcher<int> mi = MatcherCast<int>(md);

  EXPECT_TRUE(mi.Matches(7));
  EXPECT_FALSE(mi.Matches(3));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1095
* \Reviewer DST
*
* \hideinitializer

| Testobject            | AdaptersForMatchers.SafeMatcherCast001    |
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
 * 	- Check whether matcher SafeMatcherCast<T>(m) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define an Eq() matcher for the double type
 * 	- Cast the double type matcher to a float type matcher (compatible
types)
 * 	- Check whether the expected int value matches the matcher
 * 	- Check whether a not expected int value does not match the matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(AdaptersForMatchers, SafeMatcherCast001P) {

  Matcher<double> md = DoubleEq(7.0);
  Matcher<float> mf = SafeMatcherCast<float>(md);
  EXPECT_TRUE(mf.Matches(7.0f));
  EXPECT_FALSE(mf.Matches(3.0f));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1096
* \Reviewer DST
*
* \hideinitializer

| Testobject            | AdaptersForMatchers.Truly001              |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 27.11.2018                                |


 * Test String Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Used function "isEven" is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Truly(predicate) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define a matcher using a function by means of keyword "Truly"
 * 	- Check whether the matcher provides the expected result of the function
"true", using suitable argument
 * 	- Check whether the matcher provides the expected result of the function
"false", using suitable argument
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(AdaptersForMatchers, Truly001P) {

  Matcher<int> m = Truly(f_isEven);
  EXPECT_TRUE(m.Matches(2));
  EXPECT_FALSE(m.Matches(3));
}
