#include "matchers.hpp"

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1042
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.DoubleEq001 |
| :---------- | :------------------------ |
| Author      | R.Brandner                |
| Last Change | 21.11.2018                |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher DoubleEq(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define double variable
 * 	- Define expectation: Method is called with a certain double value as
argument
 * 	- Call mock method with double value as argument
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, DoubleEq001P) {
  MockTestClass mock_object;
  double double_var = 7.0;
  EXPECT_CALL(mock_object, setDouble(DoubleEq(double_var)));

  mock_object.setDouble(double_var);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1042
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.DoubleEq002 |
| :---------- | :------------------------ |
| Author      | R.Brandner                |
| Last Change | 21.11.2018                |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher DoubleEq(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define char variable
 * 	- Define expectation: Method is called with a certain double value as
argument
 * 	- Call mock method with char value as argument
 * - <b>Expected Result:</b>
 *  - Pass
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, DoubleEq002P) {
  MockTestClass mock_object;
  char char_var = 'a';
  EXPECT_CALL(mock_object, setDouble(DoubleEq(char_var)));
  mock_object.setDouble(char_var);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1042
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.DoubleEq003 |
| :---------- | :------------------------ |
| Author      | R.Brandner                |
| Last Change | 21.11.2018                |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher DoubleEq(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define double variable and set it to a NaN value
 * 	- Define expectation: Method is called with a certain double value as
argument
 * 	- Call mock method with double variable but a NuN value as argument
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, DoubleEq003F) {
  MockTestClass mock_object;
  double nan = std::numeric_limits<double>::quiet_NaN();
  EXPECT_CALL(mock_object, setDouble(DoubleEq(nan)));

  mock_object.setDouble(nan);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1043
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.FloatEq001 |
| :---------- | :----------------------- |
| Author      | R.Brandner               |
| Last Change | 21.11.2018               |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher FloatEq(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define a float variable
 * 	- Define expectation: Method is called with a certain float value as
argument
 * 	- Call mock method with the defined float value as argument
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, FloatEq001P) {
  MockTestClass mock_object;
  float float_var = 7.0;
  EXPECT_CALL(mock_object, setFloat(FloatEq(float_var)));

  mock_object.setFloat(float_var);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1043
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.FloatEq002 |
| :---------- | :----------------------- |
| Author      | R.Brandner               |
| Last Change | 21.11.2018               |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher FloatEq(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define char variable
 * 	- Define expectation: Method is called with a certain float value as
argument
 * 	- Call mock method with char value as argument
 * - <b>Expected Result:</b>
 *  - Pass
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, FloatEq002P) {
  MockTestClass mock_object;
  char char_var = 'a';
  EXPECT_CALL(mock_object, setFloat(FloatEq(char_var)));

  mock_object.setFloat(char_var);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1043
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.FloatEq003 |
| :---------- | :----------------------- |
| Author      | R.Brandner               |
| Last Change | 21.11.2018               |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher FloatEq(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define float variable and set it to a NaN value
 * 	- Define expectation: Method is called with a certain float value as
argument
 * 	- Call mock method with float variable but a NuN value as argument
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, FloatEq003F) {
  MockTestClass mock_object;
  float nan = std::numeric_limits<float>::quiet_NaN();
  EXPECT_CALL(mock_object, setFloat(FloatEq(nan)));

  mock_object.setFloat(nan);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1044
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.NanSensitiveDoubleEq001 |
| :---------- | :------------------------------------ |
| Author      | R.Brandner                            |
| Last Change | 22.11.2018                            |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher NanSensitiveDoubleEq(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define double variable
 * 	- Define expectation: Method is called with a certain double value as
argument
 * 	- Call mock method with double value as argument
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, NanSensitiveDoubleEq001P) {
  MockTestClass mock_object;
  double double_var = 7.3;
  EXPECT_CALL(mock_object, setDouble(NanSensitiveDoubleEq(double_var)));

  mock_object.setDouble(double_var);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1044
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.NanSensitiveDoubleEq002 |
| :---------- | :------------------------------------ |
| Author      | R.Brandner                            |
| Last Change | 22.11.2018                            |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher NanSensitiveDoubleEq(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define NaN variable of type double
 * 	- Define expectation: Method is called with a certain double value as
argument (NaNs are treated as equal)
 * 	- Call mock method with the defined double variable as argument
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, NanSensitiveDoubleEq002P) {
  MockTestClass mock_object;
  double nan = std::numeric_limits<double>::quiet_NaN();
  EXPECT_CALL(mock_object, setDouble(NanSensitiveDoubleEq(nan)));

  mock_object.setDouble(nan);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1044
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.NanSensitiveDoubleEq003 |
| :---------- | :------------------------------------ |
| Author      | R.Brandner                            |
| Last Change | 22.11.2018                            |

* Test Floating-Point Matchers of GMock
*
* - <b>Assumptions:</b>
* 	- None
* - <b>Test-Preconditions:</b>
* 	- Test class with the used method is defined
* - <b>Test-Goal:</b>
* 	- Check whether matcher NanSensitiveDoubleEq(variable) works as expected
* - <b>Test-Steps:</b>
* 	- Instantiate the mock object
* 	- Define char variable
* 	- Define expectation: Method is called with a certain double value as
argument (NaNs are treated as equal)
* 	- Call mock method with char value as argument
* - <b>Expected Result:</b>
*  - PASS
*  \latexonly \newpage \endlatexonly
*/
TEST(FloatingPoint, NanSensitiveDoubleEq003P) {
  MockTestClass mock_object;
  char char_var = 'a';
  EXPECT_CALL(mock_object, setDouble(NanSensitiveDoubleEq(char_var)));

  mock_object.setDouble(char_var);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1045
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.NanSensitiveFloatEq001 |
| :---------- | :----------------------------------- |
| Author      | R.Brandner                           |
| Last Change | 22.11.2018                           |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher NanSensitiveFloatEq(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define float variable
 * 	- Define expectation: Method is called with a certain float value as
argument
 * 	- Call mock method with float value as argument
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, NanSensitiveFloatEq001P) {
  MockTestClass mock_object;
  float float_var = 7.3f;
  EXPECT_CALL(mock_object, setFloat(NanSensitiveFloatEq(float_var)));

  mock_object.setFloat(float_var);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1045
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.NanSensitiveFloatEq002 |
| :---------- | :----------------------------------- |
| Author      | R.Brandner                           |
| Last Change | 22.11.2018                           |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher NanSensitiveFloatEq(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define NaN variable of type float
 * 	- Define expectation: Method is called with a certain float value as
argument (NaNs are treated as equal)
 * 	- Call mock method with the defined double variable as argument
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, NanSensitiveFloatEq002P) {
  MockTestClass mock_object;
  float nan = std::numeric_limits<float>::quiet_NaN();
  EXPECT_CALL(mock_object, setFloat(NanSensitiveFloatEq(nan)));

  mock_object.setFloat(nan);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1045
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.NanSensitiveFloatEq003 |
| :---------- | :----------------------------------- |
| Author      | R.Brandner                           |
| Last Change | 22.11.2018                           |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher NanSensitiveFloatEq(variable) works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define char variable
 * 	- Define expectation: Method is called with a certain float value as
argument (NaNs are treated as equal)
 * 	- Call mock method with char value as argument
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, NanSensitiveFloatEq003P) {
  MockTestClass mock_object;
  char char_var = 'a';
  EXPECT_CALL(mock_object, setFloat(NanSensitiveFloatEq(char_var)));

  mock_object.setFloat(char_var);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1047
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.DoubleNear001 |
| :---------- | :-------------------------- |
| Author      | R.Brandner                  |
| Last Change | 22.11.2018                  |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher DoubleNear(a_double, max_abs_error) works as
expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: Method is called with a certain double value as
argument with defined max. deviation
 * 	- Call mock method with double value plus the max. deviation as argument
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, DoubleNear001P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setDouble(DoubleNear(3, 0.0001)));

  mock_object.setDouble(3.00001);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1047
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.DoubleNear002 |
| :---------- | :-------------------------- |
| Author      | R.Brandner                  |
| Last Change | 22.11.2018                  |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher DoubleNear(a_double, max_abs_error) works as
expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: Method is called with a certain double value as
argument with defined max. deviation
 * 	- Call mock method with double value which exceeds the max. deviation
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, DoubleNear002F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setDouble(DoubleNear(3, 0.0001)));

  mock_object.setDouble(3.0002);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________fail
 * \Req SysRS_1047
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.DoubleNear003 |
| :---------- | :-------------------------- |
| Author      | R.Brandner                  |
| Last Change | 22.11.2018                  |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher DoubleNear(a_double, max_abs_error) works as
expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define NaN variable of type double
 * 	- Define expectation: Method is called with a NaN value as argument with
defined max. deviation
 * 	- Call mock method with the define NaN value
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, DoubleNear003F) {
  MockTestClass mock_object;
  double nan = std::numeric_limits<double>::quiet_NaN();
  EXPECT_CALL(mock_object, setDouble(DoubleNear(nan, 0.0001)));

  mock_object.setDouble(nan);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_1048
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | FloatingPoint.FloatNear001 |
| :---------- | :------------------------- |
| Author      | R.Brandner                 |
| Last Change | 22.11.2018                 |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher FloatNear(a_float, max_abs_error) works as
expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: Method is called with a certain float value as
argument with defined max. deviation
 * 	- Call mock method with float value plus the max. deviation as argument
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, FloatNear001P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setFloat(FloatNear(3, 0.0001f)));

  mock_object.setFloat(3.00001f);
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1048
* \Reviewer DST
*
* \hideinitializer

| Testobject  | FloatingPoint.FloatNear002 |
| :---------- | :------------------------- |
| Author      | R.Brandner                 |
| Last Change | 22.11.2018                 |

* Test Floating-Point Matchers of GMock
*
* - <b>Assumptions:</b>
* 	- None
* - <b>Test-Preconditions:</b>
* 	- Test class with the used method is defined
* - <b>Test-Goal:</b>
* 	- Check whether matcher FloatNear(a_float, max_abs_error) works as
expected
* - <b>Test-Steps:</b>
* 	- Instantiate the mock object
* 	- Define expectation: Method is called with a certain float value as
argument with defined max. deviation
* 	- Call mock method with float value which exceeds the max. deviation
* - <b>Expected Result:</b>
*  - FAIL
*  \latexonly \newpage \endlatexonly
*/
TEST(FloatingPoint, FloatNear002F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setFloat(FloatNear(3, 0.0001f)));

  mock_object.setFloat(3.0002f);
}

/** @brief
*
* \Author RBR
* \Status done
 * \Req __________fail
* \Req SysRS_1048
* \Reviewer DST
*
* \hideinitializer

| Testobject            | FloatingPoint.FloatNear003                |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher FloatNear(a_float, max_abs_error) works as
expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define NaN variable of type float
 * 	- Define expectation: Method is called with a NaN value as argument with
defined max. deviation
 * 	- Call mock method with the define NaN value
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, FloatNear003F) {
  MockTestClass mock_object;
  float nan = std::numeric_limits<float>::quiet_NaN();
  EXPECT_CALL(mock_object, setFloat(FloatNear(nan, 0.0001f)));

  mock_object.setFloat(nan);
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1049
* \Reviewer DST
*
* \hideinitializer

|Testobject             | FloatingPoint.NanSensitiveDoubleNear001   |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 26.11.2018                                |


 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher NanSensitiveDoubleNear(a_double, max_abs_error)
works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: Method is called with a certain double value as
argument with defined max. deviation
 * 	- Call mock method with double value, which equals the value plus the
max. deviation
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, NanSensitiveDoubleNear001P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setDouble(NanSensitiveDoubleNear(3, 0.0001)));

  mock_object.setDouble(3.000001);
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1049
* \Reviewer DST
*
* \hideinitializer

| Testobject            | FloatingPoint.NanSensitiveDoubleNear002   |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 26.11.2018                                |


 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher NanSensitiveDoubleNear(a_double, max_abs_error)
works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: Method is called with a certain double value as
argument with defined max. deviation
 * 	- Call mock method with double value which exceeds the max. deviation
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, NanSensitiveDoubleNear002F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setDouble(NanSensitiveDoubleNear(3, 0.0001)));

  mock_object.setDouble(3.0002);
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1049
* \Reviewer DST
*
* \hideinitializer

| Testobject            | FloatingPoint.NanSensitiveDoubleNear003   |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 22.11.2018                                |



 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher NanSensitiveDoubleNear(a_double, max_abs_error)
works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define NaN variable of type double
 * 	- Define expectation: Method is called with a NaN value as argument with
defined max. deviation
 * 	- Call mock method with the define NaN value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, NanSensitiveDoubleNear003P) {
  MockTestClass mock_object;
  double nan = std::numeric_limits<double>::quiet_NaN();
  EXPECT_CALL(mock_object, setDouble(NanSensitiveDoubleNear(nan, 0.0001)));

  mock_object.setDouble(nan);
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1050
* \Reviewer DST
*
* \hideinitializer

| Testobject            | FloatingPoint.NanSensitiveFloatNear001    |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 26.11.2018                                |

 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher NanSensitiveFloatNear(a_float, max_abs_error)
works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: Method is called with a certain float value as
argument with defined max. deviation
 * 	- Call mock method with float value, which equals the value plus the
max. deviation
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, NanSensitiveFloatNear001P) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setFloat(NanSensitiveFloatNear(3, 0.0001f)));

  mock_object.setFloat(3.000001f);
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________fail
* \Req SysRS_1050
* \Reviewer DST
*
* \hideinitializer

| Testobject            | FloatingPoint.NanSensitiveFloatNear002    |
| :------------------- 	| :---------------------------------------	|
| Author               	| R.Brandner                                |
| Last Change          	| 26.11.2018                                |


 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher NanSensitiveFloatNear(a_double, max_abs_error)
works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define expectation: Method is called with a certain float value as
argument with defined max. deviation
 * 	- Call mock method with float value which exceeds the max. deviation
 * - <b>Expected Result:</b>
 *  - FAIL
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, NanSensitiveFloatNear002F) {
  MockTestClass mock_object;
  EXPECT_CALL(mock_object, setFloat(NanSensitiveFloatNear(3, 0.0001f)));

  mock_object.setFloat(3.0002f);
}

/** @brief
*
* \Author RBR
* \Status done
* \Req __________pass
* \Req SysRS_1050
* \Reviewer DST
*
* \hideinitializer

| Testobject            | FloatingPoint.NanSensitiveFloatNear003     |
| :------------------- 	| :---------------------------------------	 |
| Author               	| R.Brandner                                 |
| Last Change          	| 22.11.2018                                 |



 * Test Floating-Point Matchers of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Test class with the used method is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher NanSensitiveFloatNear(a_float, max_abs_error)
works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the mock object
 * 	- Define NaN variable of type float
 * 	- Define expectation: Method is called with a NaN value as argument with
defined max. deviation
 * 	- Call mock method with the define NaN value
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(FloatingPoint, NanSensitiveFloatNear003P) {
  MockTestClass mock_object;
  float nan = std::numeric_limits<float>::quiet_NaN();
  EXPECT_CALL(mock_object, setFloat(NanSensitiveFloatNear(nan, 0.0001f)));

  mock_object.setFloat(nan);
}
