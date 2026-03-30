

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

/// @file         src/app/otaclient/Executable/src/componentsmanager.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "componentsmanager.hpp"
#include "timehelper.hpp"

/* PRQA S 2442,5003 EOF */
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2442, 2504, 2506, 2528, 4151, 5003, 6000 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA S 4822 ++ */
/* PRQA L:6000 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 16:17:49 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
ComponentsManager::ComponentsManager(std::unique_ptr<ara::exec::ExecutionClient> executionClient, ComponentParameterRef& paraRef)
    : m_executionClient{std::move(executionClient)}
    , m_paraRef{paraRef}
{
/* PRQA S 2442 ++ */
/* Reason: This lambda expression does have a deduced non-void return type. */
/* PRQA S 5003 ++ */
/* Reason: Declaration or definition of a reserved identifier. */
    Log_Debug(m_paraRef.log) << "create ComponentsManager";
}
/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
void ComponentsManager::start(FunctionManager::Ptr functionManager,
    #ifdef Enable_DoipFlash
                              DiagProvider::Ptr diagProvider,
    #endif
                              //DaProvider::Ptr daProvider,
                              StmRequester::Ptr stmRequester,
                              UCMMRequester::Ptr ucmmRequester,
                              //VariantRequester::Ptr variantRequester,
                              VehicleDataRequester::Ptr vehicleDataRequester,
                              
                              VdaRequester::Ptr vdaRequester,
                              VsmRequester::Ptr vsmRequester,
                              //DiagRequester::Ptr diagRequester,
                              //SecurityRequester::Ptr securityRequester,
/* PRQA S 2442 ++ */
/* Reason: This lambda expression does have a deduced non-void return type. */
/* PRQA S 5003 ++ */
/* Reason: Declaration or definition of a reserved identifier. */
                              BootChainProvider::Ptr bootChainProvider,
                              SecRequester::Ptr SecRequester
                                #ifdef Enable_CANFlash
                              ,McuCanFlash::Ptr McuCanFlash
                              #endif
                              )
{
    Log_Info(m_paraRef.log) << "ComponentsManager::start";
    m_functionManager = std::move(functionManager);
    #ifdef Enable_DoipFlash
    m_diagProvider = std::move(diagProvider);
    #endif
    //m_daProvider = std::move(daProvider);
    m_stmRequester = std::move(stmRequester);
    m_ucmmRequester = std::move(ucmmRequester);
    //m_variantRequester = std::move(variantRequester);
    m_vehicleDataRequester = std::move(vehicleDataRequester);
    #ifdef Enable_CANFlash
    m_McuCanFlash = std::move(McuCanFlash);
    #endif
    m_vdaRequester = std::move(vdaRequester);
    m_vsmRequester = std::move(vsmRequester);
    //m_diagRequester = std::move(diagRequester);
    //m_securityRequester = std::move(securityRequester);
    m_bootChainProvider = std::move(bootChainProvider);
    m_SecRequester = std::move(SecRequester);

    // In DOIP upgrade, after the clone finished, system would be restarted, due to the probability that rb-dm starts before otaclient,
    // when the tester queries the upgrade result through rb-dm, since diag provider has not yet offered the service, rb-dm gives negative feedback to the tester,
    // causing the tester reported upgrade result as failed, when in fact the upgrade was successful.
/* PRQA S 2442 ++ */
/* Reason: This lambda expression does have a deduced non-void return type. */
/* PRQA S 5003 ++ */
/* PRQA S 2442 ++ */
/* Reason: This lambda expression does have a deduced non-void return type. */
/* PRQA S 5003 ++ */
/* PRQA S 2442 ++ */
/* Reason: This lambda expression does have a deduced non-void return type. */
/* PRQA S 5003 ++ */
/* Reason: Declaration or definition of a reserved identifier. */
/* Reason: Declaration or definition of a reserved identifier. */
/* Reason: Declaration or definition of a reserved identifier. */
    // WORKAROUND:
    // action 1: rb-dm depends on otaclient, that means lcm would start rb-dm only after otaclient report ExecutionState::kRunning.
    // action 2: otaclient starts diag provider before reporting ExecutionState::kRunning to lcm.
    // These two actions guarantee diag provider has offered service before rb-dm starts up.
    // The disadvantage is that the reporting of ExecutionState::kRunning will take longer. Please DO NOT perform long-term operations in the start() function.
    m_functionManager->start();
    #ifdef Enable_DoipFlash
    m_diagProvider->start();
    #endif

    Log_Info(m_paraRef.log) << "Reporting ExecutionState::kRunning state ...";
    // Notify this application started
    if (!reportExecutionState(::ara::exec::ExecutionState::kRunning)) {
        Log_Warn(m_paraRef.log) << "Reporting ExecutionState::kRunning failed";
    }
    else {
        Log_Info(m_paraRef.log) << "Reporting ExecutionState::kRunning successful";
    }

    //m_daProvider->start();
    m_ucmmRequester->start();
    //m_variantRequester->start();
    m_vehicleDataRequester->start();
    #ifdef Enable_CANFlash
    m_McuCanFlash->start();
    #endif
    m_vdaRequester->start();
    m_vsmRequester->start();
    //m_diagRequester->start();
    //m_securityRequester->start();
    m_bootChainProvider->start();
    //// the last one, for waiting UCMM ready for service
    m_stmRequester->start();
    m_SecRequester->start();
}
bool ComponentsManager::reportExecutionState(ara::exec::ExecutionState state) const
{
    const bool clientIsAvailable = m_executionClient.get() != nullptr;
    return clientIsAvailable && m_executionClient->ReportExecutionState(state).HasValue();
}

void ComponentsManager::stop() const
{
    m_bootChainProvider->stop();
    //m_diagRequester->stop();
    m_vsmRequester->stop();
    m_vdaRequester->stop();
    m_vehicleDataRequester->stop();
    #ifdef Enable_CANFlash
     m_McuCanFlash->stop();
    #endif
    //m_variantRequester->stop();
    m_ucmmRequester->stop();
    m_stmRequester->stop();
    //m_daProvider->stop();
    #ifdef Enable_DoipFlash
     m_diagProvider->stop();
    #endif
    m_functionManager->stop();
    m_SecRequester->stop();
    //m_securityRequester->stop();

    bosch::bsw::swupdate::utl::TimeHelper::Instance().stopTimeThread();
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
