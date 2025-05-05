

/** @file SampleCode.hpp */

#ifndef _SAMPLECODE_HPP_
#define _SAMPLECODE_HPP_
#include <gtest/gtest.h>

typedef int myType;
typedef struct {
  int call_counter;
  int return_value_int;
  char return_value_string;
  int param_value_int;
  char param_value_sting;
} function_informations;

void Global_Fct_NoReturn_NoParam_CC();
int Global_Fct_IntReturn_NoParam_CC();
int Global_Fct_IntReturn_IntParam_CC(int);
char API_TFct_CC(char para);
float API_TFct_CC_Float(float para1);
double API_TFct_CC_Double(double para2);
bool ISO_TFct_Valid_Date_CC(int, int, int);
int ISO_TFct_Pointer_Param_CC(int *);
void TFct_Throw_Exception(int, int);
void TFct_Catch_Exception(int, int);

template <class Type> Type f_template(Type, Type);

class Base_Class {
  friend class Friend_Class;

public:
  Base_Class();
  Base_Class(int a);
  virtual ~Base_Class();

  int public_base_class_var;

  int f_base_get();
  void f_base_set(int new_value);

  bool operator==(const Base_Class &rhs);
  bool operator<(const Base_Class &rhs);

private:
  int private_base_class_var;

protected:
};

class Derived_Class : public Base_Class {
public:
  Derived_Class();
  virtual ~Derived_Class();

  void f_derived_set(int new_value);
  int f_derived_get();
  int public_derived_class_var;

private:
  int private_derived_class_var;
};

class Friend_Class {
public:
  Friend_Class();
  virtual ~Friend_Class();

  int f_get_privat_var_of_base_class(Base_Class obj);
};

template <typename FloatingType, typename IntType> union Floating {
  static_assert(
      sizeof(FloatingType) == sizeof(IntType),
      "Can not use this type with different size of FloatingType and IntType");
  typedef FloatingType Raw_t;
  Floating() : f(0.0f) {}
  Floating(FloatingType x) : f(x) {}
  Floating(IntType x) : i(x) {}
  FloatingType f;
  IntType i;
};

template <typename Floating>
typename Floating::Raw_t closeTo(Floating f, bool upper = true) {
  const int maxULPs = 4;
  if (upper) {
    f.i += (maxULPs - 1);
  } else {
    f.i -= (maxULPs - 1);
  }
  return f.f;
}

template <typename Floating>
typename Floating::Raw_t furtherTo(Floating f, bool upper = true) {
  const int maxULPs = 4;
  if (upper) {
    f.i += (maxULPs + 1);
  } else {
    f.i -= (maxULPs + 1);
  }
  return f.f;
}

typedef Floating<float, int32_t> Float_t;
typedef Floating<double, int64_t> Double_t;

#endif /* _SAMPLECODE_HPP_ */
