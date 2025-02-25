#include "mocks.hpp"

using ::testing::AnyNumber;
using ::testing::Expectation;
using ::testing::ExpectationSet;
using ::testing::InSequence;
using ::testing::Sequence;

class Mock_Class_DerivedOrder : public Mock_Class {

  /** \brief
   * These are the mocked methods which will be mocked by gmock
   *
   * \Author DST
   * \Status done
   * \Req SysRS_1158 \Req SysRS_1159 \Req SysRS_1160 \Req SysRS_1161 \Req
   * SysRS_1162 \Reviewer MRU
   *
   */
public:
  MOCK_METHOD1(setValue, bool(int newValue));
  MOCK_METHOD0(getValue, int());
  MOCK_METHOD0(voidfct, void());
  MOCK_METHOD0(pointerfct, int *());
  MOCK_METHOD1(overload_fct, int(int x));
  MOCK_METHOD1(overload_fct, int(double x));
  MOCK_CONST_METHOD0(constantFct, int());
  MOCK_METHOD0_T(templateFct, int());
  MOCK_CONST_METHOD0_T(templateFctConst, int());
  MOCK_METHOD2(twoParams, int(int x, int y));
  MOCK_METHOD1(VoidFromString, void(char *str));
};

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_1158
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | ExpectationOrder.001 |
| :---------- | :------------------- |
| Author      | D. Stolp             |
| Last Change | 21.11.2018           |

 * Test gmock's ordering functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	-Verify that gmock supports ordering of method calls.
 * - <b>Test-Steps:</b>
 * 	-set the the order of the expected calls
 * 	-call the functions in wrong order
 * 	 <b>Expected Result:</b>
 *  - FAIL, wrong order
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectationOrder, 001F) {
  Mock_Class_DerivedOrder mock;
  Expectation e1 = EXPECT_CALL(mock, setValue(1));
  Expectation e2 = EXPECT_CALL(mock, setValue(2)).After(e1);
  mock.setValue(2);
  mock.setValue(1);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1158
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | ExpectationOrder.002 |
| :---------- | :------------------- |
| Author      | D. Stolp             |
| Last Change | 21.11.2018           |

 * Test gmock's ordering functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	-Verify that gmock supports ordering of method calls.
 * - <b>Test-Steps:</b>
 * 	-set the the order of the expected calls
 * 	-call the functions in correct order
 * 	 <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectationOrder, 002P) {
  Mock_Class_DerivedOrder mock;
  Expectation e1 = EXPECT_CALL(mock, setValue(1));
  Expectation e2 = EXPECT_CALL(mock, setValue(2)).After(e1);
  mock.setValue(1);
  mock.setValue(2);
}


/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_1160 \Req SysRS_1161
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | Sequence.001 |
| :---------- | :----------- |
| Author      | D. Stolp     |
| Last Change | 21.11.2018   |

 * Test gmock's ordering functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	-Verify that gmock supports ordering of method calls.
 * - <b>Test-Steps:</b>
 * 	-set the order of the expected calls with a Sequence
 * 	-call the functions in wrong order
 * 	 <b>Expected Result:</b>
 *  - FAIL, wrong order
 *  \latexonly \newpage \endlatexonly
 */
TEST(Sequence, 001F) {
  Sequence s1;
  Mock_Class_DerivedOrder mock;
  Expectation e1 = EXPECT_CALL(mock, setValue(1));
  Expectation e2 = EXPECT_CALL(mock, setValue(2));
  s1.AddExpectation(e2);
  s1.AddExpectation(e1);
  mock.setValue(1);
  mock.setValue(2);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1160 \Req SysRS_1161
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | Sequence.002 |
| :---------- | :----------- |
| Author      | D. Stolp     |
| Last Change | 21.11.2018   |

 * Test gmock's ordering functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	-Verify that gmock supports ordering of method calls.
 * - <b>Test-Steps:</b>
 * 	-set the order of the expected calls with a Sequence
 * 	-call the functions in correct order
 * 	 <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(Sequence, 002P) {
  Sequence s1;
  Mock_Class_DerivedOrder mock;
  Expectation e1 = EXPECT_CALL(mock, setValue(1));
  Expectation e2 = EXPECT_CALL(mock, setValue(2));
  s1.AddExpectation(e1);
  s1.AddExpectation(e1);
  mock.setValue(1);
  mock.setValue(2);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_1162
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | InSequence.001 |
| :---------- | :------------- |
| Author      | D. Stolp       |
| Last Change | 21.11.2018     |

 * Test gmock's ordering functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	-Verify that gmock supports ordering of method calls.
 * - <b>Test-Steps:</b>
 * 	-set the order of the expected calls with InSequence
 * 	-call the functions in wrong order
 * 	 <b>Expected Result:</b>
 *  - FAIL, wrong order
 *  \latexonly \newpage \endlatexonly
 */
TEST(InSequence, 001F) {
  Sequence s1;
  Mock_Class_DerivedOrder mock;
  Expectation e1 = EXPECT_CALL(mock, setValue(1)).InSequence(s1);
  Expectation e2 = EXPECT_CALL(mock, setValue(2)).InSequence(s1);
  mock.setValue(2);
  mock.setValue(1);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1162
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | InSequence.002 |
| :---------- | :------------- |
| Author      | D. Stolp       |
| Last Change | 21.11.2018     |

 * Test gmock's ordering functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	-Verify that gmock supports ordering of method calls.
 * - <b>Test-Steps:</b>
 * 	-set the order of the expected calls with InSequence
 * 	-call the functions in correct order
 * 	 <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(InSequence, 002P) {
  Sequence s1;
  Mock_Class_DerivedOrder mock;
  Expectation e1 = EXPECT_CALL(mock, setValue(1)).InSequence(s1);
  Expectation e2 = EXPECT_CALL(mock, setValue(2)).InSequence(s1);
  mock.setValue(1);
  mock.setValue(2);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1159
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | ExpectationSet.001 |
| :---------- | :----------------- |
| Author      | D. Stolp           |
| Last Change | 21.11.2018         |

 * Test gmock's ordering functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	-Verify that gmock supports ordering of method calls.
 * - <b>Test-Steps:</b>
 * 	-set the order of the expected calls with ExpectationSets
 * 	-add functions to the ExpectationSet
 * 	-add a function which should be called after the ExpectationSet
 * 	-call the functions in correct order
 * 	 <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectationSet, 001P) {
  Mock_Class_DerivedOrder mock;
  ExpectationSet es;
  EXPECT_EQ(0, es.size());
  es += Expectation();
  EXPECT_EQ(1, es.size());
  es = EXPECT_CALL(mock, setValue(1));
  es += EXPECT_CALL(mock, setValue(2));
  EXPECT_CALL(mock, setValue(3)).After(es);
  mock.setValue(1);
  mock.setValue(2);
  mock.setValue(3);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________fail
 * \Req SysRS_1159
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | ExpectationSet.002 |
| :---------- | :----------------- |
| Author      | D. Stolp           |
| Last Change | 21.11.2018         |

 * Test gmock's ordering functionality
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None
 * - <b>Test-Goal:</b>
 * 	-Verify that gmock supports ordering of method calls.
 * - <b>Test-Steps:</b>
 * 	-set the order of the expected calls with ExpectationSets
 * 	-add functions to the ExpectationSet
 * 	-add a function which should be called after the ExpectationSet
 * 	-call the functions in wrong order
 * 	 <b>Expected Result:</b>
 *  - FAIL, wrong order
 *  \latexonly \newpage \endlatexonly
 */
TEST(ExpectationSet, 002F) {
  Mock_Class_DerivedOrder mock;
  ExpectationSet es;
  es += EXPECT_CALL(mock, setValue(1));
  es += EXPECT_CALL(mock, setValue(2));
  EXPECT_CALL(mock, setValue(3)).After(es);
  mock.setValue(3);
  mock.setValue(1);
  mock.setValue(2);
}
