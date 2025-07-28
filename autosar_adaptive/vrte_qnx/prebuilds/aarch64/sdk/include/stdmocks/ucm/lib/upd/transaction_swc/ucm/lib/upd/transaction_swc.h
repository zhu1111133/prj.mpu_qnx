//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/transaction_swc.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_SWC_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_SWC_H_

#include <mutex>
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"

#include "ucm/lib/types.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/app/core_context.h"

#include "ucm/lib/upd/types.h"
#include "ucm/lib/upd/phase.h"
#include "ucm/lib/upd/db/status.h"
#include "ucm/lib/upd/update_context.h"

#include "ucm/lib/utl/fs/path.h"
#include "ucm/lib/swc/fs/file_tree.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

#ifndef UCMS_GMOCK_TESTING
class TransactionSwC : virtual protected ucm::mock::Sequence
{
public:
    TransactionSwC(UpdateContext& context) noexcept
        : ucontext_{context}
        , ccontext_{app::CoreContext::get()}
        , swc_service_{ccontext_.swc_service()}
        , swc_factory_{swc_service_.get_factory()}
        , swcdb_service_{ccontext_.sdb_service()}
        , manifest_{ucontext_.manifest()}
        , dbfsops_{swc_factory_.get_dbfsops()}
        , swc_cluster_{manifest_.sw_cluster()}
        , swc_version_{swc_cluster_.version().data()}
        , db_trans_{swcdb_service_.wr_transaction()}
        , db_status_{swc_cluster_.name().data(), db_trans_}
    {}

    TransactionSwC(TransactionSwC&&)      = delete;
    TransactionSwC(const TransactionSwC&) = delete;

    TransactionSwC& operator=(TransactionSwC&&)      = delete;
    TransactionSwC& operator=(const TransactionSwC&) = delete;

    ~TransactionSwC() = default;

    swc::DBFSOps& dbfsops() noexcept { return dbfsops_; }

    upd::db::Status& dbstatus() noexcept { return db_status_; }

    err::Error pre_install_check(const TransInfo&) noexcept
    {
        return pop<err::Error>();
    }

    err::Error pre_update_check(const TransInfo&) noexcept
    {
        return pop<err::Error>();
    }

    err::Error pre_remove_check() noexcept { return pop<err::Error>(); }

    err::Error post_activate_check() noexcept { return pop<err::Error>(); }

    err::Error pre_activate_check() noexcept { return pop<err::Error>(); }

    err::Error
    app_install_put_files_db(const fun::vector<swc::fs::FileTree>&) noexcept
    {
        return pop<err::Error>();
    }

    fun::vector<swc::DepRule> get_deprules(swc::Relation) noexcept
    {
        return pop<fun::vector<swc::DepRule>>();
    }

    static lib::utl::fs::Result swc_extraction_path(const TransInfo&) noexcept
    {
        return pop<lib::utl::fs::Result>();
    }

    lib::utl::fs::Result swc_backup_root(const TransInfo&) noexcept
    {
        return pop<lib::utl::fs::Result>();
    }

    swc::SwcDes swc_description() const noexcept { return pop<swc::SwcDes>(); }

    fun::vector<pkg::mnf::Artefact> artefacts_list(std::size_t) noexcept
    {
        return pop<fun::vector<pkg::mnf::Artefact>&&>();
    }

    std::size_t swc_uncompressed_size() noexcept { return pop<std::size_t>(); }

    void
    swc_action_log(const char*, ActionType, const err::Error&) const noexcept
    {}

    void
    swc_action_log(const char*, PhaseType, const err::Error&) const noexcept
    {}

    err::Error keep_files_on_update(swc::fs::FileTree&,
                                    const swc::fs::FileTree&)
    {
        return pop<err::Error>();
    }

private:
    UpdateContext& ucontext_;
    app::CoreContext& ccontext_;
    swc::Service& swc_service_;
    swc::Factory& swc_factory_;
    swc::db::Service& swcdb_service_;
    const pkg::mnf::Manifest& manifest_;
    swc::DBFSOps& dbfsops_;
    pkg::mnf::SwCluster swc_cluster_;
    fun::string_view swc_version_;
    swc::db::Transaction db_trans_;
    db::Status db_status_;
};

#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
class TransactionSwC_Mock
{
public:
    MOCK_METHOD(err::Error, pre_install_check, (), (noexcept));
    MOCK_METHOD(err::Error, pre_update_check, (), (noexcept));
    MOCK_METHOD(err::Error, pre_remove_check, (), (noexcept));
    MOCK_METHOD(err::Error, post_activate_check, (), (noexcept));
    MOCK_METHOD(err::Error, pre_activate_check, (), (noexcept));
    MOCK_METHOD(err::Error, app_install_put_files_db, (), (noexcept));
    MOCK_METHOD(fun::vector<swc::DepRule>, get_deprules, (), (noexcept));
    MOCK_METHOD(lib::utl::fs::Result, swc_extraction_path, (), (noexcept));
    MOCK_METHOD(lib::utl::fs::Result, swc_backup_root, (), (noexcept));
    MOCK_METHOD(std::size_t, swc_uncompressed_size, (), (noexcept));
    MOCK_METHOD(swc::SwcDes, swc_description, (), (const, noexcept));
    MOCK_METHOD(fun::vector<pkg::mnf::Artefact>, artefacts_list, (),
                (noexcept));

    TransactionSwC_Mock()
    {
        using ::testing::Return;
        ON_CALL(*this, pre_install_check())
            .WillByDefault(Return(err::no_ara_error()));
        ON_CALL(*this, pre_update_check())
            .WillByDefault(Return(err::no_ara_error()));
        ON_CALL(*this, pre_remove_check())
            .WillByDefault(Return(err::no_ara_error()));
        ON_CALL(*this, post_activate_check())
            .WillByDefault(Return(err::no_ara_error()));
        ON_CALL(*this, pre_activate_check())
            .WillByDefault(Return(err::no_ara_error()));
        ON_CALL(*this, app_install_put_files_db())
            .WillByDefault(Return(err::no_ara_error()));
        ON_CALL(*this, get_deprules())
            .WillByDefault(Return(fun::vector<swc::DepRule>{}));
        ON_CALL(*this, swc_extraction_path())
            .WillByDefault(Return(lib::utl::fs::Result{"/"}));
        ON_CALL(*this, swc_backup_root())
            .WillByDefault(Return(lib::utl::fs::Result{"/"}));
        ON_CALL(*this, swc_uncompressed_size()).WillByDefault(Return(0));
        ON_CALL(*this, swc_description()).WillByDefault(Return(swc::SwcDes{}));
        //ON_CALL(*this, artefacts_list()).WillByDefault(Return(fun::vector<pkg::mnf::Artefact>{}));
    }
};
#pragma GCC diagnostic pop

using TransactionSwC_NiceMock = ::testing::NiceMock<TransactionSwC_Mock>;
using TransactionSwC_MockPtr  = std::unique_ptr<TransactionSwC_NiceMock>;

extern TransactionSwC_MockPtr TransactionSwC_mock;

class TransactionSwC : virtual protected ucm::mock::Sequence
{
public:
    static TransactionSwC_MockPtr make_mock()
    {
        return std::make_unique<TransactionSwC_NiceMock>();
    }

    static TransactionSwC_Mock& mock() { return *TransactionSwC_mock; }

public:
    TransactionSwC(UpdateContext& context) noexcept
        : ucontext_{context}
        , ccontext_{app::CoreContext::get()}
        , swc_service_{ccontext_.swc_service()}
        , swc_factory_{swc_service_.get_factory()}
        , swcdb_service_{ccontext_.sdb_service()}
        , manifest_{ucontext_.manifest()}
        , dbfsops_{swc_factory_.get_dbfsops()}
        , swc_cluster_{manifest_.sw_cluster()}
        , swc_version_{swc_cluster_.version().data()}
        , db_trans_{swcdb_service_.wr_transaction()}
        , db_status_{swc_cluster_.name().data(), db_trans_}
    {}

    TransactionSwC(TransactionSwC&&)      = delete;
    TransactionSwC(const TransactionSwC&) = delete;

    TransactionSwC& operator=(TransactionSwC&&)      = delete;
    TransactionSwC& operator=(const TransactionSwC&) = delete;

    ~TransactionSwC() = default;

    swc::DBFSOps& dbfsops() noexcept { return dbfsops_; }

    upd::db::Status& dbstatus() noexcept { return db_status_; }

    err::Error pre_install_check(const TransInfo&) noexcept
    {
        return mock().pre_install_check();
    }

    err::Error pre_update_check(const TransInfo&) noexcept
    {
        return mock().pre_update_check();
    }

    err::Error pre_remove_check() noexcept { return mock().pre_remove_check(); }

    err::Error post_activate_check() noexcept
    {
        return mock().post_activate_check();
    }

    err::Error pre_activate_check() noexcept
    {
        return mock().pre_activate_check();
    }

    err::Error
    app_install_put_files_db(const fun::vector<swc::fs::FileTree>&) noexcept
    {
        return mock().app_install_put_files_db();
    }

    fun::vector<swc::DepRule> get_deprules(swc::Relation) noexcept
    {
        return mock().get_deprules();
    }

    static lib::utl::fs::Result swc_extraction_path(const TransInfo&) noexcept
    {
        return mock().swc_extraction_path();
    }

    lib::utl::fs::Result swc_backup_root() noexcept
    {
        return mock().swc_backup_root();
    }

    swc::SwcDes swc_description() const noexcept
    {
        return mock().swc_description();
    }

    fun::vector<pkg::mnf::Artefact> artefacts_list(std::size_t) noexcept
    {
        return mock().artefacts_list();
    }

    std::size_t swc_uncompressed_size() noexcept
    {
        return mock().swc_uncompressed_size();
    }

    void
    swc_action_log(const char*, ActionType, const err::Error&) const noexcept
    {}

    void
    swc_action_log(const char*, PhaseType, const err::Error&) const noexcept
    {}

private:
    UpdateContext& ucontext_;
    app::CoreContext& ccontext_;
    swc::Service& swc_service_;
    swc::Factory& swc_factory_;
    swc::db::Service& swcdb_service_;
    const pkg::mnf::Manifest& manifest_;
    swc::DBFSOps& dbfsops_;
    pkg::mnf::SwCluster swc_cluster_;
    fun::string_view swc_version_;
    swc::db::Transaction db_trans_;
    db::Status db_status_;
};
#endif

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_INSTALL_H_
