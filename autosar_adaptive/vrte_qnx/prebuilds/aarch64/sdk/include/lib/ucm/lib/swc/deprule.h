//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/deprule.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__DEPRULE_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__DEPRULE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/types.h"
#include "ucm/lib/swc/depunit.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

class DepRule
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc__DepRule, CTor1);
    FRIEND_TEST(Test_ucm_lib_swc__DepRule, CTor2);
    FRIEND_TEST(Test_ucm_lib_swc__DepRule, Compare_false);
    FRIEND_TEST(Test_ucm_lib_swc__DepRule, Compare_true);
    FRIEND_TEST(Test_ucm_lib_swc__DepRule, Relation);
    FRIEND_TEST(Test_ucm_lib_swc__DepRule, OperatorEQ);
    FRIEND_TEST(Test_ucm_lib_swc__DepRule, OperatorGT);
    FRIEND_TEST(Test_ucm_lib_swc__DepRule, OperatorLT);
    FRIEND_TEST(Test_ucm_lib_swc__DepRule, OperatorGE);
    FRIEND_TEST(Test_ucm_lib_swc__DepRule, OperatorLE);
    FRIEND_TEST(Test_ucm_lib_swc__DepRule, OperatorNE);
#endif

public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    static const char* relation_cstr(const Relation& rel) noexcept;

    explicit DepRule(const Relation& rule, DepUnit&& unit) noexcept(
        std::is_nothrow_move_constructible<DepUnit>::value);
    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    DepRule(DepRule&&)      = default;
    DepRule(DepRule const&) = default;

    DepRule& operator=(DepRule&&)      = default;
    DepRule& operator=(DepRule const&) = default;

    ~DepRule() = default;

    /// @brief Compare the DepUnit object passed in the args to the DepUnit
    ///        object in the DepRule.
    /// @param[in] unit A DepUnit object to compare.
    /// @return true if unit of this DepRule object matches to the unit passed
    ///         in the arguments, false if not.
    bool compare(const DepUnit& unit) const noexcept;

    /// @brief Get the DepRule object.
    /// @return A const reference to a DepRule object.
    const Relation& rule() const noexcept;

    /// @brief Get the DepUnit object.
    /// @return A const reference to a DepUnit object.
    const DepUnit& unit() const noexcept;

    /// @brief Get the SWName object.
    /// @return A const reference to a SWName object.
    const fun::string& swname() const noexcept;

    /// @brief Get the Version object.
    /// @return A const reference to a Version object.
    const Version& version() const noexcept;

private:
    Relation rule_;
    DepUnit unit_;

    /// @brief Compare versions of DepUnit objects.
    /// @return True if Version matches, false if not.
    UCMSResult<bool> vcompare(const DepUnit& unit) const noexcept;
};

std::ostream& operator<<(std::ostream& os, const DepRule& rule) noexcept;

bool operator<(const DepRule& lhs, const DepRule& rhs) noexcept;
bool operator>(const DepRule& lhs, const DepRule& rhs) noexcept;
bool operator<=(const DepRule& lhs, const DepRule& rhs) noexcept;
bool operator>=(const DepRule& lhs, const DepRule& rhs) noexcept;
bool operator==(const DepRule& lhs, const DepRule& rhs) noexcept;
bool operator!=(const DepRule& lhs, const DepRule& rhs) noexcept;

inline const Relation& DepRule::rule() const noexcept
{
    return rule_;
}

inline const DepUnit& DepRule::unit() const noexcept
{
    return unit_;
}

inline const fun::string& DepRule::swname() const noexcept
{
    return unit_.swname();
}

inline const Version& DepRule::version() const noexcept
{
    return unit_.version();
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__DEPRULE_H_
