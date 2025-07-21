// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/app/upd/phase_write.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Maurizio Lanza
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_upd

#ifndef UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_WRITE_H_
#define UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_WRITE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/upd/phase.h"
#include "ucm/lib/dev/image.h"
#include "ucm/lib/dev/device.h"
#include "ucm/lib/dev/posix.h"
#include "ucm/app/upd/update_target.h"
#include "ucm/lib/utl/cancel_handler.h"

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
// coverity[autosar_cpp14_a12_1_6_violation:FALSE] #68777 - The constructor adds new initializations with respect the base class one
class PhaseWrite : public lib::upd::Phase
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, CTor);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond1);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond2);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond3);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond4);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond5);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond6);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond7);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond8);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond9);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond10);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond11);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond11_dev);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond12_dev);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond12);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond13);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond14);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond14_dev);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_cond15);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, Verify);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, Perform);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, AfterSuccess);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, AfterFailure);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, setup_target);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, Verify1);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, Verify_error_get_artefacts);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, Verify2);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, Verify3);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, Verify4);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, Verify5);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, Verify6);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseWrite, Verify7);
#endif

public:
    explicit PhaseWrite(lib::fun::string&& name, lib::upd::UpdateContext& uctx);

    PhaseWrite(PhaseWrite&&)      = delete;
    PhaseWrite(PhaseWrite const&) = delete;

    PhaseWrite& operator=(PhaseWrite&&)      = delete;
    PhaseWrite& operator=(PhaseWrite const&) = delete;

    ~PhaseWrite() override = default;

    ara_error_type setup() noexcept override;

    ara_error_type perform() noexcept override;

    ara_error_type after_failure() noexcept override;

    ara_error_type after_success() noexcept override;

    ara_error_type update() noexcept override;

    ara_error_type cancel() noexcept override;

protected:
    UpdateTarget target_;
    bool streaming_{};
    lib::utl::CancelHandler::CancelPair cancel_info_{false, 0};

    ara_error_type setup_ppl_task_save(const ucm::lib::fun::string& devnode,
                                       off_t s_offset, off_t e_offset) noexcept;
    ara_error_type setup_ppl_task_save(std::unique_ptr<lib::dev::Posix>&& dev,
                                       off_t s_offset, off_t e_offset) noexcept;

    ara_error_type setup_target() noexcept;

    /// \brief Verify checksum artefact
    /// \param[IN] aindex id of the checksum artefact
    /// \return Error code
    ara_error_type verify_id(id_type aindex) noexcept;
};

}  // namespace upd
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}
#endif  // UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_WRITE_H_
