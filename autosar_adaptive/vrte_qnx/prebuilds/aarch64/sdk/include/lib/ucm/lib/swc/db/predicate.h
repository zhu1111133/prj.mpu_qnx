//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/predicate.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__PREDICATE_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__PREDICATE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/db/types.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class Predicate final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db__Predicate, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db__Predicate, AddRule);
    FRIEND_TEST(Test_ucm_lib_swc_db__Predicate, Compare1);
    FRIEND_TEST(Test_ucm_lib_swc_db__Predicate, Compare2);
    FRIEND_TEST(Test_ucm_lib_swc_db__Predicate, IRecord);
    FRIEND_TEST(Test_ucm_lib_swc_db__Predicate, HRecord);
    FRIEND_TEST(Test_ucm_lib_swc_db__Predicate, FRecord);
    FRIEND_TEST(Test_ucm_lib_swc_db__Predicate, SRecord);
#endif

public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit Predicate() = default;

    Predicate(Predicate&&)      = default;
    Predicate(Predicate const&) = default;

    Predicate& operator=(Predicate&&)      = default;
    Predicate& operator=(Predicate const&) = default;

    ~Predicate() = default;

    /// @brief Compare the fields of IRecord with rules added to the predicate.
    /// @param[in] rec IRecord to check if it validates the rules.
    /// @return Return true if it matches, false if it does not.
    UCMSResult<bool> compare(const IRecord& rec) const noexcept;

    /// @brief Compare the fields of HRecord with rules added to the predicate.
    /// @param[in] rec IRecord to check if it validates the rules.
    /// @return Return true if it matches, false if it does not.
    UCMSResult<bool> compare(const HRecord& rec) const noexcept;

    /// @brief Compare the fields of FRecord with rules added to the predicate.
    /// @param[in] rec IRecord to check if it validates the rules.
    /// @return Return true if it matches, false if it does not.
    UCMSResult<bool> compare(const FRecord& rec) const noexcept;

    /// @brief Compare the fields of SRecord with rules added to the predicate.
    /// @param[in] rec IRecord to check if it validates the rules.
    /// @return Return true if it matches, false if it does not.
    UCMSResult<bool> compare(const SRecord& rec) const noexcept;

    /// @brief Add rules to the predicate to validate if a particular record matches.
    /// @param[in] rel Relation to compare the record with rule.
    /// @param[in] val Value of Unique field to compare the record's Unique field.
    void add_rule(const Relation& rel, types::Unique&& val) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value &&
        std::is_nothrow_move_constructible<types::Unique>::value);

    /// @brief Add rules to the predicate to validate if a particular record matches.
    /// @param[in] rel Relation to compare the record with rule.
    /// @param[in] val Value of Cookie field to compare the record's Cookie field.
    void add_rule(const Relation& rel, types::Cookie&& val) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value &&
        std::is_nothrow_move_constructible<types::Cookie>::value);

    /// @brief Add rules to the predicate to validate if a particular record matches.
    /// @param[in] rel Relation to compare the record with rule.
    /// @param[in] val Value of TStamp field to compare the record's TStamp field.
    void add_rule(const Relation& rel, types::TStamp&& val) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value &&
        std::is_nothrow_move_constructible<types::TStamp>::value);

    /// @brief Add rules to the predicate to validate if a particular record matches.
    /// @param[in] rel Relation to compare the record with rule.
    /// @param[in] val Value of AState field to compare the record's AState field.
    void add_rule(const Relation& rel, types::AState&& val) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value &&
        std::is_nothrow_move_constructible<types::AState>::value);

    /// @brief Add rules to the predicate to validate if a particular record matches.
    /// @param[in] rel Relation to compare the record with rule.
    /// @param[in] val Value of Action field to compare the record's Action field.
    void add_rule(const Relation& rel, types::Action&& val) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value &&
        std::is_nothrow_move_constructible<types::Action>::value);

    /// @brief Add rules to the predicate to validate if a particular record matches.
    /// @param[in] rel Relation to compare the record with rule.
    /// @param[in] val Value of AError field to compare the record's AError field.
    void add_rule(const Relation& rel, types::AError&& val) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value &&
        std::is_nothrow_move_constructible<types::AError>::value);

    /// @brief Add rules to the predicate to validate if a particular record matches.
    /// @param[in] rel Relation to compare the record with rule.
    /// @param[in] val Value of SWName field to compare the record's SWName field.
    void add_rule(const Relation& rel, types::SWName&& val) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value &&
        std::is_nothrow_move_constructible<types::SWName>::value);

    /// @brief Add rules to the predicate to validate if a particular record matches.
    /// @param[in] rel Relation to compare the record with rule.
    /// @param[in] val Value of FSRoot field to compare the record's FSRoot field.
    void add_rule(const Relation& rel, types::FSRoot&& val) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value &&
        std::is_nothrow_move_constructible<types::FSRoot>::value);

    /// @brief Add rules to the predicate to validate if a particular record matches.
    /// @param[in] rel Relation to compare the record with rule.
    /// @param[in] val Value of FSType field to compare the record's FSType field.
    void add_rule(const Relation& rel, types::FSType&& val) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value &&
        std::is_nothrow_move_constructible<types::FSType>::value);

    /// @brief Add rules to the predicate to validate if a particular record matches.
    /// @param[in] rel Relation to compare the record with rule.
    /// @param[in] val Value of SWDeps field to compare the record's SWDeps field.
    void add_rule(const Relation& rel, types::SWDeps&& val) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value &&
        std::is_nothrow_move_constructible<types::SWDeps>::value);

    /// @brief Add rules to the predicate to validate if a particular record matches.
    /// @param[in] rel Relation to compare the record with rule.
    /// @param[in] val Value of Version field to compare the record's Version field.
    void add_rule(const Relation& rel, types::Version&& val) noexcept(
        std::is_nothrow_copy_constructible<Relation>::value &&
        std::is_nothrow_move_constructible<types::Version>::value);

    /// @brief Get <Relation, Value> pair of Unique field added to the predicate rule.
    const std::pair<Relation, types::Unique>& get_unique() const noexcept;

    /// @brief Get <Relation, Value> pair of Cookie field added to the predicate rule.
    const std::pair<Relation, types::Cookie>& get_cookie() const noexcept;

    /// @brief Get <Relation, Value> pair of TStamp field added to the predicate rule.
    const std::pair<Relation, types::TStamp>& get_tstamp() const noexcept;

    /// @brief Get <Relation, Value> pair of AState field added to the predicate rule.
    const std::pair<Relation, types::AState>& get_astate() const noexcept;

    /// @brief Get <Relation, Value> pair of Action field added to the predicate rule.
    const std::pair<Relation, types::Action>& get_action() const noexcept;

    /// @brief Get <Relation, Value> pair of AError field added to the predicate rule.
    const std::pair<Relation, types::AError>& get_aerror() const noexcept;

    /// @brief Get <Relation, Value> pair of SWName field added to the predicate rule.
    const std::pair<Relation, types::SWName>& get_swname() const noexcept;

    /// @brief Get <Relation, Value> pair of FSRoot field added to the predicate rule.
    const std::pair<Relation, types::FSRoot>& get_fsroot() const noexcept;

    /// @brief Get <Relation, Value> pair of FSType field added to the predicate rule.
    const std::pair<Relation, types::FSType>& get_fstype() const noexcept;

    /// @brief Get <Relation, Value> pair of SWDeps field added to the predicate rule.
    const std::pair<Relation, types::SWDeps>& get_swdeps() const noexcept;

    /// @brief Get <Relation, Value> pair of Version field added to the predicate rule.
    const std::pair<Relation, types::Version>& get_version() const noexcept;

    /// @brief Get relation to compare Unique field of the record to the predicate rule.
    const Relation& get_unique_rel() const noexcept;

    /// @brief Get relation to compare Cookie field of the record to the predicate rule.
    const Relation& get_cookie_rel() const noexcept;

    /// @brief Get relation to compare TStamp field of the record to the predicate rule.
    const Relation& get_tstamp_rel() const noexcept;

    /// @brief Get relation to compare AState field of the record to the predicate rule.
    const Relation& get_astate_rel() const noexcept;

    /// @brief Get relation to compare Action field of the record to the predicate rule.
    const Relation& get_action_rel() const noexcept;

    /// @brief Get relation to compare AError field of the record to the predicate rule.
    const Relation& get_aerror_rel() const noexcept;

    /// @brief Get relation to compare SWName field of the record to the predicate rule.
    const Relation& get_swname_rel() const noexcept;

    /// @brief Get relation to compare FSRoot field of the record to the predicate rule.
    const Relation& get_fsroot_rel() const noexcept;

    /// @brief Get relation to compare FSType field of the record to the predicate rule.
    const Relation& get_fstype_rel() const noexcept;

    /// @brief Get relation to compare SWDeps field of the record to the predicate rule.
    const Relation& get_swdeps_rel() const noexcept;

    /// @brief Get relation to compare Version field of the record to the predicate rule.
    const Relation& get_version_rel() const noexcept;

    /// @brief Get value of Unique field added to the predicate rule.
    const types::Unique::value_type& get_unique_value() const noexcept;

    /// @brief Get value of Cookie field added to the predicate rule.
    const types::Cookie::value_type& get_cookie_value() const noexcept;

    /// @brief Get value of TStamp field added to the predicate rule.
    const types::TStamp::value_type& get_tstamp_value() const noexcept;

    /// @brief Get value of AState field added to the predicate rule.
    const types::AState::value_type& get_astate_value() const noexcept;

    /// @brief Get value of Action field added to the predicate rule.
    const types::Action::value_type& get_action_value() const noexcept;

    /// @brief Get value of AError field added to the predicate rule.
    const types::AError::value_type& get_aerror_value() const noexcept;

    /// @brief Get value of SWName field added to the predicate rule.
    const types::SWName::value_type& get_swname_value() const noexcept;

    /// @brief Get value of FSRoot field added to the predicate rule.
    const types::FSRoot::value_type& get_fsroot_value() const noexcept;

    /// @brief Get value of FSType field added to the predicate rule.
    const types::FSType::value_type& get_fstype_value() const noexcept;

    /// @brief Get value of SWDeps field added to the predicate rule.
    const types::SWDeps::value_type& get_swdeps_value() const noexcept;

    /// @brief Get value of Version field added to the predicate rule.
    const types::Version::value_type& get_version_value() const noexcept;

    /// @brief Get value pair <value, value_type> of Unique field.
    bool get_unique_valid() const noexcept;

    /// @brief Get value pair <value, value_type> of Cookir field.
    bool get_cookie_valid() const noexcept;

    /// @brief Get value pair <value, value_type> of TStamp field.
    bool get_tstamp_valid() const noexcept;

    /// @brief Get value pair <value, value_type> of AState field.
    bool get_astate_valid() const noexcept;

    /// @brief Get value pair <value, value_type> of Action field.
    bool get_action_valid() const noexcept;

    /// @brief Get value pair <value, value_type> of AError field.
    bool get_aerror_valid() const noexcept;

    /// @brief Get value pair <value, value_type> of SWName field.
    bool get_swname_valid() const noexcept;

    /// @brief Get value pair <value, value_type> of FSRoot field.
    bool get_fsroot_valid() const noexcept;

    /// @brief Get value pair <value, value_type> of FSType field.
    bool get_fstype_valid() const noexcept;

    /// @brief Get value pair <value, value_type> of SWDeps field.
    bool get_swdeps_valid() const noexcept;

    /// @brief Get value pair <value, value_type> of Version field.
    bool get_version_valid() const noexcept;

private:
    std::pair<Relation, types::Unique> unique_{};
    std::pair<Relation, types::Cookie> cookie_{};
    std::pair<Relation, types::TStamp> tstamp_{};
    std::pair<Relation, types::AState> astate_{};
    std::pair<Relation, types::Action> action_{};
    std::pair<Relation, types::AError> aerror_{};
    std::pair<Relation, types::SWName> swname_{};
    std::pair<Relation, types::FSRoot> fsroot_{};
    std::pair<Relation, types::FSType> fstype_{};
    std::pair<Relation, types::SWDeps> swdeps_{};
    std::pair<Relation, types::Version> version_{};
};

inline const std::pair<Relation, types::Unique>&
Predicate::get_unique() const noexcept
{
    return unique_;
}

inline const std::pair<Relation, types::Cookie>&
Predicate::get_cookie() const noexcept
{
    return cookie_;
}

inline const std::pair<Relation, types::TStamp>&
Predicate::get_tstamp() const noexcept
{
    return tstamp_;
}

inline const std::pair<Relation, types::AState>&
Predicate::get_astate() const noexcept
{
    return astate_;
}

inline const std::pair<Relation, types::Action>&
Predicate::get_action() const noexcept
{
    return action_;
}

inline const std::pair<Relation, types::AError>&
Predicate::get_aerror() const noexcept
{
    return aerror_;
}

inline const std::pair<Relation, types::SWName>&
Predicate::get_swname() const noexcept
{
    return swname_;
}

inline const std::pair<Relation, types::FSRoot>&
Predicate::get_fsroot() const noexcept
{
    return fsroot_;
}

inline const std::pair<Relation, types::FSType>&
Predicate::get_fstype() const noexcept
{
    return fstype_;
}

inline const std::pair<Relation, types::SWDeps>&
Predicate::get_swdeps() const noexcept
{
    return swdeps_;
}

inline const std::pair<Relation, types::Version>&
Predicate::get_version() const noexcept
{
    return version_;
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

inline const Relation& Predicate::get_action_rel() const noexcept
{
    return std::get<0>(action_);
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

inline const types::Unique::value_type&
Predicate::get_unique_value() const noexcept
{
    return std::get<1>(unique_).get_value();
}

inline const types::Cookie::value_type&
Predicate::get_cookie_value() const noexcept
{
    return std::get<1>(cookie_).get_value();
}

inline const types::TStamp::value_type&
Predicate::get_tstamp_value() const noexcept
{
    return std::get<1>(tstamp_).get_value();
}

inline const types::AState::value_type&
Predicate::get_astate_value() const noexcept
{
    return std::get<1>(astate_).get_value();
}

inline const types::Action::value_type&
Predicate::get_action_value() const noexcept
{
    return std::get<1>(action_).get_value();
}

inline const types::AError::value_type&
Predicate::get_aerror_value() const noexcept
{
    return std::get<1>(aerror_).get_value();
}

inline const types::SWName::value_type&
Predicate::get_swname_value() const noexcept
{
    return std::get<1>(swname_).get_value();
}

inline const types::FSRoot::value_type&
Predicate::get_fsroot_value() const noexcept
{
    return std::get<1>(fsroot_).get_value();
}

inline const types::FSType::value_type&
Predicate::get_fstype_value() const noexcept
{
    return std::get<1>(fstype_).get_value();
}

inline const types::SWDeps::value_type&
Predicate::get_swdeps_value() const noexcept
{
    return std::get<1>(swdeps_).get_value();
}

inline const types::Version::value_type&
Predicate::get_version_value() const noexcept
{
    return std::get<1>(version_).get_value();
}

inline bool Predicate::get_unique_valid() const noexcept
{
    return std::get<1>(unique_) ? true : false;
}

inline bool Predicate::get_cookie_valid() const noexcept
{
    return std::get<1>(cookie_) ? true : false;
}

inline bool Predicate::get_tstamp_valid() const noexcept
{
    return std::get<1>(tstamp_) ? true : false;
}

inline bool Predicate::get_astate_valid() const noexcept
{
    return std::get<1>(astate_) ? true : false;
}

inline bool Predicate::get_action_valid() const noexcept
{
    return std::get<1>(action_) ? true : false;
}

inline bool Predicate::get_aerror_valid() const noexcept
{
    return std::get<1>(aerror_) ? true : false;
}

inline bool Predicate::get_swname_valid() const noexcept
{
    return std::get<1>(swname_) ? true : false;
}

inline bool Predicate::get_fsroot_valid() const noexcept
{
    return std::get<1>(fsroot_) ? true : false;
}

inline bool Predicate::get_fstype_valid() const noexcept
{
    return std::get<1>(fstype_) ? true : false;
}

inline bool Predicate::get_swdeps_valid() const noexcept
{
    return std::get<1>(swdeps_) ? true : false;
}

inline bool Predicate::get_version_valid() const noexcept
{
    return std::get<1>(version_) ? true : false;
}

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__PREDICATE_H_
