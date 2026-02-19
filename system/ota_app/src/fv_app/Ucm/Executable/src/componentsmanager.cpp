

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucm/Executable/src/componentsmanager.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "componentsmanager.hpp"
#include "timehelper.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2322, 2442, 2528, 4151, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucm
{
ComponentsManager::ComponentsManager(std::unique_ptr<ara::exec::ExecutionClient> executionClient, ComponentParameterRef& paraRef)
    : m_executionClient{std::move(executionClient)}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create ComponentsManager";
}

bool ComponentsManager::reportExecutionState(ara::exec::ExecutionState state) const
{
    const bool clientIsAvailable = m_executionClient.get() != nullptr;
    return clientIsAvailable && m_executionClient->ReportExecutionState(state).HasValue();
}

void ComponentsManager::stop() const
{
    m_ucmProvider->stop();
    // m_stmRequester->stop();
    m_functionManager->stop();
    m_driveUpdaterProvider->stop();
    bosch::bsw::swupdate::utl::TimeHelper::Instance().stopTimeThread();
}
void ComponentsManager::start(FunctionManager::Ptr functionManager,
                              UCMProvider::Ptr ucmProvider,
                              DriveUpdaterProvider::Ptr driveUpdaterProvider)
                            //   StmRequester::Ptr stmRequester)
{
    Log_Info(m_paraRef.log) << "ComponentsManager::start";
    m_functionManager = std::move(functionManager);
    m_ucmProvider = std::move(ucmProvider);
    m_driveUpdaterProvider = std::move(driveUpdaterProvider);
    // m_stmRequester = std::move(stmRequester);

    Log_Info(m_paraRef.log) << "Reporting ExecutionState::kRunning state ...";
    // Notify this application started
    if (!reportExecutionState(::ara::exec::ExecutionState::kRunning)) {
        Log_Warn(m_paraRef.log) << "Reporting ExecutionState::kRunning failed";
    }
    else {
        Log_Info(m_paraRef.log) << "Reporting ExecutionState::kRunning successful";
    }

    // vmstate should be the first, wait for vm state enters operation mode
    // driveupdate provider should start befor vmstate requester as driveupdate provider needs handle init message from vmstate requester
    m_driveUpdaterProvider->start();
    m_functionManager->start();
    // m_stmRequester->start();
    m_ucmProvider->start();
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
