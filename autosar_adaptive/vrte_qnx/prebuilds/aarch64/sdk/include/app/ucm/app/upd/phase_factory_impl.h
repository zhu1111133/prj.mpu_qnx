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

/// @file         ucm/app/upd/phase_factory_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmBH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_FACTORY_IMPL_H_
#define UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_FACTORY_IMPL_H_

#include <mutex>
#include <memory>
#include <utility>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/upd/phase_factory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace upd {

class PhaseFactoryImpl final : public lib::upd::PhaseFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_upd__PhaseFactoryImpl, CreateImpl1);
    FRIEND_TEST(Test__ucm_app_upd__PhaseFactoryImpl, CreateImpl2);
    FRIEND_TEST(Test__ucm_app_upd__PhaseFactoryImpl, IsSupported);
#endif

public:
    explicit PhaseFactoryImpl() = default;

    PhaseFactoryImpl(PhaseFactoryImpl&&)      = delete;
    PhaseFactoryImpl(PhaseFactoryImpl const&) = delete;

    PhaseFactoryImpl& operator=(PhaseFactoryImpl&&)      = delete;
    PhaseFactoryImpl& operator=(PhaseFactoryImpl const&) = delete;

    ~PhaseFactoryImpl() = default;

    bool is_supported(lib::upd::PhaseType) noexcept override;

    bool is_supported(lib::upd::PhaseType, lib::upd::TargetType target,
                      const lib::upd::Phase::Device&) noexcept override;

protected:
    std::shared_ptr<lib::upd::Phase>
    create_impl(lib::upd::PhaseType type, lib::upd::TargetType target,
                const lib::upd::Phase::Device& device,
                lib::upd::UpdateContext& ucontext) noexcept override;

    std::unique_ptr<lib::upd::GroupPhase>
    create_impl(lib::upd::PhaseType type) noexcept override;
};

}  // namespace upd
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_UPD__PHASE_FACTORY_IMPL_H_
