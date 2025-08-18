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

/// @file         ucm/lib/upd/phase_factory.h
/// @brief
/// @copyright    Rober Bosch GmBH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__PHASE_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__PHASE_FACTORY_H_

#include <mutex>
#include <memory>
#include <utility>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/upd/types.h"
#include "ucm/lib/upd/phase.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/upd/group_phase.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class PhaseFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__PhaseFactory, CTor);
#endif

public:
    virtual ~PhaseFactory() = default;

    virtual bool is_supported(PhaseType) noexcept = 0;

    virtual bool is_supported(PhaseType, TargetType target,
                              const Phase::Device&) noexcept = 0;

    std::shared_ptr<Phase>
    create(PhaseType type, TargetType target, const Phase::Device& device,
           UpdateContext& ucontext);

    std::unique_ptr<GroupPhase> create(PhaseType type) noexcept;

protected:
    mutable std::mutex mutex_{};

    explicit PhaseFactory() noexcept = default;

    PhaseFactory(PhaseFactory&&)      = delete;
    PhaseFactory(PhaseFactory const&) = delete;

    PhaseFactory& operator=(PhaseFactory&&)      = delete;
    PhaseFactory& operator=(PhaseFactory const&) = delete;

    virtual std::shared_ptr<Phase>
    create_impl(PhaseType type, TargetType target, const Phase::Device& device,
                UpdateContext& ucontext) = 0;

    virtual std::unique_ptr<GroupPhase>
    create_impl(PhaseType type) noexcept = 0;
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__PHASE_FACTORY_H_
