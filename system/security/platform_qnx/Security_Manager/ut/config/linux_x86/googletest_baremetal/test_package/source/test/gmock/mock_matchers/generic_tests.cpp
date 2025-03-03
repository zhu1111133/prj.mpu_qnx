#include "matchers.hpp"

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1029
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Eq001 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 15.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Eq() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument shall have a certain value
 * 	- Call mock method with the expected argument value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Eq001P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Eq(7)));
  mock_object.setValue(7);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1029
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Eq002 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 15.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Eq() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument shall have a certain value
 * 	- Call mock method with a value unequal to the expected argument value
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Eq002F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(7));
  mock_object.setValue(0);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1034
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Ne001 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 15.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Ne() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument shall be unequal to certain value
 * 	- Call mock method with the argument value different from that value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Ne001P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Ne(7)));

  mock_object.setValue(0);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1034
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Ne002 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 15.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Ne() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument shall be unequal to certain value
 * 	- Call mock method with the argument value matches the defined value
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Ne002F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Ne(7)));

  mock_object.setValue(7);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1030
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Ge001 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 15.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Ge() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument shall be greater or equal to
certain value
 * 	- Call mock method with the argument value equals the defined value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Ge001P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Ge(7)));
  mock_object.setValue(7);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1030
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Ge002 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 15.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Ge() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument shall be greater or equal to
certain value
 * 	- Call mock method with the argument value which is greater than the
defined value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Ge002P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Ge(7)));
  mock_object.setValue(8);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1030
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Ge003 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 15.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Ge() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument shall be greater or equal to
certain value
 * 	- Call mock method with the argument value which is smaller than the
defined value
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Ge003F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Ge(7)));
  mock_object.setValue(6);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1031
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Gt001 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 15.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Gt() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument shall be greater than a certain
value
 * 	- Call mock method with the argument value which is greater than the
defined value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Gt001P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Gt(7)));
  mock_object.setValue(8);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1031
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Gt002 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 15.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Gt() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument shall be greater than a certain
value
 * 	- Call mock method with the argument value equals the defined value
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Gt002F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Gt(7)));
  mock_object.setValue(7);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1031
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Gt003 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 15.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Gt() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument shall be greater than a certain
value
 * 	- Call mock method with the argument value which is smaller than the
defined value
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Gt003F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Gt(7)));
  mock_object.setValue(6);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1032
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Le001 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 19.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Le() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument shall be less or equal to a
certain value
 * 	- Call mock method with the argument value which equals the defined
value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Le001P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Le(7)));
  mock_object.setValue(7);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1032
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Le002 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 19.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Le() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument shall be less or equal to a
certain value
 * 	- Call mock method with the argument value which is smaller than the
defined value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Le002P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Le(7)));
  mock_object.setValue(6);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1032
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Le003 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 19.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Le() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument shall be less or equal to a
certain value
 * 	- Call mock method with the argument value which is greater than the
defined value
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Le003F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Le(7)));
  mock_object.setValue(8);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1033
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Lt001 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 19.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Lt() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument value shall be smaller than a
certain value
 * 	- Call mock method with the argument value which is smaller than the
defined value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Lt001P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Lt(7)));
  mock_object.setValue(6);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1033
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Lt002 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 19.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Lt() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument value shall be smaller than a
certain value
 * 	- Call mock method with the argument value which equals the defined
value
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Lt002F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Lt(7)));
  mock_object.setValue(7);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1033
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Lt003 |
| :---------- | :---------------------- |
| Author      | R.Brandner              |
| Last Change | 19.11.2018              |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Lt() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: passed argument value shall be smaller than a
certain value
 * 	- Call mock method with the argument value which is greater than the
defined value
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Lt003F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(Lt(7)));
  mock_object.setValue(8);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1035
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.IsNull001 |
| :---------- | :-------------------------- |
| Author      | R.Brandner                  |
| Last Change | 19.11.2018                  |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher IsNull() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Create a null pointer
 * 	- Define expectation: passed argument shall be null pointer
 * 	- Call mock method with a null pointer as argument
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, IsNull001P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, pass_by_pointer(IsNull()));
  mock_object.pass_by_pointer(nullptr);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1035
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.IsNull002 |
| :---------- | :-------------------------- |
| Author      | R.Brandner                  |
| Last Change | 19.11.2018                  |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher IsNull() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Create a valid pointer
 * 	- Define expectation: passed argument shall be null pointer
 * 	- Call mock method with a valid pointer as argument
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, IsNull002F) {
  MockTestClass mock_object;
  int var = 77;
  int *ptr = &var;
  EXPECT_CALL(mock_object, pass_by_pointer(IsNull()));
  mock_object.pass_by_pointer(ptr);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1036
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.NotNull001 |
| :---------- | :--------------------------- |
| Author      | R.Brandner                   |
| Last Change | 19.11.2018                   |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher NotNull() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Create a valid pointer
 * 	- Define expectation: passed argument shall not be null pointer
 * 	- Call mock method with a valid pointer as argument
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, NotNull001P) {
  MockTestClass mock_object;
  int var = 42;
  int *ptr = &var;
  EXPECT_CALL(mock_object, pass_by_pointer(NotNull()));
  mock_object.pass_by_pointer(ptr);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1036
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.NotNull002 |
| :---------- | :--------------------------- |
| Author      | R.Brandner                   |
| Last Change | 19.11.2018                   |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class and from it derived mock class are defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher NotNull() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Create a null pointer
 * 	- Define expectation: passed argument shall not be null pointer
 * 	- Call mock method with a pointer as argument
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, NotNull002F) {
  MockTestClass mock_object;
  int *ptr = NULL;
  EXPECT_CALL(mock_object, pass_by_pointer(NotNull()));
  mock_object.pass_by_pointer(ptr);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1039
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.Ref001 |
| :---------- | :----------------------- |
| Author      | R.Brandner               |
| Last Change | 19.11.2018               |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- In the test class the method defined which passes the argument as
reference
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Ref(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define a variable
 * 	- Define expectation: method passes the variable as a reference
 * 	- Call mock method with the defined variable
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, Ref001P) {
  MockTestClass mock_object;
  int var = 42;
  EXPECT_CALL(mock_object, pass_by_reference(Ref(var)));
  mock_object.pass_by_reference(var);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1040
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.TypedEq001 |
| :---------- | :--------------------------- |
| Author      | R.Brandner                   |
| Last Change | 19.11.2018                   |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- In the test class the method defined which passes the argument as
reference
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher TypedEq<type>(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: Method is called by a certain value and type
 * 	- Call mock method with the defined value and type
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, TypedEq001P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(TypedEq<int>(7)));

  mock_object.setValue(7);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1040
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | GenericComparison.TypedEq002 |
| :---------- | :--------------------------- |
| Author      | R.Brandner                   |
| Last Change | 19.11.2018                   |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- In the test class the method defined which passes the argument as
reference
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher TypedEq<type>(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: Method is called by a certain value and type
 * 	- Call mock method with the defined type but different value
 * 	- Call mock method with the defined value but different type
 * - <b>Expected Result:</b>
 *  - FAIL
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(GenericComparison, TypedEq002F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setValue(TypedEq<int>(7)));
  mock_object.setValue(6);
  EXPECT_CALL(mock_object, setValue(TypedEq<int>(7)));
  mock_object.setValue(7);
}
