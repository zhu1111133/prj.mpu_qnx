//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMSTATEMACHINE_H_INCLUDED
#define NMSTATEMACHINE_H_INCLUDED

#include <NmMessage.h>

namespace nm
{

///@brief state type definition for NM StateMachine
enum class ENmStateType : std::uint32_t
{
    noCom,
    fullCom,
};

///@brief common interface of Vlan / PN state machine
class CNmStateMachine
{
public:
    virtual ~CNmStateMachine() = default;
    // rule of five
    CNmStateMachine()                                  = default;
    CNmStateMachine(const CNmStateMachine&)            = delete;
    CNmStateMachine(CNmStateMachine&&)                 = delete;
    CNmStateMachine& operator=(const CNmStateMachine&) = delete;
    CNmStateMachine& operator=(CNmStateMachine&&)      = delete;

    /// initialize StateMachine
    virtual void initialize() = 0;

    /// terminate StateMachine
    virtual void terminate() = 0;

    /// Gets the value of current network state of this StateMachine.
    /// @return network state
    virtual ENmStateType getCurrentState() = 0;

    /// Sets the value of requested network state of this StateMachine.
    /// @return network state
    virtual void setRequestedState(ENmStateType f_requestedState) = 0;

    /// Update state machine
    /// @param f_requestedState requestedstate
    /// @return network state after updated
    virtual ENmStateType updateState() = 0;

    /// NM message receive handler
    /// @param f_message received NM message
    virtual void onNmMessageReceived(const CNmMessageData& f_message) = 0;

    /// NM message sent handler
    /// @param f_message sent NM message
    virtual void onNmMessageSent(const CNmMessageData& f_message) = 0;

    /// Gets the value of local node identifiers
    /// @param f_identifiers container for local node identifiers
    virtual void getLocalNodeIdentifier(ara::core::Vector<uint8_t>& f_identifiers) = 0;

    /// add NM message received handler
    /// @param f_handler function object of handler
    /* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    virtual void addNmMessageReceivedHandler(const std::function<void(const CNmMessageData&)>& f_handler) = 0;

    /// remove all NM message received handler
    virtual void removeNmMessageReceivedHandler() = 0;
};

} // namespace nm

#endif