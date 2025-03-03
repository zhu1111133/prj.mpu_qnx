#include "matchers.hpp"

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1027
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | Wildcard.An<type>_001 |
| :---------- | :-------------------- |
| Author      | R.Brandner            |
| Last Change | 14.11.2018            |

 * Test Wildcards of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check wildcard argument: "any value"
 * - <b>Test-Steps:</b>
 * 	- Define mock class object
 * 	- Define expectation: the called mock function can be called with any
value of the argument
 * 	- Call function with an arbitrary value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(Wildcard, Anyvalue001P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(_)).WillOnce(Return(true));
  EXPECT_EQ(mock_object.setValue(7), true);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1028
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | Wildcard.Anyvalueoftype001 |
| :---------- | :------------------------- |
| Author      | R.Brandner                 |
| Last Change | 14.11.2018                 |

 * Test Wildcards of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check wildcard argument: An<type> - any value of a certain type
 * - <b>Test-Steps:</b>
 * 	- Define the matcher with int type
 * 	- Check whether the matcher methches limits of the int values
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(Wildcard, Anyvalueoftype001P) {
  Matcher<int> m1 = An<int>();
  EXPECT_TRUE(m1.Matches(0));
  EXPECT_TRUE(m1.Matches(INT_MAX));
  EXPECT_TRUE(m1.Matches(INT_MIN));
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1028
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | Wildcard.Anyvalueoftype002 |
| :---------- | :------------------------- |
| Author      | R.Brandner                 |
| Last Change | 14.11.2018                 |

 * Test Wildcards of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check wildcard argument: An<type> - any value of a certain type
 * - <b>Test-Steps:</b>
 * 	- Define the matcher with int type
 * 	- Check whether the matcher matches out of limits integer values
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(Wildcard, Anyvalueoftype002P) {

  Matcher<int> m1 = An<int>();

  // This warning is going to happen and can not fix.
  EXPECT_TRUE(m1.Matches((INT_MAX) + 1));
  EXPECT_TRUE(m1.Matches((INT_MIN)-1));
}
