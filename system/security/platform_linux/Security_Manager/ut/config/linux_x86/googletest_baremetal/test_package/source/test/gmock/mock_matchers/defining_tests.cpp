#include "matchers.hpp"

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1100
* \Reviewer DST
*
* \hideinitializer

| Testobject            | DefiningMatchers.MATCHER001               |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 27.11.2018                                |


 * Test String Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- A custom defined matcher is provided
 * 	- CUSTOM_MATCHER returns true
 * 	- CUSTOM_MATCHER returns false
 * - <b>Test-Goal:</b>
 * 	- Check whether a user defined matcher CUSTOM_MATCHER() works as
expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate a listener
 * 	- Check whether the matcher matches an even value
 * 	- Check whether the matcher does not matches an uneven value
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(DefiningMatchers, MATCHER001P) {
  StringMatchResultListener listener;
  const Matcher<int> m = CUSTOM_MATCHER();
  EXPECT_FALSE(m.Matches(7));
  EXPECT_TRUE(m.Matches(6));
}
