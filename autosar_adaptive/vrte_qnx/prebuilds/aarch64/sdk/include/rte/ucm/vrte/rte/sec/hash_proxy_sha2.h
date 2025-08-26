//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.j
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/vrte/rte/sec/hash_proxy_sha2.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Hans Berghaell
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_vrte_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_VRTE_RTE_SEC__HASH_PROXY_SHA2_H_
#define UCM_AAP_LIBRARY__UCM_VRTE_RTE_SEC__HASH_PROXY_SHA2_H_

#include "ara/core/result.h"
#include "ara/core/vector.h"

#include <memory>
#include "ucm/lib/fun/string.h"
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif
#include "ucm/lib/rte/sec/hash_proxy.h"
#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/err/error.h"
#include "ucm/vrte/rte/sec/ara_crypto_includes.h"

/// @addtogroup bosch_vrte_ucm_vrte_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sec {

/// @brief SHA2 interface implementation.
///
class HashProxySHA2 final : public lib::rte::sec::HashProxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, SHA2_256);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, SHA2_512);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, init_success);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, init_failure);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, init_failure2);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, start);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, start_failure);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, process);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, process_failure);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, end);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, end_failure);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, fini);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, digest_size);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, digest);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__HashProxySHA2, digest_failure);
#endif

public:
    HashProxySHA2(HashProxySHA2&&)      = delete;
    HashProxySHA2(HashProxySHA2 const&) = delete;

    HashProxySHA2& operator=(HashProxySHA2&&)      = delete;
    HashProxySHA2& operator=(HashProxySHA2 const&) = delete;

    virtual ~HashProxySHA2();

    explicit HashProxySHA2(
        lib::rte::sec::HashIdent&&,
        std::shared_ptr<ara::core::InstanceSpecifier>&) noexcept;

protected:
    // implementation interface
    lib::err::Error _init() noexcept override;
    lib::err::Error _start() noexcept override;
    lib::err::Error _process(const void*, std::size_t) noexcept override;
    lib::err::Error _end() noexcept override;
    lib::err::Error _digest() noexcept override;
    lib::err::Error _fini() noexcept override;
    size_type _digest_size() noexcept override;

private:
    ara::crypto::cryp::HashFunctionCtx::Uptr ctx_{};
    std::shared_ptr<ara::core::InstanceSpecifier> instance_;
};

}  // namespace sec
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_VRTE_RTE_SEC__HASH_PROXY_SHA2_H_
