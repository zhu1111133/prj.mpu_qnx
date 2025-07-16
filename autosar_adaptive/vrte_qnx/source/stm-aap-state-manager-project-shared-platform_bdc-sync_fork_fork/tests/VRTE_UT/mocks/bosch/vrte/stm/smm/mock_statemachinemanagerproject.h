//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/smm/mock_statemachinemanagerproject.h
/// @brief     Mock implementation of smm::CStateMachineManagerProject
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_STATEMACHINEMANAGERPROJECT_H_INCLUDED
#define MOCK_STATEMACHINEMANAGERPROJECT_H_INCLUDED

#include "bosch/vrte/stm/smm/statemachine.hpp"
#include "bosch/vrte/stm/smm/statemachinemanagerproject.hpp"
#include "bosch/vrte/stm/smm/transitiontable.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace smm
{

class Mock_StateMachineManagerProject
{
public:
    MOCK_METHOD3(getStateMachine,
                 bool(std::shared_ptr<CStateMachine>&, std::shared_ptr<CTransitionTable>&, const String&));
    MOCK_METHOD2(getStateMachines, bool(Vector<String>&, const Vector<String>&));
    MOCK_METHOD1(removeStateMachines, void(const Vector<String>&));
    MOCK_METHOD2(handleEvent, void(uint64_t, const String&));
    MOCK_METHOD1(handleEventFGFail, void(const String&));
    MOCK_METHOD1(handleEventStateMachineService, void(const String&));
    MOCK_METHOD1(handleEventSuccess, void(const String&));
    MOCK_METHOD1(handleEventSetSMState, void(const String&));
    MOCK_METHOD0(run, void());
    MOCK_METHOD0(init, void());
    MOCK_METHOD0(reloadConfiguration, bool());
    MOCK_METHOD2(setSmState, void(const String&, const String&));
    MOCK_METHOD3(processControllerActionItems,
                 void(const std::shared_ptr<CStateMachine>&, const std::shared_ptr<CTransitionTable>&, const String&));
    MOCK_METHOD1(getStateMachineContainingRequest, std::shared_ptr<CStateMachine>(const String));
    MOCK_METHOD1(handleRecoveryForActionItemTimeout, void(const String&));
    MOCK_CONST_METHOD0(getControllerName, const String&());
};

/// @brief: Mock implementation of smm::CStateMachineManagerProject
CStateMachineManagerProject::CStateMachineManagerProject(eh::CIEventHandler&      f_eh,
                                                         ecucfg::CIConfigManager& f_ecucfg,
                                                         persistency::CIPersistencyHandler& f_persistency,
                                                         const String&            f_subsystemName)
    : CStateMachineManager(f_eh, f_subsystemName)
    , m_stateMachines()
    , m_ecucfg(f_ecucfg)
    , m_persistency(f_persistency)
    , m_updateActive(false)
    , m_sotaStepPrepareUpdate{f_eh, f_ecucfg, *this}
    , m_sotaStepPrepareRollback{f_eh, f_ecucfg, *this}
    , m_sotaStepVerifyUpdate{f_eh, f_ecucfg, *this}
    , m_sotaStepResetMachine{f_eh, f_ecucfg, *this}
    , m_sotaStepStopUpdateSession{f_eh, f_ecucfg, *this}
    , m_controllerName()
{
}

Mock_StateMachineManagerProject* g_mockStateMachineManagerProject = nullptr;

void CStateMachineManagerProject::handleEvent(uint64_t f_event, const String& f_data)
{
    g_mockStateMachineManagerProject->handleEvent(f_event, f_data);
}

void CStateMachineManagerProject::handleEventFGFail(const String& f_data)
{
    g_mockStateMachineManagerProject->handleEventFGFail(f_data);
}

void CStateMachineManagerProject::handleEventStateMachineService(const String& f_data)
{
    g_mockStateMachineManagerProject->handleEventStateMachineService(f_data);
}

void CStateMachineManagerProject::handleEventSuccess(const String& f_data)
{
    g_mockStateMachineManagerProject->handleEventSuccess(f_data);
}

void CStateMachineManagerProject::handleEventSetSMState(const String& f_data)
{
    g_mockStateMachineManagerProject->handleEventSetSMState(f_data);
}

void CStateMachineManagerProject::run()
{
    g_mockStateMachineManagerProject->run();
}

void CStateMachineManagerProject::init()
{
    g_mockStateMachineManagerProject->init();
}

void CStateMachineManagerProject::setSmState(const String& f_stateMachine, const String& f_trigger)
{
    g_mockStateMachineManagerProject->setSmState(f_stateMachine, f_trigger);
}

void CStateMachineManagerProject::processControllerActionItems(
    const std::shared_ptr<CStateMachine>&    f_stateMachine,
    const std::shared_ptr<CTransitionTable>& f_transitionTable,
    const String&                            f_nextState)
{
    g_mockStateMachineManagerProject->processControllerActionItems(f_stateMachine, f_transitionTable, f_nextState);
}

bool CStateMachineManagerProject::getStateMachine(std::shared_ptr<CStateMachine>&    f_stateMachine,
                                                  std::shared_ptr<CTransitionTable>& f_transitionTable,
                                                  const String&                      f_name)
{
    return g_mockStateMachineManagerProject->getStateMachine(f_stateMachine, f_transitionTable, f_name);
}

bool CStateMachineManagerProject::getStateMachines(Vector<String>& f_stateMachines, const Vector<String>& f_fgs)
{
    return g_mockStateMachineManagerProject->getStateMachines(f_stateMachines, f_fgs);
}

const String& CStateMachineManagerProject::getControllerName() const
{
    return g_mockStateMachineManagerProject->getControllerName();
}

void CStateMachineManagerProject::removeStateMachines(const Vector<String>& f_stateMachines)
{
    g_mockStateMachineManagerProject->removeStateMachines(f_stateMachines);
}

bool CStateMachineManagerProject::reloadConfiguration()
{
    return g_mockStateMachineManagerProject->reloadConfiguration();
}

std::shared_ptr<CStateMachine> CStateMachineManagerProject::getStateMachineContainingRequest(const String& f_request)
{
    return g_mockStateMachineManagerProject->getStateMachineContainingRequest(f_request);
}

void CStateMachineManagerProject::handleRecoveryForActionItemTimeout(const String& f_data)
{
    g_mockStateMachineManagerProject->handleRecoveryForActionItemTimeout(f_data);
}

const String& getControllerName()
{
    return g_mockStateMachineManagerProject->getControllerName();
}

CStateMachineManagerProject::~CStateMachineManagerProject() = default;

CREATE_MOCK_INSTANCE(Mock_StateMachineManagerProject, g_mockStateMachineManagerProject);

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_STATEMACHINEMANAGERPROJECT_H_INCLUDED
