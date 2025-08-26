//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/db/status.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       HBE1LUD
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_DB_STATUS_H_
#define UCM_AAP_LIBRARY_LIB_UPD_DB_STATUS_H_

#include "ucm/lib/upd/db/info.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {
namespace db {

class Status final
    : public InfoTypes
    , protected virtual mock::Sequence
{
public:
    Status(Name const&, Transaction&) {}

    // only move constructible
    ~Status()                        = default;
    Status(Status&&)                 = default;
    Status(Status const&)            = delete;
    Status& operator=(Status&&)      = delete;
    Status& operator=(Status const&) = delete;

    Optional<IRecord> irecord(Version const&)
    {
        return pop<Optional<IRecord>>();
    }
    Optional<SRecord> srecord(Version const&)
    {
        return pop<Optional<SRecord>>();
    }

    void add_irecord(Version const&, Dependencies const&, SwcDes const&) {}

    void add_irecord(Version const&, Dependencies const&, SwcDes const&,
                     Category const&)
    {}
    void add_srecord(Version const&, State const&, Error const&) {}

    Optional<Info>& curr() { return pop<Optional<Info>&>(); }
    Optional<Info>& next() { return pop<Optional<Info>&>(); }
    void commit() {}
    bool pending() { return pop<bool>(); }
    void query_state() {}
    fun::vector<Status> other_status() { return pop<fun::vector<Status>&&>(); }

public:
    bool add_next_srec(const Version&, const fun::vector<swc::DepRule>&,
                       const swc::SwcDes&, const swc::Category&)
    {
        return pop<bool>();
    };
    bool is_curr_srec_ok() const { return pop<bool>(); };
    bool is_next_srec_ok() const { return pop<bool>(); };
    bool is_curr_srec_pending() const { return pop<bool>(); };
    bool is_next_srec_pending() const { return pop<bool>(); };
    bool is_curr_srec_state_added() const { return pop<bool>(); };
    bool is_curr_srec_state_removed() const { return pop<bool>(); };
    bool is_curr_srec_state_updated() const { return pop<bool>(); };
    bool is_curr_srec_state_present() const { return pop<bool>(); };
    bool is_next_srec_state_added() const { return pop<bool>(); };
    bool is_next_srec_state_removed() const { return pop<bool>(); };
    bool is_next_srec_state_updated() const { return pop<bool>(); };
    bool is_next_srec_state_present() const { return pop<bool>(); };
    bool check_curr_srec_swc_version_less(const Version&) const
    {
        return pop<bool>();
    };
    bool check_next_srec_swc_version(const Version&) const
    {
        return pop<bool>();
    };

    fun::Result<fun::vector<lib::swc::PerUri>, err::Error>
    get_removed_proc_per_uri(const lib::pkg::mnf::Manifest&) const noexcept
    {
        bool ret_val{pop<bool>()};
        if (ret_val) {
            return fun::Result<fun::vector<lib::swc::PerUri>, err::Error>::
                FromValue(pop<fun::vector<lib::swc::PerUri>>());
        }
        return fun::Result<fun::vector<lib::swc::PerUri>,
                           err::Error>::FromError(pop<lib::err::Error>());
    }

    /// @brief Add the PerUri objects to the FRecord.
    /// @param[in] mnf Manifest object
    /// @param[out] pulist Vector of PerUri object.
    static void load_pulist(const lib::pkg::mnf::Manifest&,
                            lib::fun::vector<swc::PerUri>&) noexcept
    {}
};

}  // namespace db
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_DB_STATUS_H_
