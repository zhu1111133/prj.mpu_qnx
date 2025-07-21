//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/ucm/lib/dbs/file_pair/ucm/lib/dbs/file_pair.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_dbs

#ifndef UCMS_PLATFORM__UCM_LIB_DBS__FILE_PAIR_H_
#define UCMS_PLATFORM__UCM_LIB_DBS__FILE_PAIR_H_

#include <cstddef>
#include <cstdint>
#include <functional>

#include "ucm/mock/sequence.h"

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/utl/lock_file.h"
#include "ucm/lib/log/class_logger.h"

#include "ucm/lib/dbs/types.h"
#include "ucm/lib/dbs/snapshot.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dbs {

class FilePair final : public log::ClassLogger
                     , virtual protected ucm::mock::Sequence
{
public:
    explicit FilePair() noexcept = default;

    explicit FilePair(const fun::string&, utl::LockFile&&) noexcept {}

    FilePair(FilePair&&)      = delete;
    FilePair(const FilePair&) = delete;

    FilePair& operator=(FilePair&&)      = delete;
    FilePair& operator=(const FilePair&) = delete;

    ~FilePair() = default;

    void dtor_remove() noexcept {}

    err::Error close() noexcept
    { return pop<err::Error>(); }

    err::Error check() noexcept
    { return pop<err::Error>(); }

    err::Error reset() noexcept
    { return pop<err::Error>(); }

    err::Error append(const void*, std::size_t) noexcept
    { return pop<err::Error>(); }

    err::Error update(const void*, std::size_t) noexcept
    { return pop<err::Error>(); }

    err::Error readall(rdcallback_t& cb) noexcept
    {
        if (pop<bool>()) {
            std::size_t size = pop<std::size_t>();
            const void* buff = pop<const void*>();
            cb(RecordInfo{}, buff, size);
        }
        return pop<lib::err::Error>();
    }
};

}  // namespace dbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_DBS__FILE_PAIR_H_
