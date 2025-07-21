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

/// @file         ucm/app/swc/dbfsops.h
/// @brief
/// @copyright    Robert Bosch and ETAS GmbH 2023
/// @author       hbe1lud
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_swc

#ifndef UCM_AAP_PROCESSING__UCM_APP_SWC__DBFSOPS_H_
#define UCM_AAP_PROCESSING__UCM_APP_SWC__DBFSOPS_H_

#include <stdexcept>
#include <system_error>

#include "ucm/lib/cfg/table.h"
#include "ucm/lib/pkg/mnf/model/manifest.h"
#include "ucm/lib/pkg/mnf/service.h"
#include "ucm/lib/swc/dbfsops.h"
#include "ucm/lib/utl/fs/path.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

/// @addtogroup bosch_vrte_ucm_app_swc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace swc {

/// @brief Database file system handling implementation.
///
#ifndef UCMS_GMOCK_TESTING
class DBFSOpsImpl final
    : public ucm::lib::swc::DBFSOps
    , virtual protected ucm::mock::Sequence
{
    using DBTr = ucm::lib::swc::db::Transaction;
    using Unit = ucm::lib::swc::DepUnit;

    DBTr transaction() { return pop<DBTr>(); }

    ucm::lib::fun::vector<ucm::lib::fun::string>
    archive_list(ucm::lib::fun::string const&, std::string const&)
    {
        return pop<ucm::lib::fun::vector<ucm::lib::fun::string>>();
    }
    void archive_extract(ucm::lib::fun::string const&, std::string const&)
    {
        return pop<void>();
    }

public:
    virtual ~DBFSOpsImpl() = default;

    explicit DBFSOpsImpl(ucm::lib::arc::Service&, const ucm::lib::cfg::Table&)
    {}

public:
    Result extract_artefact(
        const ucm::lib::fun::string&, const lib::swc::fs::Path&,
        const lib::swc::fs::Path&,
        lib::arc::Archive::cb_byte_count_t&& cb_byte_count,
        lib::arc::Archive::cb_cancel_t&& cb_cancel) noexcept override
    {
        cb_byte_count(10);
        cb_cancel();
        auto b = ucm::mock::Sequence::pop<bool>();
        if (b) {
            return Result{ucm::mock::Sequence::pop<lib::swc::fs::FileTree>()};
        }
        else {
            return Result{ucm::mock::Sequence::pop<lib::err::Error>()};
        }
    }
    Result move_files(const lib::swc::fs::FileTree&,
                      const lib::swc::fs::Path&) override
    {
        auto b = ucm::mock::Sequence::pop<bool>();
        if (b) {
            return Result{ucm::mock::Sequence::pop<lib::swc::fs::FileTree>()};
        }
        else {
            return Result{ucm::mock::Sequence::pop<lib::err::Error>()};
        }
    }
    Result remove_files(const lib::swc::fs::FileTree&) override
    {
        auto b = ucm::mock::Sequence::pop<bool>();
        if (b) {
            return Result{ucm::mock::Sequence::pop<lib::swc::fs::FileTree>()};
        }
        else {
            return Result{ucm::mock::Sequence::pop<lib::err::Error>()};
        }
    }
    lib::err::Error remove_files(const lib::swc::fs::PathList&) override
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error remove_file(const lib::swc::fs::Path&) override
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error
    copy_file(const lib::swc::fs::Path&, const lib::swc::fs::Path&) override
    {
        return pop<lib::err::Error>();
    }
    lib::swc::fs::FileDiffList
    files_diff(const lib::swc::fs::FileTree&,
               const lib::swc::fs::FileTree&) override
    {
        return pop<lib::swc::fs::FileDiffList>();
    }
};
#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
class DBFSOpsImpl_Mock
{
    using DBTr = ucm::lib::swc::db::Transaction;
    using Unit = ucm::lib::swc::DepUnit;
    MOCK_METHOD(DBTr, transaction, (), ());
    MOCK_METHOD(ucm::lib::fun::vector<ucm::lib::fun::string>, archive_list, (),
                ());
    MOCK_METHOD(void, archive_extract, (), ());
    MOCK_METHOD(Result, extract_artefact, (), (noexcept));
    MOCK_METHOD(Result, move_files, (), ());
    MOCK_METHOD(Result, remove_files, (const lib::swc::fs::FileTree& ft), ());
    MOCK_METHOD(lib::err::Error, remove_files,
                (const lib::swc::fs::PathList& pl), ());
    MOCK_METHOD(lib::err::Error, remove_file, (), ());
    MOCK_METHOD(lib::err::Error, copy_file, (), ());
    MOCK_METHOD(lib::swc::fs::FileDiffList, files_diff, (), ());

    DBFSOpsImpl_Mock()
    {
        using ::testing::An;
        using ::testing::Return;
        using ::testing::ReturnRef;

        //ON_CALL(*this, transaction).WillByDefault(Return());
        ON_CALL(*this, archive_list)
            .WillByDefault(
                Return(ucm::lib::fun::vector<ucm::lib::fun::string>{}));
        //ON_CALL(*this, archive_extract).WillByDefault(Return());
        ON_CALL(*this, extract_artefact)
            .WillByDefault(Return(Result{lib::swc::fs::FileTree{}}));
        ON_CALL(*this, move_files)
            .WillByDefault(Return(Result{lib::swc::fs::FileTree{}}));
        ON_CALL(*this, remove_files(An<const lib::swc::fs::PathList&>()))
            .WillByDefault(Return(Result{lib::swc::fs::FileTree{}}));
        ON_CALL(*this, remove_files(An<const lib::swc::fs::Path&>()))
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, remove_file)
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, copy_file)
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, files_diff)
            .WillByDefault(Return(lib::swc::fs::FileDiffList{}));
    }
}
#pragma GCC diagnostic pop

using DBFSOpsImpl_NiceMock = ::testing::NiceMock<DBFSOpsImpl_Mock>;
using DBFSOpsImpl_MockPtr  = std::unique_ptr<DBFSOpsImpl_NiceMock>;
extern DBFSOpsImpl_MockPtr DBFSOpsImpl_mock;

class DBFSOpsImpl final : public ucm::lib::swc::DBFSOps
{
public:
    static DBFSOpsImpl_MockPtr make_mock()
    {
        return std::make_unique<DBFSOpsImpl_NiceMock>();
    }

    static DBFSOpsImpl_Mock& mock() { return *DBFSOpsImpl_mock; }

public:
    using DBTr = ucm::lib::swc::db::Transaction;
    using Unit = ucm::lib::swc::DepUnit;

    DBTr transaction() { mock().transaction(); }

    ucm::lib::fun::vector<ucm::lib::fun::string>
    archive_list(ucm::lib::fun::string const&, std::string const&)
    {
        return mock().archive_list();
    }
    void archive_extract(ucm::lib::fun::string const&, std::string const&)
    {}

    virtual ~DBFSOpsImpl() = default;

    explicit DBFSOpsImpl(ucm::lib::arc::Service&, const ucm::lib::cfg::Table&)
    {}

    Result extract_artefact(
        const ucm::lib::fun::string&, const lib::swc::fs::Path&,
        const lib::swc::fs::Path&,
        lib::arc::Archive::cb_byte_count_t&& cb_byte_count,
        lib::arc::Archive::cb_cancel_t&& cb_cancel) noexcept override
    {
        return mock().extract_artefact();
    }
    Result move_files(const lib::swc::fs::FileTree&,
                      const lib::swc::fs::Path&) override
    {
        return mock().move_files();
    }
    Result remove_files(const lib::swc::fs::FileTree& ft) override
    {
        return mock().remove_files(ft);
    }
    lib::err::Error remove_files(const lib::swc::fs::PathList& pl) override
    {
        return mock().remove_files(pl);
    }
    lib::err::Error remove_file(const lib::swc::fs::Path&) override
    {
        return mock().remove_file();
    }
    lib::err::Error
    copy_file(const lib::swc::fs::Path&, const lib::swc::fs::Path&) override
    {
        return mock().copy_file();
    }
    lib::swc::fs::FileDiffList
    files_diff(const lib::swc::fs::FileTree&,
               const lib::swc::fs::FileTree&) override
    {
        return mock().files_diff();
    }
};

#endif
}  // namespace swc
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING__UCM_APP_SWC__DBFSOPS_H_
