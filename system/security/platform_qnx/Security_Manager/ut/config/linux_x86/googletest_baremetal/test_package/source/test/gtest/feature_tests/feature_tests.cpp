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

/****** FEATURES *********************************/
using namespace std;

/** \brief
 * This is a preprocessor macro which calculates the sum of the arguments.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0129
 * \Reviewer MRU
 *
 */
//\cond
#define multiply(a, b) (a * b)
//\endcond

/** \brief
 * This is a sample function which returns the sum of the arguments.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0126
 * \Reviewer MRU
 *
 */

int f_call_by_value(int a, int b) {
  a = a + b;
  return a;
}

/** \brief
 * This is a sample function which calculates the sum of the arguments and
 * stores the result in the first argument.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0126
 * \Reviewer MRU
 *
 */
void f_call_by_reference(int &a, int &b) { a = a + b; }

/** \brief
 * This is a sample function which returns the parameter with the higher value.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0128
 * \Reviewer MRU
 *
 */
int f_if(int a, int b) { return a > b ? a : b; }

/** \brief
 * This is a sample function which returns the value of the called switch case.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0128
 * \Reviewer MRU
 *
 */
int f_switch(int switch_case) {
  int return_value = 0;
  switch (switch_case) {
  case 1:
    return_value = 1;
    break; // and exits the switch
  case 2:
    return_value = 2;
    break;
  default:
    return_value = 99;
  }

  return return_value;
}

/** \brief
 * This is a sample function which returns the value of the first argument
 * increased by the second argument.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0128
 * \Reviewer MRU
 *
 */
int f_for(int start_value, int inc_value) {
  for (int index = 0; index < inc_value; index++) {
    start_value++;
  }
  return start_value;
}

/** \brief
 * This is a sample function which returns the first argument with the value of
 * the second argument.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0128
 * \Reviewer MRU
 *
 */
int f_while(int start_value, int max_value) {
  while (!(start_value == max_value)) {
    start_value++;
  }
  return start_value;
}

/** \brief
 * This is a sample function which returns the sum of the arguments.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0132
 * \Reviewer MRU
 *
 */
int f_overload(int a, int b, int c) { return a + b + c; }

/** \brief
 * This is a sample function which overloads an existing function and returns
 * the sum of the arguments.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0132
 * \Reviewer MRU
 *
 */
int f_overload(int a, int b) { return a + b; }

template <class Type>

/** \brief
 * This is a sample template function which returns the value of first argument
 * devided by the second argument.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0130
 * \Reviewer MRU
 *
 */
Type f_template(Type a, Type b) {
  return a / b;
}

enum class Weekday {
  monday,
  tuesday,
  wednesday,
  thursday,
  friday,
  saturday,
  sunday
} today,
    tomorrow;

/** \brief
 * This is a sample function which returns an enum value of the weekday
 * tomorrow.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0134
 * \Reviewer MRU
 *
 */
Weekday f_enum(Weekday today_arg) {
  int t = (int)today_arg;
  tomorrow = (Weekday)++t;
  return tomorrow;
}

// TESTS -----------------------------------------------------------

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0126
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | CallByValue.001       |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 11.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the function "f_call_by_value, \n
 * which adds two values passed by "call-by-value" method.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if the function can be called by gtest.
 * 	- Verify if gtest can check whether the function has performed right
computation.
 * - <b>Test-Steps:</b>
 * 	- Call the function and check the return value.
 * 	- Check the value of the first passed variable (this parameter is being
changed in the function).
 * - <b>Expected Result:</b>
 *  - Sum of the passed values.
 *  - The variable is not changed in the function and keeps the defined value.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(CallByValue, 001P) {
  int a = 3;
  int b = 4;
  EXPECT_EQ(f_call_by_value(a, b), 7);
  EXPECT_EQ(a, 3);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0126
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | CallByReference.001   |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 11.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the function "f_call_by_value, \n
 * which adds two values passed by "call-by-reference" method.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if the function can be called by gtest.
 * 	- Verify if gtest can check whether the function has performed right
computation.
 * - <b>Test-Steps:</b>
 * 	- Call the function.
 * 	- Check the value of the parameter has been changed within the function.
 * - <b>Expected Result:</b>
 *  - Sum of the passed values.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(CallByReference, 001P) {
  int a = 3;
  int b = 4;

  f_call_by_reference(a, b);
  EXPECT_EQ(a, 7);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0127
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | POINTER.001           |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 12.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests C++ and its pointer features.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can check whether pointer operations are working as
expected.
 * - <b>Test-Steps:</b>
 * 	- Define an array and a pointer which points to the array.
 * 	- Check if the pointer points to values of the array.
 * - <b>Expected Result:</b>
 *  - Pointer points to data in the array.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(POINTER, 001P) {
  int array[4] = {1, 3, 5, 7};
  int *ptr = array;
  EXPECT_EQ(*ptr, array[0]);
  ptr++;
  EXPECT_EQ(*ptr, array[1]);
  ptr++;
  EXPECT_EQ(*ptr, array[2]);
  ptr++;
  EXPECT_EQ(*ptr, array[3]);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0128
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | IF.001                |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 11.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the function "f_if, \n
 * which returns the bigger of the two passed values.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can check whether the if-statement has performed right
computation.
 * - <b>Test-Steps:</b>
 * 	- Call the function and check the return value.
 * - <b>Expected Result:</b>
 *  - Return value equals the higher value of the two parameters passed to the
function.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(IF, 001P) {
  int a = 3;
  int b = 4;
  EXPECT_EQ(f_if(a, b), b); // return the bigger value
  EXPECT_EQ(f_if(b, a), b);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0128
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | SWITCH.001            |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 12.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the function "f_switch, \n
 * which returns the switch case itself or the value 99 for a not defined case.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can check whether the switch-statement has performed
right computation.
 * - <b>Test-Steps:</b>
 * 	- Set the switch case to certain value.
 * 	- Call the function with the switch case and check the return value.
 * - <b>Expected Result:</b>
 *  - Return value equals the value which is passed to the switch case.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(SWITCH, 001P) {
  int switch_case = 1;
  EXPECT_EQ(f_switch(switch_case), 1);
  EXPECT_EQ(f_switch(3), 99);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0128
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | SWITCH.002            |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 12.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the function "f_switch, \n
 * which returns the switch case itself or the value 99 for a not defined case.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can check whether the switch-statement has performed
right computation.
 * - <b>Test-Steps:</b>
 * 	- Set the switch case to a value which is not defined in the switch
case.
 * 	- Call the function with the switch case and check the return value.
 * - <b>Expected Result:</b>
 *  - Return value equals 99 for a not defined case.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(SWITCH, 002P) {
  int switch_case = 7;
  EXPECT_EQ(f_switch(switch_case), 99);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0128
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | FOR.001               |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 12.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the function "f_for, \n
 * which takes two arguments (start_value and inc_value) and increases the
start_value by the value of inc_value.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can check whether the for loop has performed right
computation.
 * - <b>Test-Steps:</b>
 * 	- Set the values for start and inc parameters.
 * 	- Call the function and check the return value.
 * - <b>Expected Result:</b>
 *  - Return value equals the start_value increased by the inc_value.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(FOR, 001P) {
  int start_value = 10;
  int inc_value = 10;
  EXPECT_EQ(f_for(start_value, inc_value), (start_value + inc_value));
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0128
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | WHILE.001             |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 12.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the function "f_while, \n
 * which takes two arguments (start_value and max_value), increases the
start_value till it equals the max_value and returns it.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can check whether the while loop has performed right
computation.
 * - <b>Test-Steps:</b>
 * 	- Set the values for start and max parameters.
 * 	- Call the function and check the return value.
 * - <b>Expected Result:</b>
 *  - Return value equals the max_value.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(WHILE, 001P) {
  int start_value = 10;
  int max_value = 10;
  EXPECT_EQ(f_while(start_value, max_value), max_value);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0129
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | MACRO.001             |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 12.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the macro "multiply, \n
 * which multiplies two values.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify that gtest can check whether the defined macro performs as
expected.
 * - <b>Test-Steps:</b>
 * 	- Call the macro with the arguments and check the result.
 * - <b>Expected Result:</b>
 *  - Product of the passed values.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(MACRO, 001P) {
  int a = 3;
  int b = 4;
  EXPECT_EQ(multiply(a, b), 12);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0131
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | CLASS.001             |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 14.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the Test_Class and its methods "f_base_get" and "f_base_set" \n
 * which assign the value of the public variable to the private variable and
returns its value.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can test the member of the class.
 * - <b>Test-Steps:</b>
 *  - Create an instance of the class.
 *  - Set the public variable to a certain value.
 *  - Call the method of the class and check the return value.
 * - <b>Expected Result:</b>
 *  - The class method returns the value of the private variable which is set
internal to the value of the public variable.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(CLASS, 001P) {
  Base_Class test_object;

  test_object.public_base_class_var = 7;
  test_object.f_base_set(test_object.public_base_class_var);
  EXPECT_EQ(test_object.f_base_get(), test_object.public_base_class_var);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0132
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | OVERLOAD.001          |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 17.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the function "f_overload, \n
 * which is an overloaded function and returns the sum of the parameters.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can test an overloaded function.
 * - <b>Test-Steps:</b>
 *  - Call the function with two parameters and check the return value
 *  - Call the function with three parameters and check the return value
 * - <b>Expected Result:</b>
 *  - Product of the passed two parameter values.
 *  - Product of the passed three parameter values.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(OVERLOAD, 001P) {
  int a = 3;
  int b = 7;
  int c = 9;

  EXPECT_EQ(f_overload(a, b), 10);
  EXPECT_EQ(f_overload(a, b, c), 19);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0130
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | TEMPLATES.001         |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 17.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the function "f_template, \n
 * which is a template function to perform calculations with different variable
types.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can test a template function.
 * - <b>Test-Steps:</b>
 *  - Call the function with two parameters and check the return value
 *  - Call the function with three parameters and check the return value
 * - <b>Expected Result:</b>
 *  - Product of the passed two parameter values.
 *  - Product of the passed three parameter values.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(TEMPLATES, 001P) {
  int a = 15;
  int b = 2;

  EXPECT_EQ(f_template(a, b), 7);
  EXPECT_EQ(f_template((double)a, (double)b), 7.5);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0136
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | DerivedClass.001      |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 14.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the Derived_Class and its members, \n
 * which assign the value of the public variable to the private variable and
returns its value.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can test the member of the class.
 * - <b>Test-Steps:</b>
 *  - Create an instance of the derived class.
 *  - Set the public variable of the base class to a certain value.
 *  - Call the method of the base class and check the return value.
 *
 *
 * - <b>Expected Result:</b>
 *  - The class method returns the value of the private variable which is set
internal to the value of the public variable.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(DerivedClass, 001P) {
  Derived_Class test_object;

  test_object.public_base_class_var = 7;

  test_object.f_base_set(test_object.public_base_class_var);
  EXPECT_EQ(test_object.f_base_get(), test_object.public_base_class_var);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0136
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | DerivedClass.002      |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 14.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the Derived_Class and its members, \n
 * which assign the value of the public variable to the private variable and
returns its value.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can test the member of the class.
 * - <b>Test-Steps:</b>
 *  - Create an instance of the derived class.
 *  - Set the public variable of the base class to a certain value.
 *  - Call the method of the base class and check the return value.
 *
 *
 * - <b>Expected Result:</b>
 *  - The class method returns the value of the private variable which is set
internal to the value of the public variable.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(DerivedClass, 002P) {
  Derived_Class test_object;

  test_object.public_derived_class_var = 7;

  test_object.f_derived_set(test_object.public_derived_class_var);
  EXPECT_EQ(test_object.f_derived_get(), test_object.public_derived_class_var);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0136, \Req SysRS_0135
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | FriendClass.001       |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 14.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the function "f_get_privat_var_of_base_class, \n
 * which returns the value of the private variable of the base class.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can test the member of the class with respect to
access specifier.
 * - <b>Test-Steps:</b>
 *  - Create an instance of the base class and a friend class.
 *  - Set the private variable of the base class to a certain value.
 *  - Call the friend class method to get the private variable of the base class
and check the result.
 * - <b>Expected Result:</b>
 *  - The return value of the friend class method equals the value which was set
directly over the base class object.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(FriendClass, 001P) {
  Base_Class base_obj;
  int test_var = 42;
  base_obj.f_base_set(test_var);

  Friend_Class friend_obj;
  EXPECT_EQ(friend_obj.f_get_privat_var_of_base_class(base_obj), test_var);
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0134
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | ENUM.001              |
| :---------- | :-------------------- |
| Author      | R. Brandner           |
| Last Change | 20.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the function "f_enum, \n
 * which returns the next weekday as an enum variable.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can test an enum structure.
 * - <b>Test-Steps:</b>
 *  - Create a variable called "today" of the type Weekday and set it to a
certain day of the week.
 *  - Call the function with this variable and check whether the return value is
the next weekday.
 * - <b>Expected Result:</b>
 *  - The class method returns the value of the private variable which is set
internal to the value of the public variable.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(ENUM, 001P) {
  today = Weekday::wednesday;
  tomorrow = f_enum(today);
  EXPECT_EQ(tomorrow, Weekday::thursday);
}

/** \brief
 * This is a sample function which returns a value after a do-while loop.
 *
 * \Author MRU
 * \Status done
 * \Req SysRS_0120
 * \Reviewer RBR
 *
 */
int Do_While_Fct_CC(int a) {
  int ctr = 0;
  do {
    a++;
    ctr++;
  } while (ctr < 5);
  return a;
}

/** @brief
 *
 * \Author RBR
 * \Status done
 * \Req __________pass
 * \Req SysRS_0128
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | DOWHILE.001           |
| :---------- | :-------------------- |
| Author      | D. Stolp              |
| Last Change | 16.10.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, 21.09.18         |

 * Tests the function "Do_While_Fct_CC, \n
 * which returns an int after a do-while loop.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can test a do while loop.
 * - <b>Test-Steps:</b>
 *  - Call the function Do_While_Fct_CC
 * - <b>Expected Result:</b>
 *  - Input Parameter + 5, which is in that case 2+5 =7
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(DOWHILE, 001P) { EXPECT_EQ(Do_While_Fct_CC(2), 7); }

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0140
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | BITSHIFT              |
| ----------- | --------------------- |
| Author      | D. Stolp              |
| Last Change | 12.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, Date             |

 * Tests whether gtest can handle bitoperations.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can check whether bitoperations are working as
expected.
 * - <b>Test-Steps:</b>
 * 	- Define a variable.
 *  - Perform a bitshift
 * 	- Call the function and check if the bitoperation behave as expected
 * - <b>Expected Result:</b>
 *  - PASSED: bit will be shifted on time to the left.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(BITSHIFT, 001P) {
  char c = 1;
  c = c << 1;
  EXPECT_EQ(c, 2);
}

/** \brief
 * This is a sample function which returns a static increment counter
 *
 * \Author DST
 * \Status done
 * \Req SysRS_0135
 * \Reviewer MRU
 *
 */
int f_static_Ctr() {
  static int static_ctr = 0;
  static_ctr++;
  return static_ctr;
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0135
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | STATIC.001            |
| :---------- | :-------------------- |
| Author      | D. Stolp              |
| Last Change | 12.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, Date             |

 * Tests the function "f_static_Ctr", \n
 * which return a static incrementing counter
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can check whether static operations are working as
expected.
 * - <b>Test-Steps:</b>
 * 	- Define a variable.
 * 	- Call the function and check if the static counter increments as
expected
 * - <b>Expected Result:</b>
 *  - PASSED: the counter increments (first call = 1, second call = 2)
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(STATIC, 001P) {
  EXPECT_EQ(f_static_Ctr(), 1);
  EXPECT_EQ(f_static_Ctr(), 2);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0138
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | AUTO.001              |
| :---------- | :-------------------- |
| Author      | D. Stolp              |
| Last Change | 12.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, Date             |

 * Tests the C++ Keyword "auto", \n
 * which sets automatically the type for a variable.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can check C++ keywords ("auto") is working as
expected.
 * - <b>Test-Steps:</b>
 * 	- Define a variable (std::vector).
 * 	- Call the function and check if "auto" increments as expected from the
starting- to the end point of the array.
 * - <b>Expected Result:</b>
 *  - PASSED: Auto works just in the range of a vector.
 *
 *  \latexonly \newpage \endlatexonly
 */

TEST(AUTO, 001P) {
  std::vector<int> v;
  int ctr = 0;
  for (int i = 0; i < 10; i++) {
    v.push_back(i);
  }

  for (auto i = v.begin(); i != v.end(); i++) {
    ctr++;
  }
  EXPECT_EQ(ctr, 10);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0134
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | STRUCT.001            |
| :---------- | :-------------------- |
| Author      | D. Stolp              |
| Last Change | 12.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, Date             |

 * Tests the C/C++ feature struct, \n
 * which sets automatically the type for a variable.
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can works with structs as expected.
 * - <b>Test-Steps:</b>
 * 	- Define a struct (Point).
 * 	- Initialize struct and its variables
 * - <b>Expected Result:</b>
 *  - PASSED: x and y are correctly initialized.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(STRUCT, 001P) {
  typedef struct {
    int x;
    int y;
  } Point;
  Point p;
  p.x = 3;
  p.y = p.x;
  EXPECT_EQ(p.x, 3);
  EXPECT_EQ(p.y, 3);
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0137
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | LAMBDA.001            |
| :---------- | :-------------------- |
| Author      | D. Stolp              |
| Last Change | 12.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, Date             |

 * Tests the C/C++ feature lambda expressions, \n
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can work with lambda expressions as expected.
 * - <b>Test-Steps:</b>
 * 	- Define a function with an "inner" lambda-function
 * - <b>Expected Result:</b>
 *  - PASSED: given string will be returned in upper case.
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(LAMBDA, 001P) {
  std::string s("hello");
  std::transform(
      s.begin(), s.end(), s.begin(),
      [](unsigned char c) -> unsigned char { return std::toupper(c); });

  const char *c = s.c_str();
  EXPECT_STRCASEEQ(c, "HELLO");
}

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_0139
 * \Reviewer MRU
 *
 * \hideinitializer

| Testobject  | SharedPtr.001         |
| :---------- | :-------------------- |
| Author      | D. Stolp              |
| Last Change | 12.09.2018            |
| DUT Version | Type git hash here... |
| Review      | MRU, Date             |

 * Tests the C/C++ feature shared ptr, \n
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- None.
 * - <b>Test-Goal:</b>
 * 	- Verify if gtest can work with shared pointers as expected.
 * - <b>Test-Steps:</b>
 * 	- Define some shared pointers with different allocated memory
 * - <b>Expected Result:</b>
 *  - PASSED: p1 = 0, p2 = 0, p3 = 1, p4 = 1, p5 = 2, p6 =0, p7 = 2, p8 = 1, p9
= 2
 *
 *  \latexonly \newpage \endlatexonly
 */
TEST(SharedPtr, 001P) {
  struct C {
    int *data;
  };
  std::shared_ptr<int> p1;
  std::shared_ptr<int> p2(nullptr);
  std::shared_ptr<int> p3(new int);
  std::shared_ptr<int> p4(new int, std::default_delete<int>());
  std::shared_ptr<int> p5(
      new int, [](int *p) { delete p; }, std::allocator<int>());
  std::shared_ptr<int> p6(p5);
  std::shared_ptr<int> p7(std::move(p6));
  std::shared_ptr<int> p8(std::unique_ptr<int>(new int));
  std::shared_ptr<C> obj(new C);
  std::shared_ptr<int> p9(obj, obj->data);
  EXPECT_EQ(p1.use_count(), 0);
  EXPECT_EQ(p2.use_count(), 0);
  EXPECT_EQ(p3.use_count(), 1);
  EXPECT_EQ(p4.use_count(), 1);
  EXPECT_EQ(p5.use_count(), 2);
  EXPECT_EQ(p6.use_count(), 0);
  EXPECT_EQ(p7.use_count(), 2);
  EXPECT_EQ(p8.use_count(), 1);
  EXPECT_EQ(p9.use_count(), 2);
}
