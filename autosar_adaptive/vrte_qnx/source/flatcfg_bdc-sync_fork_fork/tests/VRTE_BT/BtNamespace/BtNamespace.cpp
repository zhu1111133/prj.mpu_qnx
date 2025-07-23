/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "flatcfg/flatcfg.h"

#include <gtest/gtest.h>
#include <type_traits>

/// @brief Member value is false
template <class T, class = void>
struct is_defined
{
    static constexpr bool value = false;
};

template <class T, class U> constexpr bool is_defined<T, U>::value;

/// @brief   Member value is true if T is defined (i.e. not an incomplete type)
/// @details Relies on sizeof(T) being ill-formed for an incomplete T (n4140 expr.sizeof#1).
///          If T is incomplete, sizeof(T) being ill-formed will make this specialisation also
///          ill-formed, forcing the compiler to use the other one (where member value is false).
template <class T>
struct is_defined<T, std::enable_if_t<(sizeof(T) > 0)>>
{
    static constexpr bool value = true;
};

template <class T> constexpr bool is_defined<T, std::enable_if_t<(sizeof(T) > 0)>>::value;

#ifdef __cpp_inline_variables
/// @brief Helper variable template equivalent to is_defined<T>::value (requires C++17)
template <class T>
inline constexpr bool is_defined_v = is_defined<T>::value;
#endif

// declaration of class being tested to avoid compilation error if it doesn't exist
namespace flatcfg
{
class FlatCfg;
}

/// @brief Check that class FlatCfg is defined in namespace flatcfg
TEST(BtNamespace, NsForFlatCfgIsCorrect) { ASSERT_TRUE(is_defined<flatcfg::FlatCfg>::value); }

/// @brief Generic main for tests, returns 0 if all tests run successfully
int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}