// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/smm/mock_transitiontable.h
/// @brief     Mock implementation of CTransitionTable
/// @copyright DENSO Corporation 2018-2023
/// @author    PiNTeam
//
//=============================================================================

#ifndef MOCK_TRANSITIONTABLE_H_INCLUDED
#define MOCK_TRANSITIONTABLE_H_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/smm/transitiontable.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace smm
{

/// @brief: Mock implementation of CTransitionTable
class Mock_TransitionTable
{
public:
    MOCK_METHOD3(verifyTrigger, bool(const String&, const String&, String&));
    MOCK_METHOD2(getActionItemList, Vector<String>(const ecucfg::CIConfigManager&, const String&));
    MOCK_METHOD1(getFGListFromActionItems, Set<String>(const ecucfg::CIConfigManager&));
    MOCK_METHOD2(getErrorNextState, bool(const String&, String&));
    MOCK_METHOD2(getActionItemListTimeout, std::chrono::milliseconds(const ecucfg::CIConfigManager&, const String&));
};

Mock_TransitionTable* g_mockTransitionTable = nullptr;

CTransitionTable::CTransitionTable(eh::CIEventHandler&                          f_eh,
                                   const String&                                f_stateMachineName,
                                   Vector<ecucfg::TransitionRequestTableItems>& f_lookUpTable)
    : m_eh(f_eh)
    , m_stateMachineName(f_stateMachineName)
    , m_lookUpTable(f_lookUpTable)
{
}

bool CTransitionTable::verifyTrigger(const String& f_currentState, const String& f_trigger, String& f_nextState) const
{
    CHECK_THIS_POINTER
    return g_mockTransitionTable->verifyTrigger(f_currentState, f_trigger, f_nextState);
}

Vector<String> CTransitionTable::getActionItemList(const ecucfg::CIConfigManager& f_ecucfg, const String& f_state) const
{
    CHECK_THIS_POINTER
    return g_mockTransitionTable->getActionItemList(f_ecucfg, f_state);
}

Set<String> CTransitionTable::getFGListFromActionItems(const ecucfg::CIConfigManager& f_ecucfg)
{
    CHECK_THIS_POINTER
    return g_mockTransitionTable->getFGListFromActionItems(f_ecucfg);
}

bool CTransitionTable::getErrorNextState(const String& f_trigger, String& f_nextState) const
{
    CHECK_THIS_POINTER
    return g_mockTransitionTable->getErrorNextState(f_trigger, f_nextState);
}

std::chrono::milliseconds CTransitionTable::getActionItemListTimeout(const ecucfg::CIConfigManager& f_ecucfg, const String& f_state) const
{
    return g_mockTransitionTable->getActionItemListTimeout(f_ecucfg, f_state);
}

CREATE_MOCK_INSTANCE(Mock_TransitionTable, g_mockTransitionTable);

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_TRANSITIONTABLE_H_INCLUDED
