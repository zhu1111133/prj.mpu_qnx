//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/dbs/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup  bosch_vrte_ucm_lib_dbs

#ifndef UCMS_PLATFORM__UCM_LIB_DBS__SERVICE_H_
#define UCMS_PLATFORM__UCM_LIB_DBS__SERVICE_H_

#include "ucm/lib/fun/string.h"
#include <memory>
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/cfg/service.h"
#include "ucm/lib/app/service.h"
#include "ucm/lib/dbs/database.h"

/// @addtogroup bosch_vrte_ucm_lib_dbs
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dbs {

/// @class Service service.h ucm/lib/dbs/service.h
/// @ingroup bosch_vrte_ucm_lib_dbs
/// @brief UCMS wide DBS service
///
class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_dbs__Service, ctor);
    FRIEND_TEST(Test__ucm_lib_dbs__Service, setup_nolock);
    FRIEND_TEST(Test__ucm_lib_dbs__Service, startoff_nolock);
    FRIEND_TEST(Test__ucm_lib_dbs__Service, shutdown_nolock);
#endif

    using Base = app::Service;

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* swc_name{"swc-db"};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* state_name{"state-db"};

public:
    explicit Service(cfg::Service& cfg_service) noexcept;

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;

    Database& statedbs() noexcept;

protected:
    bool setup_nolock() noexcept override;
    bool startoff_nolock() noexcept override;
    bool shutdown_nolock() noexcept override;

private:
    fun::string swcpath_{};
    fun::string statepath_{};
    cfg::Service& cfg_service_;
    std::unique_ptr<Database> statedbs_{};
};

inline Database& Service::statedbs() noexcept
{
    return *statedbs_;
}

}  // namespace dbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_DBS__SERVICE_H_
