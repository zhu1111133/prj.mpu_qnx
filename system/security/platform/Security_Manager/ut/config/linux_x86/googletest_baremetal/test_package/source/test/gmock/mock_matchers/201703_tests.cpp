
#include "matchers.hpp"

//\cond
#if __cplusplus >= 201703L
//\endcond

using testing::Optional;
using testing::VariantWith;

/** \brief
 * This is a class which wraps optional arguments.
 * Please note that optional is derived from std::optional which is part of C++
 * since C++17 
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1037
 * \Reviewer DST
 *
 */
class OptionalIntClass {
public:
  typedef int value_type;
  explicit OptionalIntClass(int value) : value_(value), has_value_(true) {}
  OptionalIntClass() : value_(0), has_value_(false) {}
  operator bool() const { return has_value_; }
  const int &operator*() const { return value_; }

private:
  int value_;
  bool has_value_;
};

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1037
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | OptionalTest.001 |
| :---------- | :--------------- |
| Author      | D.Stolp          |
| Last Change | 19.11.2018       |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- Optional sample class is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher Optional() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the matchers
 * 	- Check whether Optional works as expected
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(OptionalTest, 001P) {
  const Matcher<OptionalIntClass> m1 = Optional(1);
  const Matcher<OptionalIntClass> m2 = Optional(Eq(2));
  const Matcher<OptionalIntClass> m3 = Optional(Lt(3));
  OptionalIntClass opt(1);
  EXPECT_TRUE(m1.Matches(opt));
  EXPECT_FALSE(m2.Matches(opt));
  EXPECT_TRUE(m3.Matches(opt));
}

/** \brief
 * This is a class which wraps variant arguments.
 * Please note that optional is derived from std::variant which is part of C++
 * since C++17
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1037
 * \Reviewer DST
 *
 */
class IntOrStringVariant {
public:
  IntOrStringVariant(int i) : i_(i), has_int_(true) {}
  IntOrStringVariant(const std::string &s) : s_(s), has_int_(false) {}

  template <typename T>
  friend bool holds_alternative(const IntOrStringVariant &value) {
    return value.has_int_ == testing::internal::IsSame<T, int>::value;
  }

  template <typename T> friend const T &get(const IntOrStringVariant &value) {
    return value.get_impl(static_cast<T *>(nullptr));
  }

private:
  const int &get_impl(int *) const { return i_; }
  const std::string &get_impl(std::string *) const { return s_; }

  int i_;
  std::string s_;
  bool has_int_;
};

/** @brief
 *
 * \Author DST
 * \Status done
 * \Req __________pass
 * \Req SysRS_1038
 * \Reviewer DST
 *
 * \hideinitializer

| Testobject  | VariantTest.001 |
| :---------- | :-------------- |
| Author      | D.Stolp         |
| Last Change | 14.12.2018      |

 * Test Generic Comparison of GMock
 *
 * - <b>Assumptions:</b>
 * 	- None
 * - <b>Test-Preconditions:</b>
 * 	- VariantWith sample class is defined
 * - <b>Test-Goal:</b>
 * 	- Check whether matcher VariantWith() works as expected
 * - <b>Test-Steps:</b>
 * 	- Instantiate the matchers with an int and a string
 * 	- Check whether VariantWith works as expected
 * - <b>Expected Result:</b>
 *  - PASS
 *  \latexonly \newpage \endlatexonly
 */
TEST(VariantTest, 001P) {
  Matcher<IntOrStringVariant> m = VariantWith<int>(Eq(1));
  EXPECT_TRUE(m.Matches(IntOrStringVariant(1)));

  m = VariantWith<std::string>(Eq("1"));
  EXPECT_TRUE(m.Matches(IntOrStringVariant("1")));
}
//\cond
#endif
//\endcond
