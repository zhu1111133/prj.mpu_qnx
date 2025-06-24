//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/checksum.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB__CHECKSUM_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB__CHECKSUM_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/swc/db/sec_proxy.h"
#include "ucm/lib/swc/db/bdb/header.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class Checksum final : virtual protected ucm::mock::Sequence
{
public:
    using value_type = uint32_t;
    template <typename T>
    using UCMSResult         = lib::fun::Result<T, lib::err::Error>;
    using UCMSChecksumResult = UCMSResult<uint32_t>;

    Checksum(Checksum&&)      = default;
    Checksum(const Checksum&) = default;

    Checksum& operator=(Checksum&&)      = default;
    Checksum& operator=(const Checksum&) = default;

    ~Checksum() = default;

    static UCMSChecksumResult
    calculate_checksum(lib::utl::PosixFIO&, lib::swc::db::SecProxy&&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSChecksumResult::FromValue(pop<uint32_t>());
        }

        return UCMSChecksumResult::FromError(pop<lib::err::Error>());
    }

    static UCMSChecksumResult
    calculate_checksum(bdb::Header::Fields&, lib::utl::PosixFIO&,
                       lib::swc::db::SecProxy&&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSChecksumResult::FromValue(pop<uint32_t>());
        }

        return UCMSChecksumResult::FromError(pop<lib::err::Error>());
    }

    static lib::err::Error
    update_checksum(lib::utl::PosixFIO&, SecProxy&&) noexcept
    {
        return pop<lib::err::Error>();
    }

    static UCMSResult<bool>
    validate_checksum(lib::utl::PosixFIO&, SecProxy&&) noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<bool>::FromValue(pop<bool>());
        }

        return UCMSResult<bool>::FromError(pop<lib::err::Error>());
    }
};

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB__CHECKSUM_H_
