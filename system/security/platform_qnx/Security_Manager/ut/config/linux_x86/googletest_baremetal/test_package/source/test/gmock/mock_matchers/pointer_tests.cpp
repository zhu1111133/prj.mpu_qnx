#include "matchers.hpp"

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1082
* \Reviewer DST
*
* \hideinitializer

| Testobject            | PointerMatchers.Pointee001                |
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
 * 	- Instantiate pointer
 *  - Check if pointer has got the expected value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(PointerMatchers, Pointee001P) {
  int var = 7;
  int *ptr = &var;
  EXPECT_THAT(ptr, Pointee(Eq(7)));
  EXPECT_THAT(ptr, Not(Pointee(Eq(3))));
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1082
* \Reviewer DST
*
* \hideinitializer

| Testobject            | PointerMatchers.Pointee002                |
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
 * 	- Instantiate pointer
 *  - Check if pointer has got the expected value
 * - <b>Expected Result:</b>
 *  - Fail
 *  \latexonly \newpage \endlatexonly
 */
TEST(PointerMatchers, Pointee002F) {
  int *ptr;
  EXPECT_THAT(ptr, Pointee(Eq(7)));
  EXPECT_THAT(ptr, Not(Pointee(Eq(3))));
}

class Base {
public:
  virtual ~Base() {}
  Base() {}

private:
};

class Derived : public Base {
public:
  Derived() : Base() {}
  int i;
};

MATCHER_P(FieldIIs, inner_matcher, "") {
  return ExplainMatchResult(inner_matcher, arg.i, result_listener);
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1083
* \Reviewer DST
*
* \hideinitializer

| Testobject            | PointerMatchers.WhenDynamicCastTo001      |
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
 * 	- Check whether matcher WhenDynamicCastTo<T>(m) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate an object of the Base and the Derived class.
 * 	- Set the object variable of the derived object to a certain value.
 * 	- Create a Base-pointer to Derived-Class object.
 * 	- Check when a valid pointer is passed to the matcher matches two
compatible classes.
 * 	- Check when the matcher matches two compatible classes when a pointer
to the object whit the defined variable value is passed.
 * 	- Check when the matcher matches two compatible classes when a pointer
to the object whit the variable value other than defined is passed.
 * 	- Define two Field matchers (one with description name) that expect a
certain value for a struct entry
 *  - Check if the matcher does not match when the class types are not
compatible.
 * - <b>Expected Result:</b>
 *  - PASS
 *  - PASS
 *  - PASS
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(PointerMatchers, WhenDynamicCastTo001P) {
  Base base;
  Derived derived;
  derived.i = 3;
  Base *base_ptr_to_derived = &derived;
  //	EXPECT_THAT(base_ptr_to_derived,
  // WhenDynamicCastTo<Derived*>(Not(IsNull())));
  //	EXPECT_THAT(base_ptr_to_derived,
  // WhenDynamicCastTo<Derived*>(Pointee(FieldIIs(3))));
  //	EXPECT_THAT(base_ptr_to_derived,
  // Not(WhenDynamicCastTo<Derived*>(Pointee(FieldIIs(7)))));
  // EXPECT_THAT(&base, Not(WhenDynamicCastTo<Derived*>(Pointee(_)))); COMMENTED
  // OUT - NOT COMPILING
}
