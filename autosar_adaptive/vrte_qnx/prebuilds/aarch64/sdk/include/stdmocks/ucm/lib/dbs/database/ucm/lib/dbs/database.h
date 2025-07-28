//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/ucm/lib/dbs/database/ucm/lib/dbs/database.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_dbs

#ifndef UCMS_PLATFORM__UCM_LIB_DBS__DATABASE_H_
#define UCMS_PLATFORM__UCM_LIB_DBS__DATABASE_H_

#include <memory>
#include <cstddef>
#include <cstdint>

#include "ucm/mock/sequence.h"

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/utl/lock_file.h"

#include "ucm/lib/dbs/file_pair.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dbs {

class Database final : virtual protected ucm::mock::Sequence
{
public:
    struct Config
    {
        fun::string name_{};
        fun::string path_{};
    };

    constexpr static std::size_t invalid_seqno =
        std::numeric_limits<std::size_t>::max();

    explicit Database() noexcept {}

    explicit Database(Config&&, utl::LockFile&&) noexcept {}

    static fun::Result<std::unique_ptr<Database>, lib::err::Error>
    open(Config&&) noexcept
    {
        using Error = lib::err::Error;
        using Result = lib::fun::Result<std::unique_ptr<Database>, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<std::unique_ptr<Database>>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    static void remove_locks(const fun::string&) noexcept {}


    Database(Database&&)      = default;
    Database(Database const&) = delete;

    Database& operator=(Database&&)      = delete;
    Database& operator=(Database const&) = delete;

    ~Database() = default;

    lib::err::Error scan_snapshots() noexcept
    { return pop<lib::err::Error>(); }

    fun::Result<std::unique_ptr<FilePair>, lib::err::Error>
    lock_filepair(const fun::string&) noexcept
    {
        using Error = lib::err::Error;
        using Result = lib::fun::Result<std::unique_ptr<FilePair>, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<std::unique_ptr<FilePair>>());
        }
        else {
            return Result(pop<Error>());
        }
    }
};

}  // namespace dbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_DBS__DATABASE_H_
