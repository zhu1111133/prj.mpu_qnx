//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/rte/sec/hash_proxy_crc32.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__HASH_PROXY_CRC32_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__HASH_PROXY_CRC32_H_

#include <memory>
#include "ucm/lib/fun/string.h"
#include <type_traits>

#include "ucm/lib/rte/sec/hash_proxy.h"
#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sec {

class HashProxyCRC32 final : public lib::rte::sec::HashProxy,
                             virtual protected ucm::mock::Sequence
{
    constexpr static std::size_t hsize = 4;

public:
    HashProxyCRC32(HashProxyCRC32&&)      = delete;
    HashProxyCRC32(HashProxyCRC32 const&) = delete;

    HashProxyCRC32& operator=(HashProxyCRC32&&)      = delete;
    HashProxyCRC32& operator=(HashProxyCRC32 const&) = delete;

    virtual ~HashProxyCRC32() {}

    explicit HashProxyCRC32(lib::rte::sec::HashIdent&& ident) noexcept
        : lib::rte::sec::HashProxy(lib::rte::sec::HashIdent(ident))
    {}

protected:
    // implementation interface
    lib::err::Error _init() noexcept override { return pop<lib::err::Error>(); }

    lib::err::Error _start() noexcept override
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error _process(const void*, std::size_t) noexcept override
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error _end() noexcept override { return pop<lib::err::Error>(); }

    lib::err::Error _digest() noexcept override
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error _fini() noexcept override { return pop<lib::err::Error>(); }

    size_type _digest_size() noexcept override { return pop<size_type>(); }

private:
    std::uint32_t value_{0};
    static uint32_t
    crc_calculate_crc32(const uint8_t*, uint32_t, uint32_t, bool)
    {
        return pop<uint32_t>();
    }
};

}  // namespace sec
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__CERT_PROXY_CRC32_H_
