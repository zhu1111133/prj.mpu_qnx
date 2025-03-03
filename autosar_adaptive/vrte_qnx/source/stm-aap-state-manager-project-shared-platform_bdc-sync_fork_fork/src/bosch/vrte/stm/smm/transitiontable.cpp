//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/smm/transitiontable.cpp
/// @brief     Transition table source file
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT SMM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/smm/transitiontable.hpp"
// eh
#include "bosch/vrte/stm/eh/ieventhandler.hpp"

#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace smm
{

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
    // There is no trigger during initialization of the Controller, set result to true.
    if (f_trigger == ecucfg::INIT || f_trigger == ecucfg::CONTINUEUPDATE)
    {
        return true;
    }

    bool result{false};
    bool triggerFound{false};
    // Check inside the lookuptable to verify if the trigger exists
    for (auto transition : m_lookUpTable)
    {
        if (transition.m_stmTriggerEventName == f_trigger)
        {
            triggerFound = true;
            if (transition.m_assumedCurrentState == f_currentState)
            {
                result      = true;
                f_nextState = transition.m_nextState;
                LOG_DEBUG() << "Next state is set to: " << f_nextState;
                break;
            }
        }
    }
    // NM messages are cyclically broadcasted, this check prevents cyclically broadcasting these event errors to SMS
    // plugin
    if (!isNetworkTrigger(f_trigger))
    {
        if (false == triggerFound)
        {
            LOG_WARN() << "Trigger " << quote(f_trigger) << " is not configured in the lookup table of "
                       << quote(m_stateMachineName) << "!";
            m_eh.acceptEvent(EV_EH_SET_SM_STATE_INVALID_VALUE,
                             m_stateMachineName + FUNCTION_GROUP_STATE_ADD_DELIMITER + f_trigger);
        }
        else if (false == result)
        {
            LOG_WARN() << quote(f_currentState) << " is not the expected current state for trigger " << quote(f_trigger)
                       << " of " << quote(m_stateMachineName) << "!";
            m_eh.acceptEvent(EV_EH_SET_SM_STATE_TRANSITION_NOT_ALLOWED,
                             m_stateMachineName + FUNCTION_GROUP_STATE_ADD_DELIMITER + f_trigger);
        }
    }

    return result;
}

Vector<String> CTransitionTable::getActionItemList(const ecucfg::CIConfigManager& f_ecucfg, const String& f_state) const
{
    Vector<String> result{};
    const String   valueToSearch{m_stateMachineName + ecucfg::ACTION_ITEM_STATE_DELIMITER + f_state};

    for (const auto& actionItem : f_ecucfg.getStateMachineActionItemList())
    {
        if (valueToSearch == actionItem.m_affectedState)
        {
            result = actionItem.m_modeDeclarationGroupReferences;
            break;
        }
    }

    return result;
}

std::chrono::milliseconds CTransitionTable::getActionItemListTimeout(const ecucfg::CIConfigManager& f_ecucfg,
                                                                     const String&                  f_state) const
{
    const String valueToSearch{m_stateMachineName + ecucfg::ACTION_ITEM_STATE_DELIMITER + f_state};

    for (const auto& actionItem : f_ecucfg.getStateMachineActionItemList())
    {
        if (valueToSearch == actionItem.m_affectedState)
        {
            uint32_t durationInt{};
            if (actionItem.m_currentActionListTimeout == "0" ||
                !ToUint32(actionItem.m_currentActionListTimeout, durationInt))
            {
                return f_ecucfg.getDuration(ecucfg::ACTION_LIST_TIMEOUT_PARAMETER_NAME,
                                            ecucfg::ACTION_LIST_TIMEOUT_DURATION_DEFAULT_VALUE);
            }
            else
            {
                return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::seconds(durationInt));
            }
        }
    }

    return f_ecucfg.getDuration(ecucfg::ACTION_LIST_TIMEOUT_PARAMETER_NAME,
                                ecucfg::ACTION_LIST_TIMEOUT_DURATION_DEFAULT_VALUE);
}

Set<String> CTransitionTable::getFGListFromActionItems(const ecucfg::CIConfigManager& f_ecucfg)
{
    Set<String> resultSet{};
    for (const auto& actionItem : f_ecucfg.getStateMachineActionItemList())
    {
        auto dataParts{SplitString(actionItem.m_affectedState, ecucfg::ACTION_ITEM_STATE_DELIMITER)};
        auto affectedStateMachine{dataParts[0U]};
        if (affectedStateMachine == m_stateMachineName)
        {
            LOG_DEBUG() << "Getting function groups for state machine " << affectedStateMachine;
            for (const auto& modeDeclaration : actionItem.m_modeDeclarationGroupReferences)
            {
                auto modeDeclarationParts{SplitString(modeDeclaration, ecucfg::ACTION_ITEM_STATE_DELIMITER)};
                auto fgName{modeDeclarationParts[0U]};
                if (modeDeclarationParts.size() != SPLIT_STRING_EXPECTED_VALUE)
                {
                    continue;
                }
                if (modeDeclarationParts[1U] == ecucfg::START || modeDeclarationParts[1U] == ecucfg::STOP)
                {
                    continue;
                }
                auto searchFG{resultSet.find(fgName)};
                if (searchFG == resultSet.end())
                {
                    resultSet.insert(fgName);
                }
                else
                {
                    LOG_DEBUG() << "Function group already in mapping";
                }
            }
        }
    }
    return resultSet;
}

bool CTransitionTable::getErrorNextState(const String& f_trigger, String& f_nextState) const
{
    String nextStateForANY{};

    for (auto transition : m_lookUpTable)
    {
        if (transition.m_stmTriggerEventName == f_trigger)
        {
            f_nextState = transition.m_nextState;
            LOG_DEBUG() << "Next state is set to: " << f_nextState << " due to error.";
            return true;
        }

        if (transition.m_stmTriggerEventName == ecucfg::ANY)
        {
            nextStateForANY = transition.m_nextState;
        }
    }
    // It means that the error code is not found in the configuration. We proceed with ANY

    f_nextState = nextStateForANY;
    LOG_DEBUG() << "Next state is set to: " << f_nextState << " due to ANY case error.";

    return true;  // The configuration needs to have ANY [SWS_SM_CONSTR_00014] hence there will always be a next state
}

bool CTransitionTable::isNetworkTrigger(const String& f_trigger)
{
    auto triggerData{SplitString(f_trigger, ecucfg::ACTION_ITEM_STATE_DELIMITER)};
    if (triggerData.size() != SPLIT_STRING_EXPECTED_VALUE)
    {
        return false;
    }
    else
    {
        return true;
    }
}

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
