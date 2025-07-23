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
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__HASH_PROXY_CRC32_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__HASH_PROXY_CRC32_H_

#include "ara/core/result.h"
#include "ara/core/vector.h"
#include "ara/core/span.h"

#include <memory>
#include "ucm/lib/fun/string.h"

#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif
#include "ucm/lib/rte/sec/hash_proxy.h"
#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/err/error.h"
/// @addtogroup bosch_vrte_ucm_app_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sec {

/// @brief Security provider API
///
class HashProxyCRC32 final : public lib::rte::sec::HashProxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_rte_sec__HashProxyCRC32, Simple);
    FRIEND_TEST(Test__ucm_app_rte_sec__HashProxyCRC32, crc32);
#endif

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static std::size_t hsize{4U};

public:
    HashProxyCRC32(HashProxyCRC32&&)      = delete;
    HashProxyCRC32(HashProxyCRC32 const&) = delete;

    HashProxyCRC32& operator=(HashProxyCRC32&&)      = delete;
    HashProxyCRC32& operator=(HashProxyCRC32 const&) = delete;

    virtual ~HashProxyCRC32() = default;

    explicit HashProxyCRC32(lib::rte::sec::HashIdent&& ident) noexcept;

protected:
    // implementation interface
    lib::err::Error _init() noexcept override;
    lib::err::Error _start() noexcept override;
    lib::err::Error
    _process(const void* data, std::size_t length) noexcept override;
    lib::err::Error _end() noexcept override;
    lib::err::Error _digest() noexcept override;
    lib::err::Error _fini() noexcept override;
    size_type _digest_size() noexcept override;

private:
    std::uint32_t value_{0U};
    static uint32_t
    crc_calculate_crc32(const uint8_t* crc_dataptr, uint64_t crc_length,
                        uint32_t crc_startvalue32, bool crc_isfirstcall);
};

}  // namespace sec
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__CERT_PROXY_CRC32_H_
