#include "matchers.hpp"

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1088
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MultiargumentMatchers.AllArgs001          |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 28.11.2018                                |



 * Test MultiargumentMatchers Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock class defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher AllArgs(m) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock class object
 *      - Check whether all arguments are greater equal 0
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MultiargumentMatchers, AllArgs001P) {
  MockTestClass mock_object;
  ON_CALL(mock_object, passMultiargs(0, 0)).With(AllArgs(Ge()));
  mock_object.passMultiargs(3, 4);
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1088
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MultiargumentMatchers.AllArgs002          |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 28.11.2018                                |



 * Test MultiargumentMatchers Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Mock class defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher AllArgs(m) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock class object
 *      - Check whether all arguments of the called mock method matches the
matcher (all arguments are greater than 0)
 *      Note: The test is outcommented, because otherwise it is wrong
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(MultiargumentMatchers, AllArgs002F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, passMultiargs(0, 0)).With(AllArgs(Gt()));
  mock_object.passMultiargs(-2, -1);
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1089, \Req SysRS_1085
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MultiargumentMatchers.Args001             |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 28.11.2018                                |



 * Test MultiargumentMatchers Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Args<N1, N2, ..., Nk>(m) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define a tuple with different types and values
 *      - Check whether tuple values match the matcher (first entry is higher
than the second entry)
 *      - Check whether tuple values match the matcher (second entry is lower
than the forth entry)
 *      - Check whether tuple values match the matcher (third entry is equal to
the third entry)
 *      - Check whether tuple values match the matcher (first entry is not
higher than the first entry)
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MultiargumentMatchers, Args001P) {
  const std::tuple<short, int, char, float> test_tuple(7, 3, 'a', 5.0f);

  EXPECT_THAT(test_tuple, (Args<0, 1>(Ge())));
  EXPECT_THAT(test_tuple, (Args<1, 3>(Le())));
  EXPECT_THAT(test_tuple, (Args<2, 2>(Eq())));
  EXPECT_THAT(test_tuple, Not(Args<1, 1>(Ne())));
}
