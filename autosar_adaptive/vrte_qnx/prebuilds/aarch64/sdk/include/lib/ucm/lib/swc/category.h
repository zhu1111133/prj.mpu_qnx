//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/category.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_SWC__CATEGORY_H_
#define UCMS_PLATFORM__UCM_LIB_SWC__CATEGORY_H_

#include <iostream>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/fun/string.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

/// @class Category category.h ucm/lib/swc/category.h
/// @ingroup bosch_vrte_ucm_lib_swc
/// @brief SwC Category representation.
///
class Category
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_swc__Category, set_maxlen);
    FRIEND_TEST(TestUT__ucm_lib_swc__Category, create1);
    FRIEND_TEST(TestUT__ucm_lib_swc__Category, create2);
    FRIEND_TEST(TestUT__ucm_lib_swc__Category, iostream);
    FRIEND_TEST(TestUT__ucm_lib_swc__Category, subset);
    FRIEND_TEST(TestUT__ucm_lib_swc__Category, equality);
    FRIEND_TEST(TestUT__ucm_lib_swc__Category, comparisson);
#endif

private:
    /// @brief Default maximum length of category name.
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static std::size_t default_max_length{32U};

    /// @brief Variable to hold the maximum length of category name.
    static std::size_t max_length;

private:
    explicit Category(fun::string&& name) noexcept;

public:
    /// @brief Set the maximum accepted category name length.
    static void set_maxlen(std::size_t size) noexcept;

    static bool subset(const Category& lhs, const Category& rhs) noexcept;

    /// @brief Create a Category object or return an error.
    static fun::Result<Category, err::Error> create(const char* name) noexcept;

    /// @brief Create a Category object or return an error.
    static fun::Result<Category, err::Error>
    create(fun::string&& name) noexcept;

    explicit Category() noexcept = default;

    Category(Category&&)      = default;
    Category(Category const&) = default;

    Category& operator=(Category&&)      = default;
    Category& operator=(Category const&) = default;

    ~Category() = default;

    /// @brief Get the name of the category.
    /// @return Reference to the name fun::string.
    const fun::string& name() const noexcept;

private:
    fun::string name_{};
};

inline const fun::string& Category::name() const noexcept
{
    return name_;
}

inline std::ostream& operator<<(std::ostream& os, const Category& cat) noexcept
{
    os << "Category[" << cat.name() << "]";
    return os;
}

inline bool operator==(const Category& lhs, const Category& rhs) noexcept
{
    return lhs.name() == rhs.name();
}

inline bool operator!=(const Category& lhs, const Category& rhs) noexcept
{
    return !(lhs == rhs);
}

inline bool operator<(const Category& lhs, const Category& rhs) noexcept
{
    return Category::subset(lhs, rhs);
}

inline bool operator>(const Category& lhs, const Category& rhs) noexcept
{
    return rhs < lhs;
}

inline bool operator<=(const Category& lhs, const Category& rhs) noexcept
{
    return (lhs < rhs) or (lhs == rhs);
}

inline bool operator>=(const Category& lhs, const Category& rhs) noexcept
{
    return (lhs > rhs) or (lhs == rhs);
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_SWC__CATEGORY_H_
