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

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB__SEC_PROXY_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB__SEC_PROXY_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/err/ucm_error_codes.h"
#include "ucm/lib/rte/sec/hash_proxy.h"
#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/fun/result.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class SecProxy final : virtual protected ucm::mock::Sequence
{
    using sec_err_type = int;

public:
    using ChecksumResult = lib::fun::Result<uint32_t, lib::err::Error>;

    explicit SecProxy(rte::sec::Service&) noexcept {}

    SecProxy(SecProxy&&)      = delete;
    SecProxy(const SecProxy&) = delete;

    SecProxy& operator=(SecProxy&&)      = delete;
    SecProxy& operator=(const SecProxy&) = delete;

    ~SecProxy() = default;

    lib::err::Error checksum_init(lib::rte::sec::HashIdent&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error checksum_start() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error checksum_update(const void*, usize_type) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error checksum_finish() noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error checksum_end() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error checksum_compare(const uint32_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    ChecksumResult get_checksum() noexcept
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return ChecksumResult::FromValue(pop<uint32_t>());
        }
        return ChecksumResult::FromError(pop<lib::err::Error>());
    }
};

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB__SEC_PROXY_H_
