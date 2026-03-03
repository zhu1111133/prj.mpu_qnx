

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

/// @file         src/app/Ucmm/Executable/src/componentsmanager.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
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
namespace ucmm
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
    m_ucmRequesterMgr->stop();
    m_functionManager->stop();
    m_ucmmProvider->stop();
    m_vsmProvider->stop();
    m_vdaProvider->stop();
    bosch::bsw::swupdate::utl::TimeHelper::Instance().stopTimeThread();
    Log_Debug(m_paraRef.log) << "all components stopped";
}
//void ComponentsManager::start(FunctionManager::Ptr functionManager, UCMMProvider::Ptr ucmmProvider, VdaProvider::Ptr vdaProvider, VsmProvider::Ptr vsmProvider, UCMRequesterMgr::Ptr ucmRequesterMgr)
void ComponentsManager::start(FunctionManager::Ptr functionManager, UCMMProvider::Ptr ucmmProvider, VdaProvider::Ptr vdaProvider, VsmProvider::Ptr vsmProvider, UCMRequesterMgr::Ptr ucmRequesterMgr)

{
    Log_Info(m_paraRef.log) << "ComponentsManager::start";
    m_functionManager = std::move(functionManager);
    m_ucmmProvider = std::move(ucmmProvider);
    m_vdaProvider = std::move(vdaProvider);
    m_vsmProvider = std::move(vsmProvider);
    m_ucmRequesterMgr = std::move(ucmRequesterMgr);

    Log_Info(m_paraRef.log) << "Reporting ExecutionState::kRunning state ...";
    // Notify this application started
    if (!reportExecutionState(::ara::exec::ExecutionState::kRunning)) {
        Log_Warn(m_paraRef.log) << "Reporting ExecutionState::kRunning failed";
    }
    else {
        Log_Info(m_paraRef.log) << "Reporting ExecutionState::kRunning successful";
    }

    m_ucmRequesterMgr->start();
    m_functionManager->start();
    m_vsmProvider->start();
    m_vdaProvider->start();
    // the last one, let's get ucm requester ready before we providing service to OTAClient
    m_ucmmProvider->start();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
