//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/error.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC__ERROR_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC__ERROR_H_

#include "ucm/lib/fun/string.h"
#include <exception>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/mock/sequence.h"
#include "ucm/lib/swc/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

class Error : public std::exception, protected ucm::mock::Sequence
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc__Error, CTor1);
    FRIEND_TEST(Test_ucm_lib_swc__Error, CTor2);
    FRIEND_TEST(Test_ucm_lib_swc__Error, CTor3);
    FRIEND_TEST(Test_ucm_lib_swc__Error, CTor4);
#endif

public:
    explicit Error(fun::string&& text) noexcept(
        std::is_nothrow_constructible<astate_type>::value &&
        std::is_nothrow_constructible<aerror_type>::value &&
        std::is_nothrow_move_constructible<fun::string>::value)
        : text_(std::move(text))
    {}

    explicit Error(const fun::string& text) noexcept(
        std::is_nothrow_constructible<astate_type>::value &&
        std::is_nothrow_constructible<aerror_type>::value &&
        std::is_nothrow_copy_constructible<fun::string>::value)
        : text_(std::move(text))
    {}

    explicit Error(
        const astate_type& astate, const aerror_type& aerror,
        fun::string&&
            text) noexcept(std::is_nothrow_copy_constructible<astate_type>::
                               value &&
                           std::is_nothrow_copy_constructible<
                               aerror_type>::value &&
                           std::is_nothrow_move_constructible<
                               fun::string>::value)
        : text_(std::move(text)), astate_{astate}, aerror_{aerror}
    {}

    explicit Error(
        const astate_type& astate, const aerror_type& aerror,
        const fun::string&
            text) noexcept(std::is_nothrow_copy_constructible<astate_type>::
                               value &&
                           std::is_nothrow_copy_constructible<
                               aerror_type>::value &&
                           std::is_nothrow_copy_constructible<
                               fun::string>::value)
        : text_{text}, astate_{astate}, aerror_{aerror}
    {}

    const char* what() const noexcept override { return pop<const char*>(); }

    virtual ~Error() = default;

private:
    fun::string text_{};
    astate_type astate_{};
    aerror_type aerror_{};
};

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC__ERROR_H_
