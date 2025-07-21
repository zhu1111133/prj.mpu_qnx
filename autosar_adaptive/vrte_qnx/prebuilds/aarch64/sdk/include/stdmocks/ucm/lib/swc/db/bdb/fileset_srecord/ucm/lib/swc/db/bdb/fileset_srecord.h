//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/mocks/ucm/lib/swc/db/bdb/select_handle/ucm/lib/swc/db/bdb/fileset_srecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_SRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_SRECORD_H_

#include "ucm/lib/swc/db/query.h"
#include "ucm/lib/swc/db/bdb/fileset.h"
#include "ucm/lib/rte/sec/service.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class FileSet_SRecord : public FileSet, virtual protected ucm::mock::Sequence
{
public:
    explicit FileSet_SRecord(bool wlock, const fun::string& path,
                             lib::rte::sec::Service& sec_service)
        : FileSet(wlock, path, sec_service)
    {}

    FileSet_SRecord(FileSet_SRecord&&)      = default;
    FileSet_SRecord(FileSet_SRecord const&) = default;

    FileSet_SRecord& operator=(FileSet_SRecord&&)      = default;
    FileSet_SRecord& operator=(FileSet_SRecord const&) = default;

    virtual ~FileSet_SRecord() = default;

    UCMSResult<Result>
    count(Query&&) noexcept(std::is_nothrow_move_constructible<Query>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    UCMSResult<Result>
    select(Query&&) noexcept(std::is_nothrow_move_constructible<Query>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

    UCMSResult<Result>
    insert(Query&&) noexcept(std::is_nothrow_move_constructible<Query>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

    UCMSResult<Result>
    update(Query&&) noexcept(std::is_nothrow_move_constructible<Query>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

    UCMSResult<Result>
    remove(Query&&) noexcept(std::is_nothrow_move_constructible<Query>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

private:
    /// @brief Load the SRecord object.
    UCMSResult<swc::SRecord> load() noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<swc::SRecord>::FromValue(pop<swc::SRecord>());
        }

        return UCMSResult<swc::SRecord>::FromError(pop<lib::err::Error>());
    }

    lib::err::Error save(SRecord&) noexcept { return pop<lib::err::Error>(); }
    lib::err::Error save(const swc::SRecord&) noexcept
    {
        return pop<lib::err::Error>();
    }
};

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_SRECORD_H_
