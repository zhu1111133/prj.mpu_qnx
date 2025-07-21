//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/hrecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__HRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__HRECORD_H_

#include "ucm/lib/fun/vector.h"
#include <iostream>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/types.h"
#include "ucm/lib/swc/depunit.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

class HRecord
{
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    static constexpr bool move_noexcept{
        std::is_nothrow_move_constructible<DepUnit>::value &&
        std::is_nothrow_move_constructible<unique_type>::value &&
        std::is_nothrow_move_constructible<tstamp_type>::value &&
        std::is_nothrow_move_constructible<action_type>::value &&
        std::is_nothrow_move_constructible<aerror_type>::value};

#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc__HRecord, CTor1);
    FRIEND_TEST(Test_ucm_lib_swc__HRecord, CTor2);
    FRIEND_TEST(Test_ucm_lib_swc__HRecord, CTor3);
    FRIEND_TEST(Test_ucm_lib_swc__HRecord, CTor4);
    FRIEND_TEST(Test_ucm_lib_swc__HRecord, CTor5);
    FRIEND_TEST(Test_ucm_lib_swc__HRecord, CTor6);
    FRIEND_TEST(Test_ucm_lib_swc__HRecord, CTor7);
    FRIEND_TEST(Test_ucm_lib_swc__HRecord, CTor8);
    FRIEND_TEST(Test_ucm_lib_swc__HRecord, CTor9);
    FRIEND_TEST(Test_ucm_lib_swc__HRecord, MoveMembers1);
    FRIEND_TEST(Test_ucm_lib_swc__HRecord, MoveMembers2);
#endif

public:
    static tstamp_type timestamp() noexcept;

    explicit HRecord() = default;

    explicit HRecord(unique_type&& unique, unique_type&& cookie,
                     DepUnit&& swunit, tstamp_type&& tstamp,
                     action_type&& action, result_type&& resolution,
                     aerror_type&& aerror) noexcept(move_noexcept);

    explicit HRecord(unique_type unique, unique_type cookie, DepUnit&& swunit,
                     tstamp_type tstamp, const action_type& action,
                     const result_type& resolution,
                     const aerror_type& aerror) noexcept(move_noexcept);

    explicit HRecord(DepUnit&& swunit, tstamp_type&& tstamp,
                     action_type&& action, result_type&& resolution,
                     aerror_type&& aerror) noexcept(move_noexcept);

    explicit HRecord(DepUnit&& swunit, tstamp_type tstamp,
                     const action_type& action, const result_type& resolution,
                     const aerror_type& aerror) noexcept(move_noexcept);

    HRecord(HRecord&&)      = default;
    HRecord(HRecord const&) = default;

    HRecord& operator=(HRecord&&)      = default;
    HRecord& operator=(HRecord const&) = default;

    virtual ~HRecord() = default;

    /// @brief Get the DepUnit of the HRecord.
    /// @return A DepUnit object of the HRecord.
    DepUnit& swunit() & noexcept;

    /// @brief Get the Unique_type of the HRecord.
    /// @return unique_type of HRecord.
    unique_type& unique() & noexcept;

    /// @brief Get the Cookie of the HRecord.
    /// @return cookie of unique_type of HRecord.
    unique_type& cookie() & noexcept;

    /// @brief Get the tstamp of the HRecord.
    /// @return tstamp of HRecord.
    tstamp_type& tstamp() & noexcept;

    /// @brief Get the action of the HRecord.
    /// @return action of HRecord.
    action_type& action() & noexcept;

    /// @brief Get the resolution of the HRecord.
    /// @return resolution of HRecord.
    result_type& resolution() & noexcept;

    /// @brief Get the aerror of the HRecord.
    /// @return aerror of HRecord.
    aerror_type& aerror() & noexcept;

    /// @brief Get the DepUnit of the HRecord.
    /// @return A DepUnit object of the HRecord.
    DepUnit swunit() && noexcept;

    /// @brief Get the Unique_type of the HRecord.
    /// @return unique_type of HRecord.
    unique_type unique() && noexcept;

    /// @brief Get the Cookie of the HRecord.
    /// @return cookie of unique_type of HRecord.
    unique_type cookie() && noexcept;

    /// @brief Get the tstamp of the HRecord.
    /// @return tstamp of HRecord.
    tstamp_type tstamp() && noexcept;

    /// @brief Get the action of the HRecord.
    /// @return action of HRecord.
    action_type action() && noexcept;

    /// @brief Get the aerror of the HRecord.
    /// @return aerror of HRecord.
    aerror_type aerror() && noexcept;

    /// @brief Get the resolution of the HRecord.
    /// @return resolution of HRecord.
    result_type resolution() && noexcept;

    /// @brief Get the DepUnit of the HRecord.
    /// @return A DepUnit object of the HRecord.
    const DepUnit& swunit() const& noexcept;

    /// @brief Get the Unique_type of the HRecord.
    /// @return unique_type of HRecord.
    const unique_type& unique() const& noexcept;

    /// @brief Get the Cookie of the HRecord.
    /// @return cookie of unique_type of HRecord.
    const unique_type& cookie() const& noexcept;

    /// @brief Get the tstamp of the HRecord.
    /// @return tstamp of HRecord.
    const tstamp_type& tstamp() const& noexcept;

    /// @brief Get the action of the HRecord.
    /// @return action of HRecord.
    const action_type& action() const& noexcept;

    /// @brief Get the aerror of the HRecord.
    /// @return aerror of HRecord.
    const aerror_type& aerror() const& noexcept;

    /// @brief Get the resolution of the HRecord.
    /// @return resolution of HRecord.
    const result_type& resolution() const& noexcept;

    /// @brief Get the SWName of DepUnit of the HRecord.
    /// @return A String containing the SWName.
    const fun::string& swname() const noexcept;

    /// @brief Get the Version of DepUnit of the HRecord.
    /// @return A Version object containing the Version of the DepUnit.
    const Version& version() const noexcept;

protected:
    DepUnit swunit_{};
    unique_type unique_{};
    unique_type cookie_{};
    tstamp_type tstamp_{};
    action_type action_{};
    result_type resolution_{};
    aerror_type aerror_{};
};

std::ostream& operator<<(std::ostream& os, const HRecord& rec);

inline DepUnit& HRecord::swunit() & noexcept
{
    return swunit_;
}

inline unique_type& HRecord::unique() & noexcept
{
    return unique_;
}

inline unique_type& HRecord::cookie() & noexcept
{
    return cookie_;
}

inline tstamp_type& HRecord::tstamp() & noexcept
{
    return tstamp_;
}

inline action_type& HRecord::action() & noexcept
{
    return action_;
}

inline aerror_type& HRecord::aerror() & noexcept
{
    return aerror_;
}

inline result_type& HRecord::resolution() & noexcept
{
    return resolution_;
}

inline DepUnit HRecord::swunit() && noexcept
{
    return std::move(swunit_);
}

inline unique_type HRecord::unique() && noexcept
{
    return std::move(unique_);
}

inline unique_type HRecord::cookie() && noexcept
{
    return std::move(cookie_);
}

inline tstamp_type HRecord::tstamp() && noexcept
{
    return std::move(tstamp_);
}

inline action_type HRecord::action() && noexcept
{
    return std::move(action_);
}

inline aerror_type HRecord::aerror() && noexcept
{
    return std::move(aerror_);
}

inline result_type HRecord::resolution() && noexcept
{
    return resolution_;
}

inline const unique_type& HRecord::unique() const& noexcept
{
    return unique_;
}

inline const unique_type& HRecord::cookie() const& noexcept
{
    return cookie_;
}

inline const DepUnit& HRecord::swunit() const& noexcept
{
    return swunit_;
}

inline const tstamp_type& HRecord::tstamp() const& noexcept
{
    return tstamp_;
}

inline const action_type& HRecord::action() const& noexcept
{
    return action_;
}

inline const aerror_type& HRecord::aerror() const& noexcept
{
    return aerror_;
}

inline const result_type& HRecord::resolution() const& noexcept
{
    return resolution_;
}

inline const fun::string& HRecord::swname() const noexcept
{
    return swunit_.swname();
}

inline const Version& HRecord::version() const noexcept
{
    return swunit_.version();
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__HRECORD_H_
