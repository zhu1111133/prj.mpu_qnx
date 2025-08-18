//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/ara/api/server.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_PKGMANAGER_ARA_API_SERVER_H_
#define UCM_AAP_PKGMANAGER_ARA_API_SERVER_H_

#include <memory>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/app/core_context.h"
#include "ucm/lib/upd/transactions_manager.h"
#include "ucm/ara/api/package_manager_ara.h"
#ifdef ARA_VERSION_20_11
#include "ucm/ara/api/package_manager_ar-20-11.h"
#else  //ARA_VERSION_21_11
#include "ucm/ara/api/package_manager_ar-21-11.h"
#endif

/// @addtogroup bosch_vrte_ucm_ara_api
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {
namespace api {

/// @class Server
/// @ingroup bosch_vrte_ucm_ara_api
/// @brief Package manager server.
///

class Server final
{

/// Friend class for unit tests
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_ara_api_Server, StartoffServices);
    FRIEND_TEST(Test_ucm_ara_api_Server, ShutdownServices);
#endif

public:
    /// Explicit parameterized constructor
    explicit Server(const ucm::lib::cfg::Table& config,
                    ucm::lib::swc::db::Service& swcdbs,
                    ucm::lib::rte::stm::UCM_State& ucm_state,
                    ucm::lib::rte::stm::Service& stm,
                    ucm::lib::fsm::Service& fsm,
                    ucm::lib::upd::TransactionsManager& tmanager) noexcept;

    /// Copy semantics
    Server(const Server&)            = delete;

    /// Copy semantics
    Server& operator=(const Server&) = delete;

    /// Move semantics
    Server(Server&&)                 = delete;

    /// Move semantics
    Server& operator=(Server&&)      = delete;

    ~Server()                = default;

    /// \brief Start package manager services.
    void startoff_services();

    /// \brief Shutdown package manager services.
    void shutdown_services();

private:
    const ucm::lib::cfg::Table& config_;        /// Reference for Configuration
    ucm::lib::swc::db::Service& swcdbs_;        /// Reference to SW database
    ucm::lib::rte::stm::UCM_State& ucm_state_;  /// Reference to UCM state
    ucm::lib::rte::stm::Service& stm_service_;  /// Reference to STM Bridge
    ucm::lib::fsm::Service& fsm_service_;       /// Reference to FSM Service
    ucm::lib::upd::TransactionsManager&
        tmanager_;  /// Reference to Transacton manager
    std::unique_ptr<PackageManagerAR>
        pkgmanager_ara_{};  /// Unique pointer to PackageManagerAR object
};

}  // namespace api
}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PKGMANAGER_ARA_API_SERVER_H_
