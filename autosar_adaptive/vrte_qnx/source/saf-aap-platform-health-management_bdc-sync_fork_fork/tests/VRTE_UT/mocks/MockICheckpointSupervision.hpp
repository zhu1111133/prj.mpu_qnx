//===================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------
/// @copyright (c) 2020-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===================================================================================

#ifndef MOCKICHECKPOINTSUPERVISION_HPP_INCLUDED
#define MOCKICHECKPOINTSUPERVISION_HPP_INCLUDED

#include "bosch/vrte/saf/supervision/ICheckpointSupervision.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

class MockICheckpointSupervision
{
public:
    MockICheckpointSupervision() = default;
    virtual ~MockICheckpointSupervision() = default;

    MOCK_METHOD(bool, attachObserver, (Local & f_localSupervision_r));
    MOCK_METHOD(void, updateData, (const bosch::vrte::saf::ifappl::CheckpointObserver& f_checkpoint_r),
                (noexcept(true)));
    MOCK_METHOD(void, evaluate, (timers::NanoSecondType));
    MOCK_METHOD(ifexm::ProcessCfg::ProcessExecutionError, getProcessExecutionError, (), (const, noexcept(true)));
};

MockICheckpointSupervision* s_mockICheckpointSupervision_p = new MockICheckpointSupervision;

ICheckpointSupervision::ICheckpointSupervision(const CheckpointSupervisionCfg& f_supervisionConfig_p) :
    ISupervision(f_supervisionConfig_p.cfgName_p)
{
}

ifexm::ProcessCfg::ProcessExecutionError ICheckpointSupervision::getProcessExecutionError(void) const noexcept(true)
{
    return s_mockICheckpointSupervision_p->getProcessExecutionError();
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
