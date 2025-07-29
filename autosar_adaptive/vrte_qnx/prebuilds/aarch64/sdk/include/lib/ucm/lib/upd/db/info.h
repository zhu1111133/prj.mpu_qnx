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

/// @file         src/ucm/lib/upd/db/info.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       HBE1LUD
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_swc

#ifndef UCM_AAP_LIBRARY_LIB_UPD_DB_INFO_H_
#define UCM_AAP_LIBRARY_LIB_UPD_DB_INFO_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/deprule.h"
#include "ucm/lib/swc/types.h"
#include "ucm/lib/swc/version.h"
#include "ucm/lib/swc/db/transaction.h"
#include "ucm/lib/swc/fs/file_tree.h"

#include "ara/core/optional.h"

/// @addtogroup bosch_vrte_ucm_vrte_swc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {
namespace db {

struct InfoTypes
{
public:
    using Category = lib::swc::Category;
    using Name =
        lib::swc::swname_type;  // same as lib::ara::ARATypes::SwInfoNameType;
    using Version = lib::swc::Version;  // differs, fun::string in ARATypes
    using Error   = lib::swc::
        aerror_type;  // same as lib::ara::ARATypes::ApplicationErrorsType;
    using IRecord      = lib::swc::IRecord;
    using SRecord      = lib::swc::SRecord;
    using FRecord      = lib::swc::FRecord;
    using DepUnit      = lib::swc::DepUnit;
    using Transaction  = lib::swc::db::Transaction;
    using Dependencies = fun::vector<lib::swc::DepRule>;
    using FRT          = FRecord::Type;
    using Path         = fun::string;
    using Paths        = fun::vector<Path>;
    using astate_type  = lib::swc::
        astate_type;  // same as lib::ara::ARATypes::SwClusterInfoStateType
    using action_type =
        lib::swc::action_type;  // same as lib::ara::ARATypes::ActionType
    using result_type = lib::swc::result_type;
    using SwcDes      = lib::swc::SwcDes;
    using NameResult  = lib::fun::Result<Name, lib::err::Error>;

    template <typename T>
    using Optional = ::ara::core::Optional<T>;

    enum class State
    {
        never_present,
        added,
        updated,
        present,
        removed,
        erased
    };

    explicit InfoTypes() = default;

    InfoTypes(InfoTypes&&)      = default;
    InfoTypes(InfoTypes const&) = default;

    InfoTypes& operator=(InfoTypes&&)      = default;
    InfoTypes& operator=(InfoTypes const&) = default;

    virtual ~InfoTypes() = default;
};

class Info : public InfoTypes
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_vrte_swc_info, translate_astate_type);
    FRIEND_TEST(Test_ucm_vrte_swc_info, info_inline);
    FRIEND_TEST(Test_ucm_vrte_swc_info, srecord_success);
    FRIEND_TEST(Test_ucm_vrte_swc_info, move_files);
    FRIEND_TEST(Test_ucm_vrte_swc_info, add_hrecord);
    FRIEND_TEST(Test_ucm_vrte_swc_info, get_files);
    FRIEND_TEST(Test_ucm_vrte_swc_info, query_status_add_files_2);
    FRIEND_TEST(Test_ucm_vrte_swc_info, construct_frecord);
    FRIEND_TEST(Test_ucm_vrte_swc_info, upd_frec_merge_curr);
    FRIEND_TEST(Test_ucm_vrte_swc_info, update_frecord_db);
    FRIEND_TEST(Test_ucm_vrte_swc_info, get_per_uri_list);
    FRIEND_TEST(Test_ucm_vrte_swc_info, get_uris_tb_rem_ftree);
    FRIEND_TEST(Test_ucm_vrte_swc_info, get_pu_tb_rem);
#endif

public:
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not possible.", false);
    struct QueryStatus
    {
        QueryStatus() = delete;
        Name const& name;
        Transaction& trans;
        Optional<Info>& curr;
        Optional<Info>& next;
    };

public:
    static State translate(astate_type const& arg);
    static astate_type translate(State const& arg);

    static void query_status(QueryStatus& qs);

    static Optional<SRecord>
    srecord(Name const& name, Version const& version, Transaction& trans);
    static Optional<IRecord>
    irecord(Name const& name_, Version const& version, Transaction& trans);
    static IRecord require_irecord(Name const& name, Version const& version,
                                   Transaction& trans);

    // only move constructible
    Info()  = delete;
    ~Info() = default;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Info(Info&&)                 = default;
    Info(Info const&)            = delete;
    Info& operator=(Info&&)      = delete;
    Info& operator=(Info const&) = delete;

    void set(State const& arg);
    void set(Error const& arg);

    /// @brief commits new files to database, but does not acknowledge
    //void add_files(Path const& root, Paths const& paths);
    // RULECHECKER_comment(1, 3, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
    void add_files(Info::Path const& root, Info::Paths const& paths,
                   lib::fun::vector<lib::swc::PerUri>&& peruris,
                   lib::fun::vector<fun::string>&& avbl_proc_list);

    /// @brief moves files on file system and commits to database
    void move_files(Path const& root = Path{});

    void
    upd_frec_rem_per_uri(Path const& root,
                         lib::fun::vector<lib::swc::PerUri>&& removed_peruris);
    void upd_frec_restore_per_uri(Info::Path const& root);

    void upd_frec_merge_curr(Info::Path const& root,
                             lib::fun::vector<lib::swc::PerUri>&& curr_peruris,
                             lib::fun::vector<fun::string>&& avbl_proc_list);
    /// @brief removes files frecord from database
    void erase_files();

    bool ok() const;
    DepUnit unit() const;
    State state() const;
    Error error() const;
    Version version() const;
    Dependencies dependencies() const;

    NameResult dirname() const noexcept;
    Optional<IRecord> irecord() const;
    Optional<SRecord> srecord() const;
    Optional<FRecord> frecord(FRT frt) const;
    bool pending() const;
    bool acknowledge();    ///< complete pending file operation
    void erase_srecord();  ///< breaks status, query if necessary

    /// @brief Function erases irecord from DB
    void erase_irecord();

    void add_hrecord(action_type const& action, result_type const& resolution,
                     Error const& error);

    swc::fs::FileTree get_files() const;

    fun::Result<fun::vector<lib::swc::PerUri>, err::Error>
    get_per_uri_list() const noexcept;

    swc::fs::FileTree get_uris_tb_rem_ftree() const;
    fun::vector<lib::swc::PerUri> get_pu_tb_rem() const;

private:
    fun::Result<Info::FRecord, lib::err::Error>
    construct_frecord(Info::Path const& root) noexcept;
    fun::Result<void, lib::err::Error>
    update_frecord_db(Info::FRecord cur, Info::FRecord nxt) noexcept;

    /// @brief Function to check if the HRecords are valid in case no SRecord is present
    /// @param hrecs hrecords to be checked
    /// @param qs Struct with the necessary information to query the status
    /// @return If the HRecords are valid
    static bool
    checkHrecs(fun::vector<lib::swc::HRecord>& hrecs, QueryStatus& qs);

protected:
    Info(Name const& name, State const& state, Error const& error,
         Version const& version, Dependencies const& dependencies,
         Transaction& transaction);

    Name name_{};
    State state_{};
    Error error_{};
    Version version_{};
    Dependencies dependencies_{};
    Transaction& trans_;
};

//=============================================================================
//
// trivial definitions below

inline bool Info::ok() const
{
    return state_ == State::never_present or error() == Error::Ok;
}

inline Info::State Info::state() const
{
    return state_;
}

inline Info::Error Info::error() const
{
    return error_;
}

inline Info::Version Info::version() const
{
    return version_;
}

inline Info::Dependencies Info::dependencies() const
{
    return dependencies_;
}

inline Info::DepUnit Info::unit() const
{
    return DepUnit(name_, version());
}

}  // namespace db
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY_LIB_UPD_DB_INFO_H_
