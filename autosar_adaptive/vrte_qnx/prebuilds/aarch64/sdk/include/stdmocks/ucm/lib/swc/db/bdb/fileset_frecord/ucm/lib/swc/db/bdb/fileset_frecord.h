//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/bdb/fileset_frecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_FRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_FRECORD_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/swc/db/query.h"
#include "ucm/lib/swc/db/bdb/fileset.h"
#include "ucm/lib/swc/db/bdb/frecord.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/rte/sec/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class FileSet_FRecord : public FileSet, virtual protected ucm::mock::Sequence
{
public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit FileSet_FRecord(bool wlock, const fun::string& path,
                             lib::rte::sec::Service& sec_service) noexcept
        : FileSet(wlock, path, sec_service)
    {}

    FileSet_FRecord(FileSet_FRecord&&)      = default;
    FileSet_FRecord(FileSet_FRecord const&) = default;

    FileSet_FRecord& operator=(FileSet_FRecord&&)      = default;
    FileSet_FRecord& operator=(FileSet_FRecord const&) = default;

    virtual ~FileSet_FRecord() = default;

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
    UCMSResult<swc::FRecord> load() noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<swc::FRecord>::FromValue(pop<swc::FRecord>());
        }

        return UCMSResult<swc::FRecord>::FromError(pop<lib::err::Error>());
    }

    lib::err::Error save(FRecord&) noexcept { return pop<lib::err::Error>(); }
    lib::err::Error save(const swc::FRecord&) noexcept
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

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_FRECORD_H_
