#include "matchers.hpp"

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1101
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MatcherPMacroTest.MATCHERP001             |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 27.11.2018                                |


 * Test String Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- A custom defined matcher is provided
 * 	- CUSTOM_MATCHER returns true if the argument is divisible by the value
of parameter
 * 	- CUSTOM_MATCHER returns true if the argument is divisible by the value
of parameter
 * - <b>Test-Goal:</b>
 * 	- Check whether a user defined matcher CUSTOM_MATCHER_P() works as
expected
 * - <b>Test-Steps:</b>
 *  - Instantiate the custom Matcher with a certain modulo parameter
 * 	- Check whether the matcher matches the argument (argument divisible
without a rest)
 * 	- Check whether the matcher does not match (argument is not divisible
without a rest)
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(MatcherPMacroTest, MATCHERP001P) {

  Matcher<int> m = CUSTOM_MATCHER_P(3);

  EXPECT_TRUE(m.Matches(6));
  EXPECT_FALSE(m.Matches(7));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1102
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MatcherPMacroTest.MATCHERP2001         |
| :------------------- 	| :--------------------------------------|
| Author               	| R.Brandner                             |
| Last Change          	| 27.11.2018                             |


 * Test String Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- A custom defined matcher is provided
 * 	- CUSTOM_MATCHER returns true if the argument is within the limits
provided by the parameter values
 * 	- CUSTOM_MATCHER returns true if the argument exceeds the limits
provided by the parameter values
 * - <b>Test-Goal:</b>
 * 	- Check whether a user defined matcher CUSTOM_MATCHER_P2() works as
expected
 * - <b>Test-Steps:</b>
 *  - Instantiate the custom Matcher with a the boundary values
 * 	- Check whether the matcher matches the argument (argument is within the
limits)
 * 	- Check whether the matcher matches the argument (argument is equal to
the lower limit)
 * 	- Check whether the matcher matches the argument (argument is equal to
the higher limit)
 * 	- Check whether the matcher does not match (argument is not within the
limits)
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  - PASS
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(MatcherPMacroTest, MATCHERP2001P) {
  Matcher<int> m = CUSTOM_MATCHER_P2(3, 7);
  EXPECT_TRUE(m.Matches(5));
  EXPECT_FALSE(m.Matches(3));
  EXPECT_FALSE(m.Matches(7));
  EXPECT_FALSE(m.Matches(8));
}
