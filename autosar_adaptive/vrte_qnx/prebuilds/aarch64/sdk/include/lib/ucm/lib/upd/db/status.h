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

/// @file         ucm/lib/upd/db/status.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       HBE1LUD
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_swc

#ifndef UCM_AAP_LIBRARY_LIB_UPD_DB_STATUS_H_
#define UCM_AAP_LIBRARY_LIB_UPD_DB_STATUS_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/upd/db/info.h"
#include "ucm/lib/pkg/mnf/model/manifest.h"

/// @addtogroup bosch_vrte_ucm_vrte_swc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {
namespace db {

/// @brief SWC status handling implementation.
///

class Status final : public InfoTypes
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_vrte_swc_status, add_srecord_runtime_error);
    FRIEND_TEST(Test_ucm_vrte_swc_status, commit);
    FRIEND_TEST(Test_ucm_vrte_swc_status, pending);
    FRIEND_TEST(Test_ucm_vrte_swc_status, other_status_empty);
    FRIEND_TEST(Test_ucm_vrte_swc_status, other_status);
    FRIEND_TEST(Test_ucm_vrte_swc_status, irecord);
    //FRIEND_TEST(Test_ucm_vrte_swc_status, add_irecord);
    FRIEND_TEST(Test_ucm_vrte_swc_status, add_next_srecord);
    FRIEND_TEST(Test_ucm_vrte_swc_status, curr_checkers);
    FRIEND_TEST(Test_ucm_vrte_swc_status, next_checkers);
    FRIEND_TEST(Test_ucm_vrte_swc_status, get_removed_proc_per_uri);
    FRIEND_TEST(Test_ucm_vrte_swc_status, load_pu);
#endif

public:
    Status(Name const&, Transaction&);

    // only move constructible
    ~Status() = default;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Status(Status&&)                 = default;
    Status(Status const&)            = delete;
    Status& operator=(Status&&)      = delete;
    Status& operator=(Status const&) = delete;

    Optional<IRecord> irecord(Version const&);
    Optional<SRecord> srecord(Version const&);

    /// @brief Function to add irecord.
    /// \param [IN] Version SwC version information.
    /// \param [IN] Dependencies Dependency rule
    /// \param [IN] SwcDes Swc general information
    //void add_irecord(Version const&, Dependencies const&, SwcDes const&);
    void add_irecord(Version const&, Dependencies const&, SwcDes const&,
                     Category const&);
    void add_srecord(Version const&, State const&, Error const&);
    //void add_frecord() noexcept;

    Optional<Info>& curr();
    Optional<Info>& next();
    lib::err::Error commit() noexcept;
    bool pending();
    void query_state();
    fun::vector<Status> other_status();

private:
    Name name_;
    Optional<Info> curr_;
    Optional<Info> next_;
    Transaction& trans_;

public:
    bool
    add_next_srec(const Version& unit_version,
                  const fun::vector<swc::DepRule>& deps,
                  const swc::SwcDes& swcdes, const swc::Category& category);

    bool is_curr_srec_ok() const;
    bool is_next_srec_ok() const;
    bool is_curr_srec_pending() const;
    //bool is_next_srec_pending() const;
    bool is_curr_srec_state_added() const;
    bool is_curr_srec_state_removed() const;
    bool is_curr_srec_state_updated() const;
    bool is_next_srec_state_present() const;
    bool is_curr_srec_state_present() const;
    bool is_next_srec_state_added() const;
    bool is_next_srec_state_removed() const;
    bool is_next_srec_state_updated() const;
    bool check_curr_srec_swc_version_less(const Version& unit_version) const;
    bool check_next_srec_swc_version(const Version& unit_version) const;

    fun::Result<fun::vector<lib::swc::PerUri>, err::Error>
    get_removed_proc_per_uri(const lib::pkg::mnf::Manifest& mnf) const noexcept;

    /// @brief Add the PerUri objects to the FRecord.
    /// @param[in] mnf Manifest object
    /// @param[out] pulist Vector of PerUri object.
    static void load_pulist(const lib::pkg::mnf::Manifest& mnf,
                            lib::fun::vector<swc::PerUri>& pulist) noexcept;
};

inline Status::Optional<Info>& Status::curr()
{
    return curr_;
}

inline Status::Optional<Info>& Status::next()
{
    return next_;
}

}  // namespace db
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY_LIB_UPD_DB_STATUS_H_
