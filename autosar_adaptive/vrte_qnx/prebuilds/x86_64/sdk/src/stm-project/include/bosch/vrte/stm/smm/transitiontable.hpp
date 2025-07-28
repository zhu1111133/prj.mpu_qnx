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
/// @file      include/bosch/vrte/stm/smm/transitiontable.hpp
/// @brief     State Machine transition table header file
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SMM_TRANSITIONTABLE_HPP_INCLUDED
#define BOSCH_VRTE_STM_SMM_TRANSITIONTABLE_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"

#include <ara/core/string.h>
#include <ara/core/vector.h>

#include <cstdint>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
// Forward declaration of eh interface, header is in cpp
class CIEventHandler;
}  // namespace eh
namespace smm
{

/// @brief State machine transition table class
class CTransitionTable
{
public:
    /// @brief CTransitionTable constructor.
    ///
    /// @param f_eh               Event handler reference.
    /// @param f_stateMachineName State machine name
    /// @param f_lookUpTable      State machine lookup table
    CTransitionTable(eh::CIEventHandler&                          f_eh,
                     const String&                                f_stateMachineName,
                     Vector<ecucfg::TransitionRequestTableItems>& f_lookUpTable);

    /// @brief CTransitionTable destructor
    ~CTransitionTable() = default;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CTransitionTable);

    /// @brief Method which validates the trigger received
    ///
    /// @param f_currentState current state of the state machine
    /// @param f_trigger      trigger received
    /// @param f_nextState    the next state that we would like to transition to
    /// @return boolean flag telling us if the trigger is valid or not
    bool verifyTrigger(const String& f_currentState, const String& f_trigger, String& f_nextState) const;

    /// @brief Method which returns a vector of action items based on the state received
    ///
    /// @param f_ecucfg Reference to ConfigManager
    /// @param f_state  the state
    /// @return a vector of  action items
    Vector<String> getActionItemList(const ecucfg::CIConfigManager& f_ecucfg, const String& f_state) const;

    /// @brief Method which returns a set of Function Groups for the state machine.
    ///
    /// @param f_ecucfg Reference to ConfigManager.
    /// @return A set with the Function Groups of the state machine.
    Set<String> getFGListFromActionItems(const ecucfg::CIConfigManager& f_ecucfg);

    /// @brief Method which determines the next state for an error
    /// @param f_trigger   trigger received
    /// @param f_nextState the next state that we would like to transition to
    /// @return boolean flag telling us if the trigger is identified inside the lookup table and f_nexstState value
    /// is updated
    bool getErrorNextState(const String& f_trigger, String& f_nextState) const;

    std::chrono::milliseconds getActionItemListTimeout(const ecucfg::CIConfigManager& f_ecucfg,
                                                       const String&                  f_state) const;

protected:
    eh::CIEventHandler&                         m_eh;
    String                                      m_stateMachineName;
    Vector<ecucfg::TransitionRequestTableItems> m_lookUpTable = {};
    static constexpr size_t                     SPLIT_STRING_EXPECTED_VALUE{2U};

    /// @brief Method determines if the trigger was sent by a network state change or not
    /// @param f_trigger trigger received
    /// @return boolean flag
    static bool isNetworkTrigger(const String& f_trigger);
};

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SMM_TRANSITIONTABLE_HPP_INCLUDED
