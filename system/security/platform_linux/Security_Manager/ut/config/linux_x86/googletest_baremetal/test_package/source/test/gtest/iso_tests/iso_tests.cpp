//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
// Maintainer(s): Hua Minh Tri (RBVH/EDA1)
//-----------------------------------------------------------------------------

// clang-format off
/** @file gtest_validation_tests.cpp
 * /brief
 * Validationtests for tool qualification of Googletest framwork.
 *
 * | Version | Date       | Description                                          | Author         |
 * | :----:  | :--------  | :----------------------------------------------------| :------------- |
 * | 0.1     | 22.05.2019 | Initial Version of Test Source File                  | M. Ruebesam    |
 * | 1.0     | 10.08.2021 | Update qualification test for Google test 1.11       | HTR1HC         |
 *
 */
// clang-format on

#include "../api_tests/api_tests.hpp"

/****** ISO 26262 *********************************/
/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0040 \Req SysRS_0041 \Req SysRS_0042
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | IsoEqcBv.001  |
| :---------- | :------------ |
| Author      | R. Brandner   |
| Last Change | 30.08.2018    |
| Review      | MRU, 03.09.18 |

 * Tests the function "bool valid_date(dd, mm, yyyy)", \n
 * which return "TRUE", if dd.mm.yyyy is a valid date.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None.
 * - <b>Test-Goal:</b>
 *      - Verify function is implemented correctly and ISO Methods for deriving
tests "equivalence class analysis" and
 *      "boundary value analysis" can be used with googletest.
 * - <b>Test-Steps:</b>
 *      - Generate equivalence classes including boundary values
 *      - Call the test function with values from all classes
 * - <b>Expected Result:</b>
 *  - Function calls with valid classes return "true" and pass the test
 *  - Function calls with invalid classes return "false" and pass the "inverted"
test
 *
 | <b>equivalence classes:</b> | <day>.<month>.<year>                       |
 | :-------------------------- | :----------------------------------------- |
 | VALID                       |                                            |
 | EQ1                         | date today (valid)                         |
 | EQ2                         | 30.[4,6,9,11].<valid year>                 |
 | EQ3                         | 31.[1,3,5,7,8,10,12].<valid year>          |
 | EQ4                         | 29.2.<leap year>                           |
 | EQ5                         | 29.02.<year modulo 400>                    |
 | INVALID                     |                                            |
 | EQ1                         | 0.<valid date>.<valid year>                |
 | EQ2                         | [32...].<valid month>.<valid year>         |
 | EQ3                         | <valid day>.0.<valid year>                 |
 | EQ4                         | <valid day>.[13...].<valid year>           |
 | EQ4                         | <valid day>.[max. type value].<valid year> |
 | EQ5                         | <valid day>.<valid month>.[0..1582]        |
 | EQ6                         | <valid day>.<valid month>.<max year value> |
 | EQ7                         | [30,31].2.<valid year>                     |
 | EQ8                         | 31.[4,6,9,11].<valid year>                 |
 | EQ9                         | 29.02.<not leap year>                      |
 | EQ10                        | 29.02.<modulo 100, but not modulo 400>     |
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(IsoEqcBv, 001P) {
  // VALID EQs
  // EQ1:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(6, 8, 1983), true);
  // EQ2:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(30, 4, 1983), true);
  // EQ3:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(31, 3, 1983), true);
  // EQ4:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(29, 2, 2016), true);
  // EQ5:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(31, 3, 2000), true);

  // INVALID EQs
  // EQ1:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(0, 8, 1983), false);
  // EQ2:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(32, 8, 1983), false);
  // EQ3:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(29, 0, 1983), false);
  // EQ4:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(31, 13, 2016), false);
  // EQ5:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(30, 4, 0), false);
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(30, 4, 1582), false);
  // EQ6:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(31, 3, 10000), false);
  // EQ7:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(31, 2, 1983), false);
  // EQ8:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(31, 4, 2016), false);
  // EQ9:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(29, 02, 2018), false);
  // EQ10:
  EXPECT_EQ(ISO_TFct_Valid_Date_CC(29, 02, 1900), false);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0046 \Req SysRS_0045
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | IsoEgIf.001   |
| :---------- | :------------ |
| Author      | R. Brandner   |
| Last Change | 30.08.2018    |
| Review      | MRU, 03.09.18 |

 * Tests the function "pointer_param(ptr)", \n
 * which return pointer value if pointer is not NULL.
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None.
 * - <b>Test-Goal:</b>
 *      - Verify the function is implemented correctly and interface is usable
and fault injection works (nullpointer).
 * - <b>Test-Steps:</b>
 *      - Call the function with a nullointer to throw an exception
 *      - Call the function with valid pointer and check return value
 * - <b>Expected Result:</b>
 *  - Interface tests passed, as both values are hand over correctly.
 *  - Fault Injection passed, if an exception is thrown for hand over a
nullpointer.
 *
 *  \latexonly \newpage \endlatexonly
 */
// 1d Error guessing
TEST(IsoEg, 001P) {
  /*Nullpointer to check fault injection and interface*/
  int *iptr = NULL;
  //\cond
#if GTEST_HAS_EXCEPTIONS
  //\endcond
  EXPECT_ANY_THROW(ISO_TFct_Pointer_Param_CC(iptr));
  //\cond
#else
  //\endcond
  EXPECT_NE(ISO_TFct_Pointer_Param_CC(iptr), 2);
//\cond
#endif
  //\endcond
  /*Valid pointer to check the interface*/
  int a = 7;
  iptr = &a;
  //\cond
#if GTEST_HAS_EXCEPTIONS
  //\endcond
  EXPECT_NO_THROW(ISO_TFct_Pointer_Param_CC(iptr));
  //\cond
#else
  //\endcond
  EXPECT_EQ(ISO_TFct_Pointer_Param_CC(iptr), 7);
//\cond
#endif
  //\endcond
}

/** @brief
 *
 * \Author STV
 * \Status done
 * \Req __________pass
 * \Req SysRS_0046
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | IsoFailureInjection.001 |
| :---------- | :---------------------- |
| Author      | S. Van                  |
| Last Change | 22.09.2018              |
| Review      |                         |

 * Tests the behaviour for a int-float-comparison in big endian systems, \n
 * both numbers should have same binary value, but different datatype
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None.
 * - <b>Test-Goal:</b>
 *      - Regardless of binary equality, framework should differentiate between
int and float
 * - <b>Test-Steps:</b>
 *      - Define a float and an int variable (int should have the same binary
length as float)
 *      - Call EXPECT_NE on both variables
 * - <b>Expected Result:</b>
 *  - Test case should pass - float and int are not equal
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(IsoFailureInjection, 001P) {
  float a = 1.5; // Hex: 0x3FC00000 (big endian)
  std::int32_t b = 0x3FC00000;

  EXPECT_NE(a, b);
}

/** @brief
 *
 * \Author STV
 * \Status done
 * \Req __________pass
 * \Req SysRS_0046
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | IsoFailureInjection.002 |
| :---------- | :---------------------- |
| Author      | S. Van                  |
| Last Change | 22.09.2018              |
| Review      |                         |

 * Tests the behaviour for a int-float-comparison in little endian systems, \n
 * both numbers should have same binary value, but different datatype
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None.
 * - <b>Test-Goal:</b>
 *      - Regardless of binary equality, framework should differentiate between
int and float
 * - <b>Test-Steps:</b>
 *      - Define a float and an int variable (int should have the same binary
length as float)
 *      - Call EXPECT_NE on both variables
 * - <b>Expected Result:</b>
 *  - Test case should pass - float and int are not equal
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(IsoFailureInjection, 002P) {
  float a = 1.5; // Hex: 0x0000C03F (little endian)
  std::int32_t b = 0x0000C03F;

  EXPECT_NE(a, b);
}

/** @brief
 *
 * \Author STV
 * \Status done
 * \Req __________pass
 * \Req SysRS_0046
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | IsoFailureInjection.003 |
| :---------- | :---------------------- |
| Author      | S. Van                  |
| Last Change | 22.09.2018              |
| Review      |                         |

 * Tests framework behaviour for null pointer comparison
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None.
 * - <b>Test-Goal:</b>
 *      - Framework should not throw an error or crash
 * - <b>Test-Steps:</b>
 *      - Call EXPECT_EQ with 2 null pointers
 * - <b>Expected Result:</b>
 *   - Test case should pass
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(IsoFailureInjection, 003P) { EXPECT_EQ(nullptr, nullptr); }


/** @brief
 *
 * \Author DES
 * \Status done
 * \Req __________pass
 * \Req SysRS_0046
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | IsoFailureInjection.004 |
| :---------- | :--------- |
| Author      | D. Stolp   |
| Last Change | 22.09.2018 |
| Review      |            |

 * Tests framework behaviour for null pointer comparison
 *
 * - <b>Assumptions:</b>
 *      - None.
 * - <b>Test-Preconditions:</b>
 *      - None.
 * - <b>Test-Goal:</b>
 *      - Framework should not throw an error or crash
 * - <b>Test-Steps:</b>
 *      - Call EXPECT_EQ with 2 null pointers
 * - <b>Expected Result:</b>
 *   - Test case should pass
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(IsoFailureInjection, 004P) {
  int *ptr1 = NULL;
  int *ptr2 = NULL;
  EXPECT_EQ(ptr1, ptr2);
}

