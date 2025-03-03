//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/smm/mock_sotastrategies.hpp
/// @brief     Mocks for classes in sotastrategies.hpp
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_SOTASTRATEGIES_HPP_INCLUDED
#define MOCK_SOTASTRATEGIES_HPP_INCLUDED

#include "bosch/vrte/stm/smm/sotastrategies.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace smm
{

class Mock_CSotaStrategyBase
{
public:
    MOCK_CONST_METHOD1(isStateMachineInAffectedList, bool(const String&));
};

class Mock_CSotaStrategyPrepareUpdate
{
public:
    MOCK_METHOD1(start, bool(const Vector<String>&));
    MOCK_METHOD2(handleEvent, bool(uint64_t, const String&));
};

class Mock_CSotaStrategyPrepareRollback
{
public:
    MOCK_METHOD1(start, bool(const Vector<String>&));
    MOCK_METHOD2(handleEvent, bool(uint64_t, const String&));
};

class Mock_CSotaStrategyVerifyUpdate
{
public:
    MOCK_METHOD1(start, bool(const Vector<String>&));
    MOCK_METHOD2(handleEvent, bool(uint64_t, const String&));
};

class Mock_CSotaStrategyStopUpdateSession
{
public:
    MOCK_METHOD1(start, bool(const Vector<String>&));
    MOCK_METHOD2(handleEvent, bool(uint64_t, const String&));
};

class Mock_CSotaStrategyResetMachine
{
public:
    MOCK_METHOD1(start, bool(const Vector<String>&));
    MOCK_METHOD2(handleEvent, bool(uint64_t, const String&));
};

Mock_CSotaStrategyBase*              g_mockCSotaStrategyBase              = nullptr;
Mock_CSotaStrategyPrepareUpdate*     g_mockCSotaStrategyPrepareUpdate     = nullptr;
Mock_CSotaStrategyPrepareRollback*   g_mockCSotaStrategyPrepareRollback   = nullptr;
Mock_CSotaStrategyVerifyUpdate*      g_mockCSotaStrategyVerifyUpdate      = nullptr;
Mock_CSotaStrategyResetMachine*      g_mockCSotaStrategyResetMachine      = nullptr;
Mock_CSotaStrategyStopUpdateSession* g_mockCSotaStrategyStopUpdateSession = nullptr;

CREATE_MOCK_INSTANCE(Mock_CSotaStrategyBase, g_mockCSotaStrategyBase);
CREATE_MOCK_INSTANCE(Mock_CSotaStrategyPrepareUpdate, g_mockCSotaStrategyPrepareUpdate);
CREATE_MOCK_INSTANCE(Mock_CSotaStrategyPrepareRollback, g_mockCSotaStrategyPrepareRollback);
CREATE_MOCK_INSTANCE(Mock_CSotaStrategyVerifyUpdate, g_mockCSotaStrategyVerifyUpdate);
CREATE_MOCK_INSTANCE(Mock_CSotaStrategyResetMachine, g_mockCSotaStrategyResetMachine);
CREATE_MOCK_INSTANCE(Mock_CSotaStrategyStopUpdateSession, g_mockCSotaStrategyStopUpdateSession);

CSotaStrategyBase::CSotaStrategyBase(eh::CIEventHandler&          f_eh,
                                     ecucfg::CIConfigManager&     f_ecucfg,
                                     CStateMachineManagerProject& f_smm)
    : m_eh(f_eh)
    , m_ecucfg(f_ecucfg)
    , m_smm(f_smm)
{
}

///// PrepareUpdate

bool CSotaStrategyPrepareUpdate::start(const Vector<String>& f_fgs)
{
    return g_mockCSotaStrategyPrepareUpdate->start(f_fgs);
}

bool CSotaStrategyPrepareUpdate::handleEvent(uint64_t f_event, const String& f_data)
{
    return g_mockCSotaStrategyPrepareUpdate->handleEvent(f_event, f_data);
}

///// PrepareRollback

bool CSotaStrategyPrepareRollback::start(const Vector<String>& f_fgs)
{
    return g_mockCSotaStrategyPrepareRollback->start(f_fgs);
}

bool CSotaStrategyPrepareRollback::handleEvent(uint64_t f_event, const String& f_data)
{
    return g_mockCSotaStrategyPrepareRollback->handleEvent(f_event, f_data);
}


///// VerifyUpdate

bool CSotaStrategyVerifyUpdate::start(const Vector<String>& f_fgs)
{
    return g_mockCSotaStrategyVerifyUpdate->start(f_fgs);
}

bool CSotaStrategyVerifyUpdate::handleEvent(uint64_t f_event, const String& f_data)
{
    return g_mockCSotaStrategyVerifyUpdate->handleEvent(f_event, f_data);
}


///// ResetMachine

bool CSotaStrategyResetMachine::start(const Vector<String>& f_fgs)
{
    return g_mockCSotaStrategyResetMachine->start(f_fgs);
}

bool CSotaStrategyResetMachine::handleEvent(uint64_t f_event, const String& f_data)
{
    return g_mockCSotaStrategyResetMachine->handleEvent(f_event, f_data);
}


///// StopUpdateSession

bool CSotaStrategyStopUpdateSession::start(const Vector<String>& f_fgs)
{
    return g_mockCSotaStrategyStopUpdateSession->start(f_fgs);
}

bool CSotaStrategyStopUpdateSession::handleEvent(uint64_t f_event, const String& f_data)
{
    return g_mockCSotaStrategyStopUpdateSession->handleEvent(f_event, f_data);
}


///// CSotaStrategyBase

bool CSotaStrategyBase::isStateMachineInAffectedList(const String& f_stateMachine) const
{
    return g_mockCSotaStrategyBase->isStateMachineInAffectedList(f_stateMachine);
}

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_SOTASTRATEGIES_HPP_INCLUDED
