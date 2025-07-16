// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/swc/service.h
/// @brief        SwC processing service.
/// @copyright    Robert Bosch and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_swc

#ifndef UCM_AAP_LIBRARY__UCM_LIB_SWC__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_SWC__SERVICE_H_

#include <array>
#include "ucm/lib/fun/vector.h"
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/app/service.h"
#include "ucm/lib/swc/db_init.h"
#include "ucm/lib/swc/factory.h"

/// @addtogroup bosch_vrte_ucm_lib_swc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

/// @class Service service.h ucm/lib/swc/service.h
/// @ingroup bosch_vrte_ucm_lib_swc
/// @brief Facade class for the SwC processing.
///
class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_swc__Service, CTor);
    FRIEND_TEST(Test__ucm_lib_swc__Service, SetupNolock);
    FRIEND_TEST(Test__ucm_lib_swc__Service, StartoffNolock);
    FRIEND_TEST(Test__ucm_lib_swc__Service, ShutdownNolock);
#endif

    using Base = app::Service;

public:
    explicit Service() noexcept;

    Service(Service&&)      = delete;
    Service(Service const&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;

    /// @brief Get the factory of the Service.
    /// @return factory object.
    Factory& get_factory() noexcept;

    /// @brief Set the DBInit object of the Service.
    /// @param[in] unique_ptr to DBInit object.
    void db_init_set(std::unique_ptr<DBInit>&& db_init) noexcept;

    /// @brief Set the DBFSOps object factory of the Service.
    /// @param[in] unique_ptr to DBFSOps Factory.
    void factory_register(std::unique_ptr<Factory>&& factory) noexcept;

protected:
    /// @brief Method to call after the state of service is set to setup.
    /// @return true if setup_nolock is successful, false otherwise.
    bool setup_nolock() noexcept override;

    /// @brief Method to call after the state of service is set to startoff.
    /// @return true if setup_nolock is successful, false otherwise.
    bool startoff_nolock() noexcept override;

    /// @brief Method to call after the state of service is set to shutdown.
    /// @return true if setup_nolock is successful, false otherwise.
    bool shutdown_nolock() noexcept override;

private:
    std::unique_ptr<DBInit> db_init_{};
    std::unique_ptr<Factory> dbfsops_factory_{};
};

inline Factory& Service::get_factory() noexcept
{
    return *dbfsops_factory_;
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_SWC__SERVICE_H_
