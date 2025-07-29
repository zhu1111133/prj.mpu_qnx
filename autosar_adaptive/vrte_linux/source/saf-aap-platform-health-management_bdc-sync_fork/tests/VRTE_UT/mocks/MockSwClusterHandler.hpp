//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef MOCKSWCLUSTERHANDLER_HPP_INCLUDED
#define MOCKSWCLUSTERHANDLER_HPP_INCLUDED

#include "MockAlive.hpp"
#include "MockCheckpointObserver.hpp"
#include "MockDeadline.hpp"
#include "MockGlobal.hpp"
#include "MockICheckpointSupervision.hpp"
#include "MockISupervision.hpp"
#include "MockLocal.hpp"
#include "MockNotification.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessStateReader.hpp"
#include "MockRingBufferHelper.hpp"
#include "MockSharedMemory.hpp"
#include "MockSupervisedEntityIfDaemon.hpp"
#include "ara/core/string.h"
#include "bosch/vrte/saf/daemon/SwClusterHandler.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace daemon
{

class MockSwClusterHandler : public SwClusterHandler
{
public:
    MockSwClusterHandler(void) : SwClusterHandler("SomeSwCluster")
    {
    }
    MOCK_METHOD(bool, constructWorkers,
                (flatcfg::FlatCfg & flatCfgPhm_p, ifexm::ProcessStateReader& f_processStateReader_r,
                 factory::MachineConfigFactory::SupervisionBufferConfig f_bufferConfig),
                (noexcept(false)));
    MOCK_METHOD(bool, performCyclicTriggers, (const timers::NanoSecondType f_syncTimestamp), ());
    MOCK_METHOD(bool, hasRecoveryNotificationTimeout, (), (const, noexcept));
};

static MockSwClusterHandler* s_mockSwClusterHandler_p = new MockSwClusterHandler;

SwClusterHandler::SwClusterHandler(const ara::core::String& f_swClusterName_r) :
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory)), f_swClusterName(f_swClusterName_r)
{
}

SwClusterHandler::~SwClusterHandler()
{
}

bool SwClusterHandler::constructWorkers(
    flatcfg::FlatCfg& flatCfgPhm_p, ifexm::ProcessStateReader& f_processStateReader_r,
    factory::MachineConfigFactory::SupervisionBufferConfig f_bufferConfig) noexcept(false)
{
    return s_mockSwClusterHandler_p->constructWorkers(flatCfgPhm_p, f_processStateReader_r, f_bufferConfig);
}

void SwClusterHandler::performCyclicTriggers(const timers::NanoSecondType f_syncTimestamp)
{
    s_mockSwClusterHandler_p->performCyclicTriggers(f_syncTimestamp);
}

bool SwClusterHandler::hasRecoveryNotificationTimeout() const noexcept
{
    return s_mockSwClusterHandler_p->hasRecoveryNotificationTimeout();
}

}  // namespace daemon
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
