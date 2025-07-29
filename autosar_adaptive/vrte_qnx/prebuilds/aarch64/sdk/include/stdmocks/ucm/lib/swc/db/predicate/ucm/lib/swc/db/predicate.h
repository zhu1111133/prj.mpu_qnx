//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/predicate.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__PREDICATE_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__PREDICATE_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/swc/db/types.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class Predicate final : virtual protected ucm::mock::Sequence
{

public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit Predicate() = default;

    Predicate(Predicate&&)      = default;
    Predicate(Predicate const&) = default;

    Predicate& operator=(Predicate&&)      = default;
    Predicate& operator=(Predicate const&) = default;

    ~Predicate() = default;

    UCMSResult<bool> compare(const IRecord&) const noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<bool>::FromValue(pop<bool>());
        }
        return UCMSResult<bool>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<bool> compare(const HRecord&) const noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<bool>::FromValue(pop<bool>());
        }
        return UCMSResult<bool>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<bool> compare(const FRecord&) const noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<bool>::FromValue(pop<bool>());
        }
        return UCMSResult<bool>::FromError(pop<lib::err::Error>());
    }

    void add_rule(const Relation&, types::Unique&&) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value&&
            std::is_nothrow_move_constructible<types::Unique>::value)
    {
        pop<void>();
    }
    void add_rule(const Relation&, types::Cookie&&) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value&&
            std::is_nothrow_move_constructible<types::Cookie>::value)
    {
        pop<void>();
    }
    void add_rule(const Relation&, types::TStamp&&) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value&&
            std::is_nothrow_move_constructible<types::TStamp>::value)
    {
        pop<void>();
    }
    void add_rule(const Relation&, types::AState&&) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value&&
            std::is_nothrow_move_constructible<types::AState>::value)
    {
        pop<void>();
    }
    void add_rule(const Relation&, types::AError&&) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value&&
            std::is_nothrow_move_constructible<types::AError>::value)
    {
        pop<void>();
    }
    void add_rule(const Relation&, types::Action&&) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value&&
            std::is_nothrow_move_constructible<types::Action>::value)
    {
        pop<void>();
    }
    void add_rule(const Relation&, types::SWName&&) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value&&
            std::is_nothrow_move_constructible<types::SWName>::value)
    {
        pop<void>();
    }
    void add_rule(const Relation&, types::FSRoot&&) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value&&
            std::is_nothrow_move_constructible<types::FSRoot>::value)
    {
        pop<void>();
    }
    void add_rule(const Relation&, types::FSType&&) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value&&
            std::is_nothrow_move_constructible<types::FSType>::value)
    {
        pop<void>();
    }
    void add_rule(const Relation&, types::SWDeps&&) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value&&
            std::is_nothrow_move_constructible<types::SWDeps>::value)
    {
        pop<void>();
    }
    void add_rule(const Relation&, types::Version&&) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value&&
            std::is_nothrow_move_constructible<types::Version>::value)
    {
        pop<void>();
    }

    const std::pair<Relation, types::Unique>& get_unique() const noexcept;
    const std::pair<Relation, types::Cookie>& get_cookie() const noexcept;
    const std::pair<Relation, types::TStamp>& get_tstamp() const noexcept;
    const std::pair<Relation, types::AState>& get_astate() const noexcept;
    const std::pair<Relation, types::AError>& get_aerror() const noexcept;
    const std::pair<Relation, types::SWName>& get_swname() const noexcept;
    const std::pair<Relation, types::FSRoot>& get_fsroot() const noexcept;
    const std::pair<Relation, types::FSType>& get_fstype() const noexcept;
    const std::pair<Relation, types::SWDeps>& get_swdeps() const noexcept;
    const std::pair<Relation, types::Version>& get_version() const noexcept;

    const Relation& get_unique_rel() const noexcept;
    const Relation& get_cookie_rel() const noexcept;
    const Relation& get_tstamp_rel() const noexcept;
    const Relation& get_astate_rel() const noexcept;
    const Relation& get_aerror_rel() const noexcept;
    const Relation& get_swname_rel() const noexcept;
    const Relation& get_fsroot_rel() const noexcept;
    const Relation& get_fstype_rel() const noexcept;
    const Relation& get_swdeps_rel() const noexcept;
    const Relation& get_version_rel() const noexcept;

    const auto& get_unique_value() const noexcept;
    const auto& get_cookie_value() const noexcept;
    const auto& get_tstamp_value() const noexcept;
    const auto& get_astate_value() const noexcept;
    const auto& get_aerror_value() const noexcept;
    const auto& get_swname_value() const noexcept;
    const auto& get_fsroot_value() const noexcept;
    const auto& get_fstype_value() const noexcept;
    const auto& get_swdeps_value() const noexcept;
    const auto& get_version_value() const noexcept;

    bool get_unique_valid() const noexcept;
    bool get_cookie_valid() const noexcept;
    bool get_tstamp_valid() const noexcept;
    bool get_astate_valid() const noexcept;
    bool get_aerror_valid() const noexcept;
    bool get_swname_valid() const noexcept;
    bool get_fsroot_valid() const noexcept;
    bool get_fstype_valid() const noexcept;
    bool get_swdeps_valid() const noexcept;
    bool get_version_valid() const noexcept;

private:
    std::pair<Relation, types::Unique> unique_{};
    std::pair<Relation, types::Cookie> cookie_{};
    std::pair<Relation, types::TStamp> tstamp_{};
    std::pair<Relation, types::AState> astate_{};
    std::pair<Relation, types::AError> aerror_{};
    std::pair<Relation, types::SWName> swname_{};
    std::pair<Relation, types::FSRoot> fsroot_{};
    std::pair<Relation, types::FSType> fstype_{};
    std::pair<Relation, types::SWDeps> swdeps_{};
    std::pair<Relation, types::Version> version_{};
};

inline const std::pair<Relation, types::Unique>& Predicate::get_unique() const noexcept
{
    return pop<std::pair<Relation, types::Unique> const&>();
}

inline const std::pair<Relation, types::Cookie>& Predicate::get_cookie() const noexcept
{
    return pop<std::pair<Relation, types::Cookie> const&>();
}

inline const std::pair<Relation, types::TStamp>& Predicate::get_tstamp() const noexcept
{
    return pop<std::pair<Relation, types::TStamp> const&>();
}

inline const std::pair<Relation, types::AState>& Predicate::get_astate() const noexcept
{
    return pop<std::pair<Relation, types::AState> const&>();
}

inline const std::pair<Relation, types::AError>& Predicate::get_aerror() const noexcept
{
    return pop<std::pair<Relation, types::AError> const&>();
}

inline const std::pair<Relation, types::SWName>& Predicate::get_swname() const noexcept
{
    return pop<std::pair<Relation, types::SWName> const&>();
}

inline const std::pair<Relation, types::FSRoot>& Predicate::get_fsroot() const noexcept
{
    return pop<std::pair<Relation, types::FSRoot> const&>();
}

inline const std::pair<Relation, types::FSType>& Predicate::get_fstype() const noexcept
{
    return pop<std::pair<Relation, types::FSType> const&>();
}

inline const std::pair<Relation, types::SWDeps>& Predicate::get_swdeps() const noexcept
{
    return pop<std::pair<Relation, types::SWDeps> const&>();
}

inline const std::pair<Relation, types::Version>& Predicate::get_version() const noexcept
{
    return pop<std::pair<Relation, types::Version> const&>();
}

inline const Relation& Predicate::get_unique_rel() const noexcept
{
    return std::get<0>(unique_);
}

inline const Relation& Predicate::get_cookie_rel() const noexcept
{
    return std::get<0>(cookie_);
}

inline const Relation& Predicate::get_tstamp_rel() const noexcept
{
    return std::get<0>(tstamp_);
}

inline const Relation& Predicate::get_astate_rel() const noexcept
{
    return std::get<0>(astate_);
}

inline const Relation& Predicate::get_aerror_rel() const noexcept
{
    return std::get<0>(aerror_);
}

inline const Relation& Predicate::get_swname_rel() const noexcept
{
    return std::get<0>(swname_);
}

inline const Relation& Predicate::get_fsroot_rel() const noexcept
{
    return std::get<0>(fsroot_);
}

inline const Relation& Predicate::get_fstype_rel() const noexcept
{
    return std::get<0>(fstype_);
}

inline const Relation& Predicate::get_swdeps_rel() const noexcept
{
    return std::get<0>(swdeps_);
}

inline const Relation& Predicate::get_version_rel() const noexcept
{
    return std::get<0>(version_);
}

inline const auto& Predicate::get_unique_value() const noexcept
{
    return std::get<1>(unique_).get_value();
}

inline const auto& Predicate::get_cookie_value() const noexcept
{
    return std::get<1>(cookie_).get_value();
}

inline const auto& Predicate::get_tstamp_value() const noexcept
{
    return std::get<1>(tstamp_).get_value();
}

inline const auto& Predicate::get_astate_value() const noexcept
{
    return std::get<1>(astate_).get_value();
}

inline const auto& Predicate::get_aerror_value() const noexcept
{
    return std::get<1>(aerror_).get_value();
}

inline const auto& Predicate::get_swname_value() const noexcept
{
    return std::get<1>(swname_).get_value();
}

inline const auto& Predicate::get_fsroot_value() const noexcept
{
    return std::get<1>(fsroot_).get_value();
}

inline const auto& Predicate::get_fstype_value() const noexcept
{
    return std::get<1>(fstype_).get_value();
}

inline const auto& Predicate::get_swdeps_value() const noexcept
{
    return std::get<1>(swdeps_).get_value();
}

inline const auto& Predicate::get_version_value() const noexcept
{
    return std::get<1>(version_).get_value();
}

inline bool Predicate::get_unique_valid() const noexcept
{
    return std::get<1>(unique_);
}

inline bool Predicate::get_cookie_valid() const noexcept
{
    return std::get<1>(cookie_);
}

inline bool Predicate::get_tstamp_valid() const noexcept
{
    return std::get<1>(tstamp_);
}

inline bool Predicate::get_astate_valid() const noexcept
{
    return std::get<1>(astate_);
}

inline bool Predicate::get_aerror_valid() const noexcept
{
    return std::get<1>(aerror_);
}

inline bool Predicate::get_swname_valid() const noexcept
{
    return std::get<1>(swname_);
}

inline bool Predicate::get_fsroot_valid() const noexcept
{
    return std::get<1>(fsroot_);
}

inline bool Predicate::get_fstype_valid() const noexcept
{
    return std::get<1>(fstype_);
}

inline bool Predicate::get_swdeps_valid() const noexcept
{
    return std::get<1>(swdeps_);
}

inline bool Predicate::get_version_valid() const noexcept
{
    return std::get<1>(version_);
}

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__PREDICATE_H_
