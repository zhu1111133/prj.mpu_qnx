//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch and ETAS GmbH GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbHand ETAS GmbH .
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/app/upd/phase_stream.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_upd

#ifndef UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_STREAM_H_
#define UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_STREAM_H_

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

/// @class PhaseStream
/// @ingroup bosch_vrte_ucm_app_upd
/// @brief Provide default implementation of PhaseStream.
///
class PhaseStream final : public PhaseWrite
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseStream, ctor);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseStream, Setup);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseStream, Verify);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseStream, Perform);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseStream, LockImage);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseStream, LockDevice);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseStream, TargetDevid);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseStream, AfterSuccess);
    FRIEND_TEST(TestUT__ucm_app_upd__PhaseStream, AfterFailure);
#endif

public:
    explicit PhaseStream(lib::upd::UpdateContext& uctx);

    PhaseStream(PhaseStream&&)      = delete;
    PhaseStream(PhaseStream const&) = delete;

    PhaseStream& operator=(PhaseStream&&)      = delete;
    PhaseStream& operator=(PhaseStream const&) = delete;

    ~PhaseStream() override = default;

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
#endif  // UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_STREAM_H_
