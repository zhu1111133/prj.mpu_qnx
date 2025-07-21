//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/ucm/lib/utl/lock_file/ucm/lib/utl/lock_file.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__LOCK_FILE_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__LOCK_FILE_H_

#include <fcntl.h>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/mock/sequence.h"

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

/// @addtogroup bosch_vrte_ucm_lib_utl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class LockFile final : virtual protected ucm::mock::Sequence
{
public:
    explicit LockFile() noexcept = default;

    explicit LockFile(int, fun::string&&) noexcept {}

    static fun::Result<LockFile, lib::err::Error> create(const char*) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<LockFile, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<LockFile>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    static fun::Result<LockFile, lib::err::Error> create(fun::string&&) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<LockFile, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<LockFile>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    static fun::Result<LockFile, lib::err::Error>
    create(const char*, struct flock&) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<LockFile, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<LockFile>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    LockFile(LockFile&&)      = default;
    LockFile(const LockFile&) = delete;

    LockFile& operator=(LockFile&& other) = delete;
    LockFile& operator=(const LockFile&)  = delete;

    ~LockFile() = default;

    bool truncate() noexcept { return pop<bool>(); }

    bool write(const fun::string&) noexcept { return pop<bool>(); }

};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__LOCK_FILE_H_
