#include "matchers.hpp"

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1054
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.MatchesRegex002            |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-None
 * - <b>Test-Goal:</b>
 * 	- Checks if gmock work with strings
 * - <b>Test-Steps:</b>
 * 	- Instantiate string
 *  - Check if string matches the expected regular expression
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, MatchesRegex002P) {
  const Matcher<const char *> m = MatchesRegex("a.*z");
  EXPECT_FALSE(m.Matches("abcza"));
  EXPECT_FALSE(m.Matches(nullptr));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1058
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.StrEqL001                  |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-None
 * - <b>Test-Goal:</b>
 * 	- Checks if gmock work with strings
 * - <b>Test-Steps:</b>
 * 	- Instantiate string
 *  - Check if strings are equal without consideration of camel case
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, StrEql001P) {
  Matcher<const string &> m = StrEq("This is a test!");
  EXPECT_TRUE(m.Matches("This is a test!"));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1058
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.StrEq002                   |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-None
 * - <b>Test-Goal:</b>
 * 	- Checks if gmock work with strings
 * - <b>Test-Steps:</b>
 * 	- Instantiate string
 *  - Check if strings are equal without consideration of camel case
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, StrEq1002P) {
  Matcher<const string &> m = StrEq("This is a test!");
  EXPECT_FALSE(m.Matches("This is a test"));
  EXPECT_FALSE(m.Matches("this is a test!"));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1059
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.StrNe001                   |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-None
 * - <b>Test-Goal:</b>
 * 	- Checks if gmock work with strings
 * - <b>Test-Steps:</b>
 * 	- Instantiate string
 *  - Check if strings are not equal without consideration of camel case
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, StrNe1001P) {
  Matcher<string> m = StrNe(string("Hello"));
  EXPECT_TRUE(m.Matches("hello"));
  EXPECT_FALSE(m.Matches("Hello"));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1059
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.StrNe002                   |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Container Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-None
 * - <b>Test-Goal:</b>
 * 	- Checks if gmock work with strings
 * - <b>Test-Steps:</b>
 * 	- Instantiate string
 *  - Check if strings are not equal without consideration of camel case
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, StrNe1002P) {
  Matcher<const char *> m = StrNe("Hello");
  EXPECT_TRUE(m.Matches(""));
  EXPECT_TRUE(m.Matches(nullptr));
  EXPECT_FALSE(m.Matches("Hello"));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1051
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.ContainsRegex001           |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 26.11.2018                                |


 * Test String Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher ContainsRegex(string) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: char string shall contain the literals 'e' and 't'
 * 	- Check whether the provided string("et") matches the matcher
 * 	- Check whether the provided string("test") matches the matcher
 * 	- Check whether the provided string(null pointer) matches the matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, ContainsRegex001P) {
  const Matcher<const char *> m = ContainsRegex(string("e.*t"));
  EXPECT_TRUE(m.Matches("et"));
  EXPECT_TRUE(m.Matches("test"));
  EXPECT_FALSE(m.Matches(nullptr));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1052
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.EndsWith001                |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 26.11.2018                                |


 * Test String Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher EndsWith(suffix) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: char string shall end with an empty string
 * 	- Check whether the provided string("") matches the matcher
 * 	- Check whether the provided string("Hi") matches the matcher
 * 	- Check whether the provided string(null pointer) matches the matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, EndsWith001P) {
  const Matcher<const char *> m = EndsWith("");
  EXPECT_TRUE(m.Matches(""));
  EXPECT_TRUE(m.Matches("Hi"));
  EXPECT_FALSE(m.Matches(nullptr));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1052
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.EndsWith002                |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 26.11.2018                                |


 * Test String Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher EndsWith(suffix) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: string shall end with the suffix "Hi"
 * 	- Check whether the provided string("") matches the matcher
 * 	- Check whether the provided string("test") matches the matcher
 * 	- Check whether the provided string("just a test") matches the matcher
 * 	- Check whether the provided string("Another test") matches the matcher
 * 	- Check whether the provided string("t") matches the matcher
 * 	- Check whether the provided string("test ") matches the matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, EndsWith002P) {
  const Matcher<const string &> m = EndsWith(std::string("test"));
  EXPECT_TRUE(m.Matches("test"));
  EXPECT_TRUE(m.Matches("just a test"));
  EXPECT_TRUE(m.Matches("Another test"));
  EXPECT_FALSE(m.Matches("t"));
  EXPECT_FALSE(m.Matches("test  "));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1053
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.HasSubstr001               |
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
 * 	- Check whether matcher HasSubstr(string) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: string shall contain a substring "a"
 * 	- Check whether the provided string("just a test") matches the matcher
 * 	- Check whether the provided string("pass") matches the matcher
 * 	- Check whether the provided string("error") matches the matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, HasSubstr001P) {
  const Matcher<string> m = HasSubstr("a");
  EXPECT_TRUE(m.Matches(std::string("just a test")));
  EXPECT_TRUE(m.Matches(std::string("pass")));
  EXPECT_FALSE(m.Matches(std::string("error")));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1053
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.HasSubstr002               |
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
 * 	- Check whether matcher HasSubstr(string) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: char string shall contain a substring "a"
 * 	- Check whether the provided string("just a test") matches the matcher
 * 	- Check whether the provided string("t at") does not match the matcher
 * 	- Check whether the provided string(null pointer) does not match the
matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, HasSubstr002P) {

  const Matcher<char *> m = HasSubstr("a");
  EXPECT_TRUE(m.Matches(const_cast<char *>("just a test")));
  EXPECT_TRUE(m.Matches(const_cast<char *>("t at")));
  EXPECT_FALSE(m.Matches(nullptr));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1053
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.HasSubstr003               |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 27.11.2018                                |


 * Test String Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	-
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher HasSubstr(string) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: char string shall contain an empty string
 * 	- Check whether the provided string("not empty") matches the matcher
 * 	- Check whether the provided string("") matches the matcher
 * 	- Check whether the provided string(null pointer) does not match the
matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, HasSubstr003P) {
  const Matcher<const char *> m_empty = HasSubstr("");
  EXPECT_TRUE(m_empty.Matches("not empty"));
  EXPECT_TRUE(m_empty.Matches(""));
  EXPECT_FALSE(m_empty.Matches(nullptr));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1054
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.MatchesRegex001            |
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
 * 	- Check whether matcher MatchesRegex(string) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: char string shall contain the regular expression
("a.*z")
 * 	- Check whether the provided string("az") matches the matcher
 * 	- Check whether the provided string("abcz") matches the matcher
 * 	- Check whether the provided string(null pointer) does not match the
matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, MatchesRegex001P) {

  const Matcher<const char *> m = MatchesRegex("a.*z");
  EXPECT_TRUE(m.Matches("az"));
  EXPECT_TRUE(m.Matches("abcz"));
  EXPECT_FALSE(m.Matches(nullptr));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1055
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.StartsWith001              |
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
 * 	- Check whether matcher StartsWith(prefix) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: string shall start with an empty string
 * 	- Check whether the provided string("test") matches the matcher
 * 	- Check whether the provided string("") matches the matcher
 * 	- Check whether the provided string(null pointer) does not match the
matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, StartsWith001P) {
  const Matcher<const char *> m = StartsWith(string(""));
  EXPECT_TRUE(m.Matches("test"));
  EXPECT_TRUE(m.Matches(""));
  EXPECT_FALSE(m.Matches(nullptr));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1055
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.StartsWith002              |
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
 * 	- Check whether matcher StartsWith(prefix) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: string shall start with a the prefix "This"
 * 	- Check whether the provided string("This") matches the matcher
 * 	- Check whether the provided string("This is just a test!") matches the
matcher
 * 	- Check whether the provided string("Thisis") matches the matcher
 * 	- Check whether the provided string("T") does not match the matcher
 * 	- Check whether the provided string(" This") does not match the matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, StartsWith002P) {
  const Matcher<const string &> m = StartsWith("This");
  EXPECT_TRUE(m.Matches("This"));
  EXPECT_TRUE(m.Matches("This is just a test!"));
  EXPECT_TRUE(m.Matches("Thisis"));
  EXPECT_FALSE(m.Matches("T"));
  EXPECT_FALSE(m.Matches(" This"));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1056
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.StrCaseEq001               |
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
 * 	- Check whether matcher StrCaseEq(string) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: string shall be equal to the string "Hello"
 * 	- Check whether the provided string("Hello") matches the matcher
 * 	- Check whether the provided string("hello") matches the matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, StrCaseEq001P) {
  Matcher<const char *> m = StrCaseEq(string("Hello"));
  EXPECT_TRUE(m.Matches("Hello"));
  EXPECT_TRUE(m.Matches("hello"));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1056
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.StrCaseEq002               |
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
 * 	- Check whether matcher StrCaseEq(string) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: string shall be equal to the string "Hello"
 * 	- Check whether the provided string("Hi")does not match the matcher
 * 	- Check whether the provided string(null pointer) does not match the
matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, StrCaseEq002P) {
  Matcher<const char *> m = StrCaseEq(string("Hello"));
  EXPECT_FALSE(m.Matches("Hi"));
  EXPECT_FALSE(m.Matches(nullptr));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1057
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.StrCaseNe001               |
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
 * 	- Check whether matcher StrCaseNe(string) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: string shall not be equal to the string"Test"
 * 	- Check whether the provided string("Fest") matches the matcher
 * 	- Check whether the provided string(null pointer)matches the matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, StrCaseNe001P) {
  Matcher<const char *> m = StrCaseNe("Test");
  EXPECT_TRUE(m.Matches("Fest"));
  EXPECT_TRUE(m.Matches(nullptr));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1057
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.StrCaseNe002               |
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
 * 	- Check whether matcher StrCaseNe(string) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: string shall not be equal to the string "Test"
 * 	- Check whether the provided string("Test") does not match the matcher
 * 	- Check whether the provided string("test") does not match the matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, StrCaseNe002P) {
  Matcher<const char *> m = StrCaseNe("Test");
  EXPECT_FALSE(m.Matches("Test"));
  EXPECT_FALSE(m.Matches("test"));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1058
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.StrEq001                   |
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
 * 	- Check whether matcher StrEq(string) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: string shall be equal to the string "This is a
test!" (case sensitive)
 * 	- Check whether the provided string("This is a test!") matches the
matcher
 * 	- Check whether the provided string("This is a test") does not match the
matcher
 * 	- Check whether the provided string("this is a test!") does not match
the matcher
 * 	- Check whether the provided string(null pointer) does not match the
matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, StrEq001P) {
  Matcher<const string &> m = StrEq("This is a test!");
  EXPECT_TRUE(m.Matches("This is a test!"));
  EXPECT_FALSE(m.Matches("This is a test"));
  EXPECT_FALSE(m.Matches("this is a test!"));
  // NC	  EXPECT_ANY_THROW(m.Matches(nullptr));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1059
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.StrNe001                   |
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
 * 	- Check whether matcher StrNe(string) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: string shall not be equal to the string "Test"
(case sensitive)
 * 	- Check whether the provided string("test") does not match the matcher
 * 	- Check whether the provided string("Test") matches the matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, StrNe001P) {
  Matcher<string> m = StrNe(string("Test"));
  EXPECT_TRUE(m.Matches("test"));
  EXPECT_FALSE(m.Matches("Test"));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1059
* \Reviewer DST
*
* \hideinitializer

| Testobject            | StringMatchers.StrNe002                   |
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
 * 	- Check whether matcher StrNe(string) works as expected
 * - <b>Test-Steps:</b>
 * 	- Define the matcher: char string shall not be equal to the string
"Test" (case sensitive)
 * 	- Check whether the provided string("") does not match the matcher
 * 	- Check whether the provided string(null pointer) does not match the
matcher
 * 	- Check whether the provided string("Test") matches the matcher
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(StringMatchers, StrNe002P) {
  Matcher<const char *> m = StrNe("Test");
  EXPECT_TRUE(m.Matches(""));
  EXPECT_TRUE(m.Matches(nullptr));
  EXPECT_FALSE(m.Matches("Test"));
}
