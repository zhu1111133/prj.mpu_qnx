//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/ucm/lib/utl/directory/ucm/lib/utl/directory.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__DIRECTORY_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__DIRECTORY_H_

#include <dirent.h>

#include <memory>
#include <functional>

#include "ucm/mock/sequence.h"

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class Directory final : virtual protected ucm::mock::Sequence
{
public:
    explicit Directory() noexcept = default;

    explicit Directory(const fun::string&) noexcept {}

    Directory(Directory&&)      = default;
    Directory(Directory const&) = delete;

    Directory& operator=(Directory&&)      = delete;
    Directory& operator=(Directory const&) = delete;

    ~Directory() = default;

    void close() noexcept {}

    void rewind() noexcept {}

    lib::err::Error open() noexcept
    { return pop<lib::err::Error>(); }

    lib::err::Error
    walk(const char*, std::function<lib::err::Error(const char*)> cb) noexcept
    {
        if (cb)
            cb(pop<const char*>());
        return pop<lib::err::Error>();
    }
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__DIRECTORY_H_
