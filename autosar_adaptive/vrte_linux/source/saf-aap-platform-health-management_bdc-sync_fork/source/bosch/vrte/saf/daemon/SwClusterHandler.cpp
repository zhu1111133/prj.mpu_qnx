//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "bosch/vrte/saf/daemon/SwClusterHandler.hpp"

#include "bosch/vrte/saf/factory/FlatCfgFactory.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIf.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfDaemon.hpp"
#include "bosch/vrte/saf/ipc/Ipc_SharedMemory.hpp"
#include "bosch/vrte/saf/recovery/Notification.hpp"
#include "bosch/vrte/saf/supervision/Alive.hpp"
#include "bosch/vrte/saf/supervision/Deadline.hpp"
#include "bosch/vrte/saf/supervision/Global.hpp"
#include "bosch/vrte/saf/supervision/Local.hpp"
#include "bosch/vrte/saf/supervision/Logical.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace daemon
{

SwClusterHandler::SwClusterHandler(const ara::core::String& f_swClusterName_r) :
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory)),
    f_swClusterName(f_swClusterName_r),
    processStates{},
    supervisedEntityIfIpcs{},
    supervisedEntityInterfaces{},
    checkpoints{},
    aliveSupervisions{},
    deadlineSupervisions{},
    logicalSupervisions{},
    localSupervisions{},
    globalSupervisions{},
    recoveryNotifications{}
{
    if (f_swClusterName_r.empty())
    {
        logger_r.LogError() << "Software Cluster Handler: Software cluster name is empty!";
    }
}

SwClusterHandler::~SwClusterHandler()
{
    for (auto& supervisedEntityIpc : supervisedEntityIfIpcs)
    {
        static_cast<void>(supervisedEntityIpc.destroy());
    }
}

/* RULECHECKER_comment(0, 3, check_max_cyclomatic_complexity, "Max cyclomatic complexity violation\
   is tolerated for this function. ", true_no_defect) */
bool SwClusterHandler::constructWorkers(
    flatcfg::FlatCfg& flatCfgPhm_p, ifexm::ProcessStateReader& f_processStateReader_r,
    factory::MachineConfigFactory::SupervisionBufferConfig f_bufferConfig) noexcept(false)
{
    bool isSuccess{false};
    factory::FlatCfgFactory flatCfgFactory(f_bufferConfig);

    isSuccess = flatCfgFactory.init(flatCfgPhm_p, f_swClusterName);
    if (isSuccess)
    {
        logger_r.LogInfo() << "Software Cluster Handler starts constructing workers:" << f_swClusterName.c_str();
        isSuccess = flatCfgFactory.createProcessStates(processStates, f_processStateReader_r);
    }
    if (isSuccess)
    {
        isSuccess = flatCfgFactory.createSupervisedEntityIfIpcs(supervisedEntityIfIpcs);
    }
    if (isSuccess)
    {
        isSuccess =
            flatCfgFactory.createSupervisedEntityIf(supervisedEntityInterfaces, supervisedEntityIfIpcs, processStates);
    }
    if (isSuccess)
    {
        isSuccess = flatCfgFactory.createSupervisionCheckpoints(checkpoints, supervisedEntityInterfaces);
    }
    if (isSuccess)
    {
        isSuccess = flatCfgFactory.createAliveSupervisions(aliveSupervisions, checkpoints, processStates);
    }
    if (isSuccess)
    {
        isSuccess = flatCfgFactory.createDeadlineSupervisions(deadlineSupervisions, checkpoints, processStates);
    }
    if (isSuccess)
    {
        isSuccess = flatCfgFactory.createLogicalSupervisions(logicalSupervisions, checkpoints, processStates);
    }
    if (isSuccess)
    {
        isSuccess = flatCfgFactory.createLocalSupervisions(localSupervisions, aliveSupervisions, deadlineSupervisions,
                                                           logicalSupervisions);
    }
    if (isSuccess)
    {
        isSuccess = flatCfgFactory.createGlobalSupervisions(globalSupervisions, localSupervisions, processStates);
    }
    if (isSuccess)
    {
        isSuccess = flatCfgFactory.createRecoveryNotifications(recoveryNotifications, globalSupervisions);
    }
    if (isSuccess)
    {
        // Start searching for RecoveryAction proxy instance
        for (auto& notification : recoveryNotifications)
        {
            if (!notification.initProxy())
            {
                isSuccess = false;
                break;
            }
        }
    }
    if (isSuccess)
    {
#ifndef MODE_DEPENDENCY_ON
        for (auto& processState : processStates)
        {
            // Set process state and function group state so as to activate supervisions.
            // Do one initial data push from all Process State class.
            // Implementation will be changed once EXM interface is functional.
            processState.setState(ifexm::ProcessState::EProcState::running);
            processState.setFunctionGroupState(0);
            processState.setTimestamp(1U);
            processState.pushData();
        }
#endif
    }

    if (isSuccess == false)
    {
        logger_r.LogError() << "Software Cluster Handler is unable to construct the required worker objects.";
    }
    return isSuccess;
}

void SwClusterHandler::checkInterfaceForNewData(const timers::NanoSecondType f_syncTimestamp)
{
    for (auto& supervisedEntityInterface : supervisedEntityInterfaces)
    {
        supervisedEntityInterface.checkForNewData(f_syncTimestamp);
    }
}

void SwClusterHandler::evaluateSupervisions(const timers::NanoSecondType f_syncTimestamp)
{
    for (auto& alive : aliveSupervisions)
    {
        alive.evaluate(f_syncTimestamp);
    }

    for (auto& deadline : deadlineSupervisions)
    {
        deadline.evaluate(f_syncTimestamp);
    }

    for (auto& logical : logicalSupervisions)
    {
        logical.evaluate(f_syncTimestamp);
    }

    for (auto& local : localSupervisions)
    {
        local.evaluate(f_syncTimestamp);
    }

    for (auto& global : globalSupervisions)
    {
        global.evaluate(f_syncTimestamp);
    }
}

void SwClusterHandler::evaluateRecoveryNotifications(void)
{
    for (auto& notification : recoveryNotifications)
    {
        notification.cyclicTrigger();
    }
}

/* RULECHECKER_comment(1:0,1:0, check_member_function_missing_static, "Method uses non-static members and cannot be\
made static", false) */
bool SwClusterHandler::hasRecoveryNotificationTimeout() const noexcept
{
    bool hasTimeout = false;
    for (const auto& notification : recoveryNotifications)
    {
        if (notification.isFinalTimeoutStateReached())
        {
            hasTimeout = true;
            break;
        }
    }
    return hasTimeout;
}

void SwClusterHandler::performCyclicTriggers(const timers::NanoSecondType f_syncTimestamp)
{
    checkInterfaceForNewData(f_syncTimestamp);
    evaluateSupervisions(f_syncTimestamp);
    evaluateRecoveryNotifications();
}

}  // namespace daemon
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
