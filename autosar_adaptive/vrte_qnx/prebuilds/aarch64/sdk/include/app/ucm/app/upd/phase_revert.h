//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmBH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmBH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/app/upd/phase_revert.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmBH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_upd

#ifndef UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_REVERT_H_
#define UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_REVERT_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/upd/phase.h"

/// @addtogroup bosch_vrte_ucm_app_upd
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace upd {

/// @class PhaseRevert
/// @ingroup bosch_vrte_ucm_app_upd
/// @brief Provide default implementation of PhaseRevert.
///
class PhaseRevert final : public lib::upd::Phase
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_upd__PhaseRevert, CTor);
    FRIEND_TEST(Test__ucm_app_upd__PhaseRevert, Setup);
    FRIEND_TEST(Test__ucm_app_upd__PhaseRevert, Verify);
    FRIEND_TEST(Test__ucm_app_upd__PhaseRevert, Perform);
    FRIEND_TEST(Test__ucm_app_upd__PhaseRevert, AfterSuccess);
    FRIEND_TEST(Test__ucm_app_upd__PhaseRevert, AfterFailure);
#endif

public:
    explicit PhaseRevert(lib::upd::UpdateContext& uctx);

    PhaseRevert(PhaseRevert&&)      = delete;
    PhaseRevert(PhaseRevert const&) = delete;

    PhaseRevert& operator=(PhaseRevert&&)      = delete;
    PhaseRevert& operator=(PhaseRevert const&) = delete;

    ~PhaseRevert() = default;

    ara_error_type setup() noexcept override;

    ara_error_type verify() noexcept override;

    ara_error_type perform() noexcept override;

    ara_error_type after_failure() noexcept override;

    ara_error_type after_success() noexcept override;

    ara_error_type update() noexcept override;

    ara_error_type cancel() noexcept override;
};

}  // namespace upd
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}
#endif  // UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_REVERT_H_
