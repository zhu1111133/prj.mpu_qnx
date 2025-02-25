#include "matchers.hpp"

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1078, \Req SysRS_1079
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MemberMatchers.Key001                     |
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
 *  - Check if a map contains a given key
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MemberMatchers, Key001P) {
  pair<int, string> test_pair(7, "test");
  EXPECT_THAT(test_pair, Key(7));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1078, \Req SysRS_1079
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MemberMatchers.Key002                     |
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
 *  - Check if a map contains a given key
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MemberMatchers, Key002P) {
  map<string, int> test_map;
  test_map["arg_1"] = 1;
  test_map["arg_2"] = 2;
  test_map["arg_3"] = 3;

  EXPECT_THAT(test_map, Contains(Key("arg_3")));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1078, \Req SysRS_1079
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MemberMatchers.Key003                     |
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
 *  - Check if a map contains a given key
 * - <b>Expected Result:</b>
 *  - Fail
 *  \latexonly \newpage \endlatexonly
 */
TEST(MemberMatchers, Key003F) {
  pair<int, string> test_pair(7, "test");
  EXPECT_THAT(test_pair, Key(9));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1077
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MemberMatchers.Field001                   |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 28.11.2018                                |



 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Field(&class::field, m) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate a struct object.
 * 	- Define two Field matchers (one with description name) that expect a
certain value for a struct entry
 * 	- Check whether the defined Field matchers match the instantiated object
 * 	- Change the struct variable to another value
 * 	- Check whether the defined Field matchers do not match match the
instantiated object anymore
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MemberMatchers, Field001P) {
  testStruct_t testStruct;
  Matcher<testStruct_t> m_struct = Field(&testStruct_t::i_var, Eq(3));
  EXPECT_FALSE(m_struct.Matches(testStruct));
  testStruct.i_var = 7;
  EXPECT_FALSE(m_struct.Matches(testStruct));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1078
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MemberMatchers.Key001                     |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 28.11.2018                                |



 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher key(e) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define a test pair with key and value
 * 	- Check whether the defined key matches the pair entry
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MemberMatchers, Key0011P) {
  pair<int, string> test_pair(7, "test");
  EXPECT_THAT(test_pair, Key(7));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1078
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MemberMatchers.Key002                     |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 28.11.2018                                |



 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher key(e) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define a map with some key and values
 * 	- Check whether a previously defined key matches an antry in the map
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MemberMatchers, Key0021P) {
  map<string, int> test_map;
  test_map["arg_1"] = 1;
  test_map["arg_2"] = 2;
  test_map["arg_3"] = 3;

  EXPECT_THAT(test_map, Contains(Key("arg_3")));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1078
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MemberMatchers.Key003                     |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 28.11.2018                                |



 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher key(e) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define a test pair with key and value
 * 	- Check whether a key which was not defined matches an antry in the test
pair
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(MemberMatchers, Key0031F) {
  pair<int, string> test_pair(7, "test");
  EXPECT_THAT(test_pair, Key(9));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1079
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MemberMatchers.Pair001                    |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 28.11.2018                                |



 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Pair(m1,m2) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define a test pair with key and value
 * 	- Check whether matches the key and value matches the pair matcher
 * 	- Check if the pair matcher returns false when a wrong key is provided
 * 	- Check if the pair matcher returns false when a wrong value is provided
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MemberMatchers, Pair001P) {

  pair<int, string> test_pair(7, "test");

  EXPECT_THAT(test_pair, Pair(7, "test"));
  EXPECT_THAT(test_pair, Not(Pair(5, "test")));
  EXPECT_THAT(test_pair, Not(Pair(7, "fest")));
}

/** @brief A helper class for testing Properties
 * \Req SysRS_1080
 *
 */
class FieldHelper {
public:
  explicit FieldHelper(int a_field) : field_(a_field) {}
  int field() const { return field_; }
  int field_;
};

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1080
* \Reviewer DST
*
* \hideinitializer

| Testobject            | MemberMatchers.Property001                |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 28.11.2018                                |



 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Class with used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Property(&class::property, m) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate an object of the test class
 * 	- Define Property matchers and expect a certain value as a return value
 * 	- Check whether they match the return value of the method for the
instantiated object
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(MemberMatchers, Property001P) {
  FieldHelper obj(0);
  Matcher<const FieldHelper &> m = Property(&FieldHelper::field, Eq(0));
  EXPECT_TRUE(m.Matches(obj));
}
