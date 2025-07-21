//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/hrecord.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__HRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__HRECORD_H_

#include "ucm/lib/fun/vector.h"
#include <iostream>

#include "ucm/mock/sequence.h"
#include "ucm/lib/swc/types.h"
#include "ucm/lib/swc/depunit.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

#ifndef UT_MOCK_CONFIG_UCM_LIB_SWC_HRECORD_NO_POP
class HRecord : virtual protected ucm::mock::Sequence
{

    static constexpr bool move_noexcept =
        std::is_nothrow_move_constructible<DepUnit>::value &&
        std::is_nothrow_move_constructible<unique_type>::value &&
        std::is_nothrow_move_constructible<tstamp_type>::value &&
        std::is_nothrow_move_constructible<action_type>::value &&
        std::is_nothrow_move_constructible<aerror_type>::value;

public:
    static tstamp_type timestamp() noexcept { return pop<tstamp_type>(); }

    explicit HRecord() = default;

    explicit HRecord(unique_type&&, unique_type&&, DepUnit&&, tstamp_type&&,
                     action_type&&, result_type&&,
                     aerror_type&&) noexcept(move_noexcept)
    {}

    explicit HRecord(unique_type, unique_type, DepUnit&&, tstamp_type,
                     const action_type&, const result_type&,
                     const aerror_type&) noexcept(move_noexcept)
    {}

    explicit HRecord(DepUnit&&, tstamp_type&&, action_type&&, result_type&&,
                     aerror_type&&) noexcept(move_noexcept)
    {}

    explicit HRecord(DepUnit&&, tstamp_type, const action_type&,
                     const result_type&,
                     const aerror_type&) noexcept(move_noexcept)
    {}

    HRecord(HRecord&&)      = default;
    HRecord(HRecord const&) = default;

    HRecord& operator=(HRecord&&)      = default;
    HRecord& operator=(HRecord const&) = default;

    virtual ~HRecord() = default;

    DepUnit& swunit() & noexcept;
    unique_type& unique() & noexcept;
    unique_type& cookie() & noexcept;
    tstamp_type& tstamp() & noexcept;
    action_type& action() & noexcept;
    aerror_type& aerror() & noexcept;
    result_type& resolution() & noexcept;

    DepUnit swunit() && noexcept;
    unique_type unique() && noexcept;
    unique_type cookie() && noexcept;
    tstamp_type tstamp() && noexcept;
    action_type action() && noexcept;
    aerror_type aerror() && noexcept;
    result_type resolution() && noexcept;

    const DepUnit& swunit() const& noexcept;
    const unique_type& unique() const& noexcept;
    const unique_type& cookie() const& noexcept;
    const tstamp_type& tstamp() const& noexcept;
    const action_type& action() const& noexcept;
    const aerror_type& aerror() const& noexcept;
    const result_type& resolution() const& noexcept;

    const auto& swname() const noexcept;
    const auto& version() const noexcept;

protected:
    DepUnit swunit_{};
    unique_type unique_{};
    unique_type cookie_{};
    tstamp_type tstamp_{};
    action_type action_{};
    result_type resolution_{};
    aerror_type aerror_{};
};

inline std::ostream& operator<<(std::ostream& os, const HRecord&)
{
    return os;
}

inline DepUnit& HRecord::swunit() & noexcept
{
    return pop<DepUnit&>();
}

inline unique_type& HRecord::unique() & noexcept
{
    return pop<unique_type&>();
}

inline unique_type& HRecord::cookie() & noexcept
{
    return pop<unique_type&>();
}

inline tstamp_type& HRecord::tstamp() & noexcept
{
    return pop<tstamp_type&>();
}

inline action_type& HRecord::action() & noexcept
{
    return pop<action_type&>();
}

inline aerror_type& HRecord::aerror() & noexcept
{
    return pop<aerror_type&>();
}

inline result_type& HRecord::resolution() & noexcept
{
    return pop<result_type&>();
}

inline DepUnit HRecord::swunit() && noexcept
{
    return pop<DepUnit>();
}

inline unique_type HRecord::unique() && noexcept
{
    return pop<unique_type>();
}

inline unique_type HRecord::cookie() && noexcept
{
    return pop<unique_type>();
}

inline tstamp_type HRecord::tstamp() && noexcept
{
    return pop<tstamp_type>();
}

inline action_type HRecord::action() && noexcept
{
    return pop<action_type>();
}

inline aerror_type HRecord::aerror() && noexcept
{
    return pop<aerror_type>();
}

inline result_type HRecord::resolution() && noexcept
{
    return pop<result_type>();
}

inline const unique_type& HRecord::unique() const& noexcept
{
    return pop<unique_type const&>();
}

inline const unique_type& HRecord::cookie() const& noexcept
{
    return pop<unique_type const&>();
}

inline const DepUnit& HRecord::swunit() const& noexcept
{
    return pop<DepUnit const&>();
}

inline const tstamp_type& HRecord::tstamp() const& noexcept
{
    return pop<tstamp_type const&>();
}

inline const action_type& HRecord::action() const& noexcept
{
    return pop<action_type const&>();
}

inline const aerror_type& HRecord::aerror() const& noexcept
{
    return pop<aerror_type const&>();
}

inline const result_type& HRecord::resolution() const& noexcept
{
    return pop<result_type const&>();
}

inline const auto& HRecord::swname() const noexcept
{
    return pop<fun::string const&>();
}

inline const auto& HRecord::version() const noexcept
{
    return pop<Version const&>();
}

#else
class HRecord
{

    static constexpr bool move_noexcept =
        std::is_nothrow_move_constructible<DepUnit>::value &&
        std::is_nothrow_move_constructible<unique_type>::value &&
        std::is_nothrow_move_constructible<tstamp_type>::value &&
        std::is_nothrow_move_constructible<action_type>::value &&
        std::is_nothrow_move_constructible<aerror_type>::value;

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

    explicit HRecord(const unique_type& unique, const unique_type& cookie,
                     DepUnit&& swunit, const tstamp_type& tstamp,
                     const action_type& action, const result_type& resolution,
                     const aerror_type& aerror) noexcept(move_noexcept);

    explicit HRecord(DepUnit&& swunit, tstamp_type&& tstamp,
                     action_type&& action, result_type&& resolution,
                     aerror_type&& aerror) noexcept(move_noexcept);

    explicit HRecord(DepUnit&& swunit, const tstamp_type& tstamp,
                     const action_type& action, const result_type& resolution,
                     const aerror_type& aerror) noexcept(move_noexcept);

    HRecord(HRecord&&)      = default;
    HRecord(HRecord const&) = default;

    HRecord& operator=(HRecord&&)      = default;
    HRecord& operator=(HRecord const&) = default;

    virtual ~HRecord() = default;

    DepUnit& swunit() & noexcept;
    unique_type& unique() & noexcept;
    unique_type& cookie() & noexcept;
    tstamp_type& tstamp() & noexcept;
    action_type& action() & noexcept;
    result_type& resolution() & noexcept;
    aerror_type& aerror() & noexcept;

    DepUnit swunit() && noexcept;
    unique_type unique() && noexcept;
    unique_type cookie() && noexcept;
    tstamp_type tstamp() && noexcept;
    action_type action() && noexcept;
    aerror_type aerror() && noexcept;
    result_type resolution() && noexcept;

    const DepUnit& swunit() const& noexcept;
    const unique_type& unique() const& noexcept;
    const unique_type& cookie() const& noexcept;
    const tstamp_type& tstamp() const& noexcept;
    const action_type& action() const& noexcept;
    const aerror_type& aerror() const& noexcept;
    const result_type& resolution() const& noexcept;

    const auto& swname() const noexcept;
    const auto& version() const noexcept;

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

inline const auto& HRecord::swname() const noexcept
{
    return swunit_.swname();
}

inline const auto& HRecord::version() const noexcept
{
    return swunit_.version();
}

inline std::ostream& operator<<(std::ostream& os, const HRecord& rec)
{
    os << "SwC_HRecord(" << rec.swunit() << ", "
       << "unique[" << rec.unique() << "], cookie[" << rec.cookie() << "], "
       << "tstamp[" << rec.tstamp() << "], "
       << "action[" << static_cast<unsigned>(rec.action()) << "], "
       << "resolution[" << static_cast<unsigned>(rec.resolution()) << "], "
       << "aerror[" << static_cast<unsigned>(rec.aerror()) << "])";
    return os;
}

inline tstamp_type HRecord::timestamp() noexcept
{
    const auto p = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               p.time_since_epoch())
        .count();
}

inline HRecord::HRecord(unique_type&& unique, unique_type&& cookie,
                        DepUnit&& swunit, tstamp_type&& tstamp,
                        action_type&& action, result_type&& resolution,
                        aerror_type&& aerror) noexcept(move_noexcept)
    : swunit_(std::move(swunit))
    , unique_(std::move(unique))
    , cookie_(std::move(cookie))
    , tstamp_(std::move(tstamp))
    , action_(std::move(action))
    , resolution_{std::move(resolution)}
    , aerror_(std::move(aerror))
{}

inline HRecord::HRecord(const unique_type& unique, const unique_type& cookie,
                        DepUnit&& swunit, const tstamp_type& tstamp,
                        const action_type& action,
                        const result_type& resolution,
                        const aerror_type& aerror) noexcept(move_noexcept)
    : HRecord(unique_type(unique), unique_type(cookie), std::move(swunit),
              tstamp_type(tstamp), action_type(action), result_type(resolution),
              aerror_type(aerror))
{}

inline HRecord::HRecord(DepUnit&& swunit, tstamp_type&& tstamp,
                        action_type&& action, result_type&& resolution,
                        aerror_type&& aerror) noexcept(move_noexcept)
    : HRecord(0, 0, std::move(swunit), std::move(tstamp), std::move(action),
              std::move(resolution), std::move(aerror))
{}

inline HRecord::HRecord(DepUnit&& swunit, const tstamp_type& tstamp,
                        const action_type& action,
                        const result_type& resolution,
                        const aerror_type& aerror) noexcept(move_noexcept)
    : HRecord(0, 0, std::move(swunit), tstamp_type(tstamp), action_type(action),
              result_type(resolution), aerror_type(aerror))
{}

#endif
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__HRECORD_H_
