// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/upd/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__SERVICE_H_

#include <mutex>
#include <memory>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/error.h"
#include "ucm/lib/types.h"
#include "ucm/lib/app/service.h"
#include "ucm/lib/dbs/service.h"
#include "ucm/lib/upd/phase_factory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__Service, CTor);
    FRIEND_TEST(Test__ucm_lib_upd__Service, SelectFactory1);
    FRIEND_TEST(Test__ucm_lib_upd__Service, SelectFactory2);
    FRIEND_TEST(Test__ucm_lib_upd__Service, RegisterFactory);
    FRIEND_TEST(Test__ucm_lib_upd__Service, create_phase_error);
    FRIEND_TEST(Test__ucm_lib_upd__Service, create_phase_no_error);
    FRIEND_TEST(Test__ucm_lib_upd__Service, create_gphase_error);
    FRIEND_TEST(Test__ucm_lib_upd__Service, create_gphase_no_error);
#endif

public:
    explicit Service() noexcept;

    Service(Service&&)      = delete;
    Service(Service const&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;

    err::Error register_factory(std::unique_ptr<PhaseFactory>&& factory);

    std::shared_ptr<Phase>
    create_phase(PhaseType type, TargetType target, const Phase::Device& device,
                 UpdateContext& ucontext);

    std::unique_ptr<GroupPhase> create_phase(PhaseType type) noexcept;

protected:
    bool setup_nolock() noexcept override;
    bool startoff_nolock() noexcept override;
    bool shutdown_nolock() noexcept override;

private:
    /// @brief An array to hold the phase factories.
    ///
    /// The array is limited to UCMS_MODULES_NUMBER as it is only logical
    std::array<std::unique_ptr<PhaseFactory>, UCMS_MODULES_NUMBER> factories_{};

    /// @brief A helper method to select the appropriate Factory.
    ///
    /// @return The index to a factory in the factories_ array
    lib::fun::Result<size_t, err::Error>
    select_factory(PhaseType type, TargetType target,
                   const Phase::Device& device);

    /// @brief A helper method to select the appropriate Factory.
    ///
    /// @return The index to a factory in the factories_ array
    fun::Result<size_t, err::Error>
    select_factory(PhaseType type) noexcept;
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__SERVICE_H_
