#include "mocks.hpp"

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1183
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | GMockOutputTest.ExpectedCallP |
| :---------- | :---------------------------- |
| Author      | OD81HC                        |
| Last Change | 13.07.2021                    |
| Review      | HTR1HC, 10.08.2021            |

 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API EXPECT_CALL is correct: pass on when
Bar2(_,_) is called.
 * - <b>Test-Steps:</b>
 * 	- Tests the function EXPECT_CALL(foo_, Bar2(0, _))
 *  - Bar2(0, 0) is called.
 * - <b>Expected Result:</b>
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */

TEST_F(GMockOutputTest, ExpectedCallP) {
  testing::GMOCK_FLAG(verbose) = "info";

  EXPECT_CALL(foo_, Bar2(0, _));
  foo_.Bar2(0, 0); // Expected call

  testing::GMOCK_FLAG(verbose) = "warning";
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1183
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | GMockOutputTest.ExpectedCall001F |
| :---------- | :------------------------------- |
| Author      | OD81HC                           |
| Last Change | 13.07.2021                       |
| Review      | HTR1HC, 10.08.2021               |

 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API EXPECT_CALL is correct: fail on when
Bar2(_,_) is not called.
 * - <b>Test-Steps:</b>
 * 	- Tests the function EXPECT_CALL(foo_, Bar2(0, _))
 *  - Bar2(0, 0) is not called.
 * - <b>Expected Result:</b>
 *  - FAILED

 *  \latexonly \newpage \endlatexonly
 */

TEST_F(GMockOutputTest, ExpectedCall001F) {
  testing::GMOCK_FLAG(verbose) = "info";

  EXPECT_CALL(foo_, Bar2(0, _));
  //   foo_.Bar2(0, 0);  // Is not call

  testing::GMOCK_FLAG(verbose) = "warning";
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1183
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | GMockOutputTest.ExpectedCall002F |
| :---------- | :------------------------------- |
| Author      | OD81HC                           |
| Last Change | 13.07.2021                       |
| Review      | HTR1HC, 10.08.2021               |

 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API EXPECT_CALL is correct: fail on when
Bar2(_,_) is called more than expected times.
 * - <b>Test-Steps:</b>
 * 	- Tests the function EXPECT_CALL(foo_, Bar2(0, _))
 *  - Bar2(0, _) is called 2 times.
 * - <b>Expected Result:</b>
 *  - FAILED

 *  \latexonly \newpage \endlatexonly
 */

TEST_F(GMockOutputTest, ExpectedCall002F) {
  testing::GMOCK_FLAG(verbose) = "info";

  EXPECT_CALL(foo_, Bar2(0, _));
  foo_.Bar2(0, 0); // Expected call
  foo_.Bar2(0, 1); // Excessive call

  testing::GMOCK_FLAG(verbose) = "warning";
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1183
 * \Reviewer HTR1HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | GMockOutputTest.ExpectedCall003F |
| :---------- | :------------------------------- |
| Author      | OD81HC                           |
| Last Change | 13.07.2021                       |
| Review      | HTR1HC, 10.08.2021               |

 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API EXPECT_CALL is correct: fail on when
Bar2(_,_) is unexpected called.
 * - <b>Test-Steps:</b>
 * 	- Tests the function EXPECT_CALL(foo_, Bar2(0, _))
 *  - Bar2(1, 0) is called and this is an unexpected call.
 * - <b>Expected Result:</b>
 *  - FAILED

 *  \latexonly \newpage \endlatexonly
 */

TEST_F(GMockOutputTest, ExpectedCall003F) {
  testing::GMOCK_FLAG(verbose) = "info";

  EXPECT_CALL(foo_, Bar2(0, _));
  foo_.Bar2(1, 0); // Unexpected call
  foo_.Bar2(0, 0); // Expected call

  testing::GMOCK_FLAG(verbose) = "warning";
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________pass
 * \Req SysRS_1234
 * \Reviewer NUD4HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | GMockOutputTest.OnCall001P |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 10.08.2021                 |
| Review      | NUD4HC, 10.08.2021         |

 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API ON_CALL is correct: pass on when
getValue() is called and returns correct value.
 * - <b>Test-Steps:</b>
 * 	- Tests the function ON_CALL(object, function_call)
 *  - function_call is called and returns correct value.
 * - <b>Expected Result:</b>
 *  - PASSED

 *  \latexonly \newpage \endlatexonly
 */
TEST_F(GMockOutputTest, OnCall001P) {
  Mock_Class_DerivedActions mock;
  // Default value specified by ONCALL
  ON_CALL(mock, getValue()).WillByDefault(Return(42));
  EXPECT_CALL(mock, getValue()).WillOnce(DoDefault()); // suppress
  EXPECT_EQ(42, mock.getValue());
}

/** @brief
 *
 * \Author OD81HC
 * \Status done
 * \Req __________fail
 * \Req SysRS_1234
 * \Reviewer NUD4HC
 * \Origin Bosch
 *
 * \hideinitializer

| Testobject  | GMockOutputTest.OnCall001F |
| :---------- | :------------------------- |
| Author      | OD81HC                     |
| Last Change | 10.08.2021                 |
| Review      | NUD4HC, 10.08.2021         |

 * - <b>Assumptions:</b>
 * 	- None.
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify the function of the API ON_CALL is correct: pass on when
getValue() is called and returns correct value.
 * - <b>Test-Steps:</b>
 * 	- Tests the function ON_CALL(object, function_call)
 *  - function_call is called and returns incorrect value.
 * - <b>Expected Result:</b>
 *  - FAILED

 *  \latexonly \newpage \endlatexonly
 */
TEST_F(GMockOutputTest, OnCall001F) {
  Mock_Class_DerivedActions mock;
  // Default value specified by ONCALL
  ON_CALL(mock, getValue()).WillByDefault(Return(41));
  EXPECT_CALL(mock, getValue()).WillOnce(DoDefault()); // suppress
  EXPECT_EQ(42, mock.getValue());
}



