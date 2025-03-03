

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
namespace bosch
{
namespace bsw
{
namespace param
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
    m_parameterUpdaterrProvider->stop();
    m_functionManager->stop();
    m_stmRequester->stop();
    m_securityRequester->stop();

    bosch::bsw::swupdate::utl::TimeHelper::Instance().stopTimeThread();
}

void ComponentsManager::start(FunctionManager::Ptr functionManager,
                              SecurityRequester::Ptr securityRequester,
                              StmRequester::Ptr stmRequester,
                              ParamProvider::Ptr parameterUpdaterrProvider)
{
    Log_Info(m_paraRef.log) << "ComponentsManager::start";
    m_functionManager = std::move(functionManager);
    m_securityRequester = std::move(securityRequester);
    m_stmRequester = std::move(stmRequester);
    m_parameterUpdaterrProvider = std::move(parameterUpdaterrProvider);

    Log_Info(m_paraRef.log) << "Reporting ExecutionState::kRunning state ...";
    // Notify this application started
    if (!reportExecutionState(::ara::exec::ExecutionState::kRunning)) {
        Log_Warn(m_paraRef.log) << "Reporting ExecutionState::kRunning failed";
    }
    else {
        Log_Info(m_paraRef.log) << "Reporting ExecutionState::kRunning successful";
    }

    m_securityRequester->start();
    m_stmRequester->start();
    m_functionManager->start();
    m_parameterUpdaterrProvider->start();
}

}  // namespace param
}  // namespace bsw
}  // namespace bosch
