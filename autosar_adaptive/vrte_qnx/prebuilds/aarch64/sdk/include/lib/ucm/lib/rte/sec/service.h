//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/sec/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__SERVICE_H_

#include <array>
#include "ucm/lib/fun/string.h"
#include <memory>
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/error.h"
#include "ucm/lib/app/service.h"

#include "ucm/lib/rte/sec/types.h"
#include "ucm/lib/rte/sec/ipc_proxy.h"
#include "ucm/lib/rte/sec/cert_factory.h"
#include "ucm/lib/rte/sec/hash_factory.h"
#include "ucm/lib/rte/sec/cert_ident_factory.h"
#include "ucm/lib/cfg/model/security_settings.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sec__Service, CTor);
    FRIEND_TEST(Test__ucm_lib_rte_sec__Service, ProxySet);
    FRIEND_TEST(Test__ucm_lib_rte_sec__Service, AppAction);
    FRIEND_TEST(Test__ucm_lib_rte_sec__Service, SetupNolock);
    FRIEND_TEST(Test__ucm_lib_rte_sec__Service, StartoffNolock);
    FRIEND_TEST(Test__ucm_lib_rte_sec__Service, ShutdownNolock);
    FRIEND_TEST(Test__ucm_lib_rte_sec__Service, SetGetCertFactory);
    FRIEND_TEST(Test__ucm_lib_rte_sec__Service, SetGetHashFactory);
    FRIEND_TEST(Test__ucm_lib_rte_sec__Service, SetGetCertIdentFactory);
#endif

    using Base                      = app::Service;
    using unique_cert_factory       = std::unique_ptr<CertFactory>;
    using unique_hash_factory       = std::unique_ptr<HashFactory>;
    using unique_cert_ident_factory = std::unique_ptr<CertIdentFactory>;

public:
    explicit Service() noexcept;

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;

    /// @brief Set IPC Proxy instance in the service.
    OldError proxy_set(std::unique_ptr<IPC_Proxy>&& instance) noexcept;

    /// @brief Set AppAction and SwC name to the proxy in the service.
    bool app_action(AppAction act, VerifyState verify_state,
                    const fun::string& swc) noexcept;

    /// @brief Returns the Certificate Factory .
    CertFactory* get_cert_factory(const CertIdent& ident) noexcept;

    /// @brief Sets the Certificate Factory in the service.
    bool set_cert_factory(std::unique_ptr<CertFactory>&& factory) noexcept;

    HashFactory* get_hash_factory(const char* type) noexcept;

    HashFactory* get_hash_factory(const HashIdent& ident) noexcept;

    /// @brief Sets the Hash Factory in the service.
    bool set_hash_factory(std::unique_ptr<HashFactory>&& factory) noexcept;

    CertIdentFactory* get_cert_ident_factory() noexcept;

    /// @brief Sets the Hash Factory in the service.
    bool set_cert_ident_factory(
        std::unique_ptr<CertIdentFactory>&& factory) noexcept;

    static lib::cfg::SecuritySettings get_security_settings() noexcept;

protected:
    bool setup_nolock() noexcept override;
    bool startoff_nolock() noexcept override;
    bool shutdown_nolock() noexcept override;

private:
    mutable std::mutex mutex_{};
    std::unique_ptr<IPC_Proxy> proxy_{};
    std::array<unique_cert_factory, UCMS_MODULES_NUMBER> cert_factories_{};
    std::array<unique_hash_factory, UCMS_MODULES_NUMBER> hash_factories_{};
    std::array<unique_cert_ident_factory, UCMS_MODULES_NUMBER>
        cert_ident_factories_{};

    bool init_cert_proxy() noexcept;
};

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__SERVICE_H_
