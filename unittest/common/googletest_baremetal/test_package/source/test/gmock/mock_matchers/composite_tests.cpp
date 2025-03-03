#include "matchers.hpp"

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1091
* \Reviewer DST
*
* \hideinitializer

| Testobject            | CompositeMatchers.AllOf001                |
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
 * 	- Check whether matcher AllOf(m1, m2, ..., mn) works as expected
 * - <b>Test-Steps:</b>
 * 	- Check whether the string matchers (multiple arguments for a matcher)
does match the provided string
 * 	- Check whether the numerical matchers (multiple arguments for a
matcher) does match the provided value
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(CompositeMatchers, AllOf001P) {
  EXPECT_THAT("this is a test", AllOf(StartsWith("this"), HasSubstr("a")));
  EXPECT_THAT(1, AllOf(Le(1), Ge(0)));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1091
* \Reviewer DST
*
* \hideinitializer

| Testobject            | CompositeMatchers.AllOf002                |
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
 * 	- Check whether matcher AllOf(m1, m2, ..., mn) works as expected
 * - <b>Test-Steps:</b>
 * 	- Check whether the string matchers (multiple arguments for a matcher)
does not match the provided string
 * 	- Check whether the numerical matchers (multiple arguments for a
matcher) does not match the provided value
 * - <b>Expected Result:</b>
 *  - FAIL
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(CompositeMatchers, AllOf002F) {
  EXPECT_THAT(
      "this is a test",
      AllOf(StartsWith("This"), EndsWith(string("test")), HasSubstr("a")));
  EXPECT_THAT(2, AllOf(Le(1), Ge(0)));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1092
* \Reviewer DST
*
* \hideinitializer

| Testobject            | CompositeMatchers.AnyOf001                |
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
 * 	- Check whether matcher AnyOf(m1, m2, ..., mn) works as expected
 * - <b>Test-Steps:</b>
 * 	- Check whether at least one of the string matchers (multiple arguments
for a matcher) match the provided string
 * 	- Check whether at least one of the numerical matchers (multiple
arguments for a matcher) match the provided value
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(CompositeMatchers, AnyOf001P) {
  EXPECT_THAT("this is a test", AnyOf(StartsWith("this"), HasSubstr("tat")));
  EXPECT_THAT(1, AnyOf(Le(1), Ge(0)));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1092
* \Reviewer DST
*
* \hideinitializer

| Testobject            | CompositeMatchers.AnyOf002                |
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
 * 	- Check whether matcher AnyOf(m1, m2, ..., mn) works as expected
 * - <b>Test-Steps:</b>
 * 	- Check whether none of the string matchers (multiple arguments for a
matcher) match the provided string
 * 	- Check whether none of the numerical matchers (multiple arguments for
a matcher) match the provided value
 * - <b>Expected Result:</b>
 *  - FAIL
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(CompositeMatchers, AnyOf002F) {
  EXPECT_THAT(
      "this is a test",
      AnyOf(StartsWith("This"), EndsWith(string("tes")), HasSubstr("tat")));
  EXPECT_THAT(2, AnyOf(Le(1), Ge(3)));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1093
* \Reviewer DST
*
* \hideinitializer

| Testobject            | CompositeMatchers.Not001                  |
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
 * 	- Check whether matcher Not(m) works as expected
 * - <b>Test-Steps:</b>
 * 	- Check whether the argument does not match the matcher
 * 	- Check whether the argument does not match the matcher (multiple
arguments combined)
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(CompositeMatchers, Not001P) {
  EXPECT_THAT(1, Not(Ge(3)));
  EXPECT_THAT(1, Not(AllOf(Le(1), Ge(3))));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1093
* \Reviewer DST
*
* \hideinitializer

| Testobject            | CompositeMatchers.Not002                  |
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
 * 	- Check whether matcher Not(m) works as expected
 * - <b>Test-Steps:</b>
 * 	- Check whether the argument does not match the matcher
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(CompositeMatchers, Not002F) { EXPECT_THAT(1, Not(Ge(1))); }
