// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/vrte/swc/info/ucm/vrte/swc/info.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       HBE1LUD
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_DB_INFO_H_
#define UCM_AAP_LIBRARY_LIB_UPD_DB_INFO_H_

#include "ucm/lib/swc/deprule.h"
#include "ucm/lib/swc/types.h"
#include "ucm/lib/swc/version.h"
#include "ucm/lib/swc/db/transaction.h"
#include "ucm/lib/swc/fs/file_tree.h"

#include "ara/core/optional.h"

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
    using HRecord      = lib::swc::HRecord;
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

class Info
    : public InfoTypes
    , protected virtual mock::Sequence
{
public:
    struct QueryStatus
    {
        Name const& name;
        Transaction& trans;
        Optional<Info>& curr;
        Optional<Info>& next;
    };

public:
    static State translate(astate_type const&) { return pop<State>(); }
    static astate_type translate(State const&) { return pop<astate_type>(); }

    static void query_status(QueryStatus& qs)
    {
        if (!pop<bool>()) {
            return;
        }
        qs.next.emplace(pop<Info>());
    }

    static Optional<SRecord> srecord(Name const&, Version const&, Transaction&)
    {
        return pop<Optional<SRecord>>();
    }
    static Optional<IRecord> irecord(Name const&, Version const&, Transaction&)
    {
        return pop<Optional<IRecord>>();
    }
    IRecord require_irecord(Name const&, Version const&, Transaction&)
    {
        return pop<IRecord>();
    }

    // only move constructible
    Info()                       = delete;
    ~Info()                      = default;
    Info(Info&&)                 = default;
    Info(Info const&)            = delete;
    Info& operator=(Info&&)      = delete;
    Info& operator=(Info const&) = delete;

    void set(State const&) {}
    void set(Error const&) {}

    /// @brief commits new files to database, but does not acknowledge
    void add_files(Path const&, Paths const&) {}
    void add_files(Info::Path const&, Info::Paths const&,
                   lib::fun::vector<lib::swc::PerUri>&&,
                   lib::fun::vector<fun::string>&&)
    {}
    /// @brief moves files on file system and commits to database
    void move_files(Path const& = Path{}) {}

    /// @brief removes files from file system and commits to database
    void erase_files() {}

    bool ok() const { return pop<bool>(); }
    DepUnit unit() const { return pop<DepUnit>(); }
    State state() const { return pop<State>(); }
    Error error() const { return pop<Error>(); }
    Version version() const { return pop<Version>(); }
    Dependencies dependencies() const { return pop<Dependencies>(); }

    NameResult dirname() const noexcept;
    Optional<IRecord> irecord() const { return pop<Optional<IRecord>>(); }
    Optional<SRecord> srecord() const { return pop<Optional<SRecord>>(); }
    Optional<FRecord> frecord(FRT) const { return pop<Optional<FRecord>>(); }
    bool pending() const { return pop<bool>(); }
    bool acknowledge() { return pop<bool>(); }
    void erase_srecord() {}
    void erase_irecord() {}

    void add_hrecord(action_type const&, result_type const&, Error const&) {}

    swc::fs::FileTree get_files() const { return pop<swc::fs::FileTree>(); };

    fun::Result<fun::vector<lib::swc::PerUri>, err::Error>
    get_per_uri_list() const noexcept;

    swc::fs::FileTree get_uris_tb_rem_ftree() const;
    fun::vector<lib::swc::PerUri> get_pu_tb_rem() const;

    void upd_frec_rem_per_uri(Path const&, lib::fun::vector<lib::swc::PerUri>&&)
    {}

    void upd_frec_restore_per_uri(Info::Path const&) {}

    void
    upd_frec_merge_curr(Info::Path const&, lib::fun::vector<lib::swc::PerUri>&&,
                        lib::fun::vector<fun::string>&&)
    {}

protected:
    Info(Name const&, State const&, Error const&, Version const&,
         Dependencies const&, Transaction&)
    {}
};

inline fun::Result<fun::vector<lib::swc::PerUri>, err::Error>
Info::get_per_uri_list() const noexcept
{
    bool ret_val{pop<bool>()};
    if (ret_val) {
        return lib::fun::
            Result<lib::fun::vector<lib::swc::PerUri>, err::Error>::FromValue(
                pop<fun::vector<lib::swc::PerUri>>());
    }
    else {
        return lib::fun::Result<lib::fun::vector<lib::swc::PerUri>,
                                err::Error>::FromError(pop<lib::err::Error>());
    }
}

inline swc::fs::FileTree Info::get_uris_tb_rem_ftree() const
{
    return pop<swc::fs::FileTree>();
}
inline fun::vector<lib::swc::PerUri> Info::get_pu_tb_rem() const
{
    return pop<fun::vector<lib::swc::PerUri>>();
}

inline Info::NameResult Info::dirname() const noexcept
{
    bool ret_value{pop<bool>()};
    if (ret_value) {
        return NameResult::FromValue(pop<Name>());
    }
    return NameResult::FromError(pop<lib::err::Error>());
}

}  // namespace db
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_DB_INFO_H_
