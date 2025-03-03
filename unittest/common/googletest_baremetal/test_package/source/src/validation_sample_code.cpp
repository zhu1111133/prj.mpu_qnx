

#include "SampleCode.hpp"
#include <iostream>
#include <math.h>
#include <stdexcept>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

using namespace std;

function_informations gfnn;
function_informations gfin;
function_informations gfii;
function_informations ifnn;
void Internal_Fct_CC();

// Imported from demo-main.cpp for ARM unresolved redirection.
extern "C" void unresolved_dummy() {}

/** \brief
 * This is a class which provides a private and a public variable and two
 * methods to set and get the value of the private variable.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0131, SysRS_0135, SysRS_0136
 * \Reviewer MRU
 *
 */
void Base_Class_in_SampleCode_CC(); // just used to be documented in doxygen
                                    // (class def. in header)
Base_Class::Base_Class() {
  // cout << "-----------------Standardkonstruktor" << endl;
}
Base_Class::~Base_Class() {}
Base_Class::Base_Class(int a) {
  public_base_class_var = a;
  // cout << " --------------- Benutzerdefinierter Konstruktor" << endl;
}
void Base_Class::f_base_set(int new_value) {
  private_base_class_var = new_value;
}
int Base_Class::f_base_get() { return private_base_class_var; }
bool Base_Class::operator==(const Base_Class &rhs) {
  if (private_base_class_var == rhs.private_base_class_var) {
    return true;
  } else {
    return false;
  }
}
bool Base_Class::operator<(const Base_Class &rhs) {

  if (private_base_class_var < rhs.private_base_class_var) {
    return true;
  } else {
    return false;
  }
}

/** \brief
 * This is a class which provides a methods to get the value of the private
 * variable of the base class.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0135, SysRS_0136
 * \Reviewer MRU
 *
 */
void Friend_Class_in_SampleCode_CC(); // just used to be documented in doxygen
                                      // (class def. crashes)
Friend_Class::Friend_Class() {}
Friend_Class::~Friend_Class() {}
int Friend_Class::f_get_privat_var_of_base_class(Base_Class obj) {
  return obj.private_base_class_var;
}
/** \brief
 * This is a derived class which provides a private and a public variable and
 * two methods to set and get the value of the private variable.
 *
 * \Author RBR
 * \Status done
 * \Req SysRS_0131, SysRS_0135, SysRS_0136
 * \Reviewer MRU
 *
 */
void Derived_Class_in_SampleCode_CC(); // just used to be documented in doxygen
                                       // (class def. crashes)
Derived_Class::Derived_Class() {}
Derived_Class::~Derived_Class() {}
int Derived_Class::f_derived_get() { return private_derived_class_var; }
void Derived_Class::f_derived_set(int new_value) {
  private_derived_class_var = new_value;
}

/** \brief
 * This is Sample Function to be tested by API Tests.
 *
 * \Author MRU
 * \Status done
 * \Reviewer RBR
 *
 * \Req SysRS_0001 \Req SysRS_0002 \Req SysRS_0003 \Req SysRS_0004 \Req
 * SysRS_0005 \Req SysRS_0006 \Req SysRS_0007 \Req SysRS_0008 \Req SysRS_0009
 * \Req SysRS_0010 \Req SysRS_0011 \Req SysRS_0012 \Req SysRS_0013 \Req
 * SysRS_0014 \Req SysRS_0015 \Req SysRS_0016 \Req SysRS_0017 \Req SysRS_0018
 * \Req SysRS_0019 \Req SysRS_0020 \Req SysRS_0021 \Req SysRS_0035 \Req
 * SysRS_0039 \Req SysRS_0050
 *
 */
char API_TFct_CC(char para) { return para; }

float API_TFct_CC_Float(float para1) { return para1; }

double API_TFct_CC_Double(double para2) { return para2; }

/** \brief
 * This is a sample function without return values or parameters.
 *
 * \Author MRU
 * \Status done
 * \Req SysRS_0052
 * \Reviewer RBR
 *
 */
void Global_Fct_NoReturn_NoParam_CC() {
  gfnn.call_counter++;
  if (gfnn.call_counter > 3) {
    Internal_Fct_CC();
  } else {
    // Do nothing...
  }
}

/** \brief
 * This is a sample function with return values and without parameters.
 *
 * \Author MRU
 * \Status done
 * \Req SysRS_0054
 * \Reviewer RBR
 *
 */
int Global_Fct_IntReturn_NoParam_CC() {
  Global_Fct_NoReturn_NoParam_CC();
  gfin.call_counter++;
  return gfin.call_counter + 3;
}

/** \brief
 * This is a sample function with return values and parameters.
 *
 * \Author MRU
 * \Status done
 * \Req SysRS_0055
 * \Reviewer RBR
 *
 */
int Global_Fct_IntReturn_IntParam_CC(int param) {
  Global_Fct_NoReturn_NoParam_CC();
  gfii.call_counter++;
  gfii.param_value_int = param;
  return param + 7;
}

/** \brief
 * This is a sample function wich calls an internal function
 *
 * \Author MRU
 * \Status done
 * \Req SysRS_0059
 * \Reviewer RBR
 *
 */
void Internal_Fct_CC() {
  ifnn.call_counter++;
  while (ifnn.call_counter < 5) {
    Global_Fct_IntReturn_IntParam_CC(88);
  }
}

/** \brief
 * This is a sample function with pointer parameter.
 *
 * \Author MRU
 * \Status done
 * \Req SysRS_0046 \Req SysRS_0045
 * \Reviewer RBR
 *
 */
int ISO_TFct_Pointer_Param_CC(int *iptr) {
  if (!iptr) {
#if GTEST_HAS_EXCEPTIONS
    printf("Null pointer detected.\n");
    throw 42;
#else
    return 0;
#endif
  } else {
    return *iptr;
  }
}

/** \brief
 * This is a sample function for boundary tests.
 *
 * \Author MRU
 * \Status done
 * \Req SysRS_0041 \Req SysRS_0042
 * \Reviewer RBR
 *
 */
bool ISO_TFct_Valid_Date_CC(int dd, int mm, int yy) {
  bool valid = false;
  // check year
  if (yy >= 1900 && yy <= 9999) {
    // check month
    if (mm >= 1 && mm <= 12) {
      // check days
      if ((dd >= 1 && dd <= 31) && (mm == 1 || mm == 3 || mm == 5 || mm == 7 ||
                                    mm == 8 || mm == 10 || mm == 12)) {
        printf("Date is valid.\n");
        valid = true;
      } else if ((dd >= 1 && dd <= 30) &&
                 (mm == 4 || mm == 6 || mm == 9 || mm == 11)) {
        printf("Date is valid.\n");
        valid = true;
      } else if ((dd >= 1 && dd <= 28) && (mm == 2)) {
        printf("Date is valid.\n");
        valid = true;
      } else if (dd == 29 && mm == 2 &&
                 (yy % 400 == 0 || (yy % 4 == 0 && yy % 100 != 0))) {
        printf("Date is valid.\n");
        valid = true;
      } else {
        printf("Day is invalid.\n");
        valid = false;
      }
    } else {
      printf("Month is not valid.\n");
      valid = false;
    }
  } else {
    printf("Year is not valid.\n");
    valid = false;
  }

  return valid;
}
#if GTEST_HAS_EXCEPTIONS
/** \brief
 * This is a sample function for throwing exceptions.
 *
 * \Author MRU
 * \Status done
 * \Req SysRS_0032 \Req SysRS_0133
 * \Req SysRS_0031 \Req SysRS_0080 \Req SysRS_0081 \Req SysRS_0078
 * \Reviewer RBR
 *
 */
void TFct_Throw_Exception(int a, int b) {
  if (a > b) {
    printf("Throwing an integer exception.\n");
    throw 42;
  }
}

/** \brief
 * This is a sample function for catching exceptions.
 *
 * \Author MRU
 * \Status done
 * \Req SysRS_0041 \Req SysRS_0133
 * \Reviewer RBR
 *
 */
void TFct_Catch_Exception(int a, int b) {
  try {
    if (a > b) {
      printf("Throwing an integer exception.\n");
      throw 42;
    }
  } catch (int i) {
    printf("The integer exception was caught, error: %d", i);
  }
}
#endif
/** @}*/
