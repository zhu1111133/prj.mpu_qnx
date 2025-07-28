//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocs/ucm/lib/upd/phase_factory/ucm/lib/upd/phase_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__PHASE_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__PHASE_FACTORY_H_

#include <mutex>
#include <memory>
#include <utility>

#include "ucm/mock/sequence.h"

#include "ucm/lib/upd/phase.h"
#include "ucm/lib/upd/group_phase.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class PhaseFactory : virtual protected ucm::mock::Sequence
{
public:
    virtual ~PhaseFactory() = default;

    virtual bool
    is_supported(PhaseType) noexcept = 0;

    virtual bool
    is_supported(PhaseType, TargetType, const Phase::Device&) noexcept = 0;

    std::shared_ptr<Phase>
    create(PhaseType, TargetType, const Phase::Device&, UpdateContext&)
    {
        return pop<std::shared_ptr<Phase>&>();
    }

    std::unique_ptr<GroupPhase>
    create(PhaseType)
    {
        return pop<std::unique_ptr<GroupPhase>>();
    }

protected:
    mutable std::mutex mutex_{};

    explicit PhaseFactory() noexcept = default;

    PhaseFactory(PhaseFactory&&)      = delete;
    PhaseFactory(PhaseFactory const&) = delete;

    PhaseFactory& operator=(PhaseFactory&&)      = delete;
    PhaseFactory& operator=(PhaseFactory const&) = delete;

    virtual std::shared_ptr<Phase>
    create_impl(PhaseType, TargetType, const Phase::Device&,
                UpdateContext&) = 0;

    virtual std::unique_ptr<GroupPhase>
    create_impl(PhaseType) = 0;
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__PHASE_FACTORY_H_
