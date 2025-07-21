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

class Checksum final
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
    calculate_checksum(bdb::Header::Fields& fields, lib::utl::PosixFIO& file,
                       lib::swc::db::SecProxy&& sec_proxy) noexcept;

    static lib::err::Error
    update_checksum(lib::utl::PosixFIO& file, SecProxy&& sec_proxy) noexcept;

    static UCMSResult<bool>
    validate_checksum(lib::utl::PosixFIO& file, SecProxy&& sec_proxy) noexcept;
};

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB__CHECKSUM_H_
