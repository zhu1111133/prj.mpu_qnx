// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/app/upd/phase_install.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_upd

#ifndef UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_INSTALL_H_
#define UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_INSTALL_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/upd/phase.h"
#include "ucm/lib/dev/image.h"
#include "ucm/lib/dev/device.h"
#include "ucm/app/upd/update_target.h"
#include "ucm/app/upd/phase_write.h"

/// @addtogroup bosch_vrte_ucm_app_upd
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace upd {

/// @class PhaseInstall
/// @ingroup bosch_vrte_ucm_app_upd
/// @brief Provide default implementation of PhaseInstall.
///
class PhaseInstall final : public PhaseWrite
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, CTor);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond1);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond2);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond3);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond4);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond5);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond6);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond7);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond8);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond9);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond10);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond11);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond12);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond13);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond14);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, setup_cond15);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, Verify);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, Perform);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, AfterSuccess);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseInstall, AfterFailure);
#endif

public:
    explicit PhaseInstall(lib::upd::UpdateContext& uctx);

    PhaseInstall(PhaseInstall&&)      = delete;
    PhaseInstall(PhaseInstall const&) = delete;

    PhaseInstall& operator=(PhaseInstall&&)      = delete;
    PhaseInstall& operator=(PhaseInstall const&) = delete;

    ~PhaseInstall() = default;

    ara_error_type setup() noexcept override;

    ara_error_type verify() noexcept override;

    ara_error_type perform() noexcept override;

    ara_error_type after_failure() noexcept override;

    ara_error_type after_success() noexcept override;

    ara_error_type update() noexcept override;

    ara_error_type cancel() noexcept override;

private:
    ara_error_type
    setup_ppl_task_load(const ucm::lib::fun::string& filename) noexcept;
    ara_error_type
    setup_ppl_task_load(std::unique_ptr<lib::dev::Posix>&& dev) noexcept;
};

}  // namespace upd
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}
#endif  // UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_INSTALL_H_
