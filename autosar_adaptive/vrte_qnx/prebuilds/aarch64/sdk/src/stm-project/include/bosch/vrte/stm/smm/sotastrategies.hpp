//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/smm/sotastrategies.hpp
/// @brief     SOTA strategy classes header
/// @copyright Robert Bosch GmbH 2023-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SMM_SOTASTRATEGIES_HPP_INCLUDED
#define BOSCH_VRTE_STM_SMM_SOTASTRATEGIES_HPP_INCLUDED

#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"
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
class CIEventHandler;
}  // namespace eh

namespace ecucfg
{
class CIConfigManager;
}  // namespace ecucfg

namespace smm
{

class CStateMachineManagerProject;

/// @brief Base class for the strategies of the SOTA steps in SMM.
///
/// The SOTA steps follow the strategy-pattern. For every SOTA step event the SMM receives,
/// it selects the corresponding SotaStrategy class to navigate through all stages of the step.
class CSotaStrategyBase
{
public:
    /// @brief Constructor
    /// @param f_eh             EventHandler
    /// @param f_ecucfg         Configuration
    /// @param f_smm            State Machine Manager
    CSotaStrategyBase(eh::CIEventHandler& f_eh, ecucfg::CIConfigManager& f_ecucfg, CStateMachineManagerProject& f_smm);

    /// @brief Destructor
    virtual ~CSotaStrategyBase() = default;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CSotaStrategyBase);

    /// @brief Start handling the SOTA step.
    /// @param f_fgs        List of function groups for this step
    /// @return             true, if the handling can continue
    ///                     false, if this failed already and the SOTA step stopped
    virtual bool start(const Vector<String>& f_fgs) = 0;

    /// @brief Handle events for this SOTA step
    /// @param f_event      event id
    /// @param f_data       event data
    /// @return             true, if the SOTA step finished and can be closed.
    ///                     false, if it expects to receive/handle more events still.
    virtual bool handleEvent(uint64_t f_event, const String& f_data) = 0;

    /// @brief Checks that state machine is in the affected list of the update session.
    /// @param f_stateMachineName State machine name to be checked.
    /// @return true, if the state machine is in the affected list.
    bool isStateMachineInAffectedList(const String& f_stateMachineName) const;

protected:
    eh::CIEventHandler&          m_eh;
    ecucfg::CIConfigManager&     m_ecucfg;
    CStateMachineManagerProject& m_smm;

    /// List of state machine names that are affected in this SOTA step.
    Vector<String> m_stateMachines;

    /// State of the state machines in the current stage.
    /// (e.g. during BlockAgentInterfaces the boolean indicates whether SMS responded success for this agents interface
    /// yet.)
    Vector<bool> m_stateMachineStageDone;

    /// @brief Stages a SOTA step can be in.
    enum class Stages : uint8_t
    {
        BlockControllerInterface = 0,
        BlockAgentInterfaces,
        StartAgentInterfaces,
        RequestPrepareUpdate,
        RequestPrepareRollback,
        RequestVerifyUpdate,
        RequestRestartState,
        RequestAfterUpdate,
        RequestFinalState,
        StopAgentInterfaces
    };
    Stages m_stage = Stages::BlockAgentInterfaces;

    /// @brief Set the state machine flag for the current stage to 'true'.
    ///
    /// Using the name of the state machine, this method will determine the correct index
    /// in m_stateMachineStageDone and flag it as 'done' ('true').
    ///
    /// @param f_stateMachineName       Name of the state machine
    /// @return                         true, if the flag was updated
    ///                                 false, if the given state machine name was not part of m_stateMachines.
    ///                                 (Not necessarily an error, since we receive events for other agents as well
    ///                                 during SOTA)
    bool setStateMachineDone(const String& f_stateMachineName);

    /// @brief Check if all state machine flags are set to 'true' for this stage (e.g. BlockAgentInterfaces).
    /// @return                         true if all state machines finished this step.
    bool areAllStateMachinesDone() const;

    /// @brief Clear all state machine flags.
    void clearAllStateMachinesDone();

    /// @brief Send an event to the SMS in order to block the Controller interface.
    void blockControllerInterface();

    /// @brief Send an event to the SMS for every state machine affected by this step in order to block its interface.
    void blockAgentInterfaces();

    /// @brief Request all state machines affected by this step to go into "FinalState".
    void requestFinalState();

    /// @brief Send an event to the SMS for every state machine affected by this step in order to start its interface.
    void startAgentInterfaces();

    /// @brief Send an event to the SMS for every state machine affected by this step in order to stop its interface.
    void stopAgentInterfaces();

    /// @brief Handle events for while this step is in BlockAgentInterfaces stage.
    /// @param f_stateMachineName       event data
    /// @return                         @see CSotaStrategyBase::handleEvent
    bool handleEventUpdateSessionActiveOk(const String& f_stateMachineName);

    /// @brief Handle events for while this step is in RequestPrepareUpdate or RequestFinalState stage.
    /// @param f_data                   event data
    /// @return                         @see CSotaStrategyBase::handleEvent
    bool handleEventSetAgentStateSuccess(const String& f_data);

    /// @brief Handle events for while this step is in RequestPrepareUpdate or RequestFinalState stage.
    /// @param f_data                   event data
    /// @return                         @see CSotaStrategyBase::handleEvent
    bool handleEventSetAgentStateFailed(const String& f_data);

    /// @brief Handle events for while this step is in StopAgentInterfaces stage.
    /// @param f_data                   event data
    /// @return                         @see CSotaStrategyBase::handleEvent
    bool handleEventSetSmServiceInstanceSuccess(const String& f_data);
};

/// @brief SOTA strategy for PrepareUpdate()
class CSotaStrategyPrepareUpdate : public CSotaStrategyBase
{
public:
    using CSotaStrategyBase::CSotaStrategyBase;

    /// @see CSotaStrategyBase::start()
    bool start(const Vector<String>& f_fgs) override;

    /// @see CSotaStrategyBase::handleEvent()
    bool handleEvent(uint64_t f_event, const String& f_data) override;

private:
    /// @brief Request all state machines affected by this step to go into "PrepareUpdate" state.
    void requestPrepareUpdate();
};

/// @brief SOTA strategy for PrepareRollback()
class CSotaStrategyPrepareRollback : public CSotaStrategyBase
{
public:
    using CSotaStrategyBase::CSotaStrategyBase;

    /// @see CSotaStrategyBase::start()
    bool start(const Vector<String>& f_fgs) override;

    /// @see CSotaStrategyBase::handleEvent()
    bool handleEvent(uint64_t f_event, const String& f_data) override;

private:
    /// @brief Request all state machines affected by this step to go into "PrepareRollback" state.
    void requestPrepareRollback();
};

/// @brief SOTA strategy for VerifyUpdate()
class CSotaStrategyVerifyUpdate : public CSotaStrategyBase
{
public:
    using CSotaStrategyBase::CSotaStrategyBase;

    /// @see CSotaStrategyBase::start()
    bool start(const Vector<String>& f_fgs) override;

    /// @see CSotaStrategyBase::handleEvent()
    bool handleEvent(uint64_t f_event, const String& f_data) override;

private:
    /// @brief Request all state machines affected by this step to go into "PrepareRollback" state.
    void requestVerifyUpdate();
};

/// @brief SOTA strategy for ResetMachine()
class CSotaStrategyResetMachine : public CSotaStrategyBase
{
public:
    using CSotaStrategyBase::CSotaStrategyBase;

    /// @see CSotaStrategyBase::start()
    bool start(const Vector<String>& f_fgs) override;

    /// @see CSotaStrategyBase::handleEvent()
    bool handleEvent(uint64_t f_event, const String& f_data) override;

private:
    /// @brief Request Controller StateMachine to go to "RestartState" state.
    void requestRestartState();
};

/// @brief SOTA strategy for StopUpdateSession()
class CSotaStrategyStopUpdateSession : public CSotaStrategyBase
{
public:
    using CSotaStrategyBase::CSotaStrategyBase;

    /// @see CSotaStrategyBase::start()
    bool start(const Vector<String>& f_fgs) override;

    /// @see CSotaStrategyBase::handleEvent()
    bool handleEvent(uint64_t f_event, const String& f_data) override;

private:
    /// @brief Request Controller StateMachine to go to "AfterUpdate" state.
    void requestAfterUpdate();
};

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SMM_SOTASTRATEGIES_HPP_INCLUDED
