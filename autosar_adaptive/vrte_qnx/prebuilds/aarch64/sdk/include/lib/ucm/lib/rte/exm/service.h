//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/exm/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup  bosch_vrte_ucm_lib_rte_exm

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_EXM__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_EXM__SERVICE_H_

#include "ucm/lib/fun/string.h"
#include <memory>
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/error.h"
#include "ucm/lib/app/service.h"

#include "ucm/lib/rte/exm/types.h"
#include "ucm/lib/rte/exm/proxy.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace exm {

class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_exm__Service, CTor);
    FRIEND_TEST(Test__ucm_lib_exm__Service, ProxySet);
    FRIEND_TEST(Test__ucm_lib_exm__Service, AppAction);
    FRIEND_TEST(Test__ucm_lib_exm__Service, SetupNolock);
    FRIEND_TEST(Test__ucm_lib_exm__Service, StartoffNolock);
    FRIEND_TEST(Test__ucm_lib_exm__Service, ShutdownNolock);
    FRIEND_TEST(Test__ucm_lib_exm__Service, notify_startoff_1);
    FRIEND_TEST(Test__ucm_lib_exm__Service, notify_startoff_2);
    FRIEND_TEST(Test__ucm_lib_exm__Service, notify_shutdown_1);
    FRIEND_TEST(Test__ucm_lib_exm__Service, notify_shutdown_2);
    FRIEND_TEST(Test__ucm_lib_exm__Service, notify_running_1);
    FRIEND_TEST(Test__ucm_lib_exm__Service, notify_running_2);
#endif

    using Base = app::Service;

public:
    explicit Service() noexcept;

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;

    OldError proxy_set(std::unique_ptr<Proxy>&& instance) noexcept;

    bool app_action(AppAction act, VerifyState verify_state,
                    const fun::string& swc) noexcept;

    bool notify_startoff() noexcept;
    bool notify_running() noexcept;
    bool notify_shutdown() noexcept;

protected:
    bool setup_nolock() noexcept override;
    bool startoff_nolock() noexcept override;
    bool shutdown_nolock() noexcept override;

private:
    std::unique_ptr<Proxy> proxy_{};
};

}  // namespace exm
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_EXM__SERVICE_H_
