//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/swc/category/ucm/lib/swc/category.h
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

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

class Category : virtual protected ucm::mock::Sequence
{
private:
    explicit Category(fun::string&&) noexcept {}

public:
    static void set_maxlen(std::size_t) noexcept {}

    static fun::Result<Category, err::Error> create(const char*) noexcept
    {
        return pop<fun::Result<Category, err::Error>>();
    }

    static fun::Result<Category, err::Error> create(fun::string&&) noexcept
    {
        if (pop<bool>()) {
            return fun::Result<Category, err::Error>::FromValue(
                pop<Category>());
        }
        return fun::Result<Category, err::Error>::FromError(pop<err::Error>());
    }

    explicit Category() noexcept = default;

    Category(Category&&)      = default;
    Category(Category const&) = default;

    Category& operator=(Category&&)      = default;
    Category& operator=(Category const&) = default;

    ~Category() = default;

    const fun::string& name() const noexcept
    {
        return pop<const fun::string&>();
    }
};

inline std::ostream& operator<<(std::ostream& os, const Category&) noexcept
{
    return os;
}

inline bool operator==(const Category&, const Category&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

inline bool operator!=(const Category&, const Category&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

inline bool operator<(const Category&, const Category&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

inline bool operator>(const Category&, const Category&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

inline bool operator<=(const Category&, const Category&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

inline bool operator>=(const Category&, const Category&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_SWC__CATEGORY_H_
