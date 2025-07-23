//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/com/service.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup  bosch_vrte_ucm_lib_rte_com

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_COM__SERVICE__H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_COM__SERVICE__H_

#include <mutex>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/types.h"
#include "ucm/error.h"
#include "ucm/lib/types.h"
#include "ucm/lib/app/service.h"
#include "ucm/lib/rte/com/proxy.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace com {

/// @brief Declaration for UCM wide COM service.
class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_com__Service, CTor);
    FRIEND_TEST(Test__ucm_lib_rte_com__Service, ProxySet);
    FRIEND_TEST(Test__ucm_lib_rte_com__Service, SetupNolock);
    FRIEND_TEST(Test__ucm_lib_rte_com__Service, StartoffNolock);
    FRIEND_TEST(Test__ucm_lib_rte_com__Service, ShutdownNolock);
#endif

    using Base = app::Service;

public:
    explicit Service();

    Service(Service&&)                 = delete;
    Service(const Service&)            = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    ~Service()                         = default;

    /// @brief Install a service object that executes the platform requests.
    OldError proxy_set(std::unique_ptr<Proxy>&& instance) noexcept;

protected:
    bool setup_nolock() noexcept override;
    bool startoff_nolock() noexcept override;
    bool shutdown_nolock() noexcept override;

private:
    std::unique_ptr<Proxy> proxy_{};
};

}  // namespace com
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_COM__SERVICE__H_
