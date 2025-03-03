//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMNETWORKHANDLESTATEPROVIDER_H_INCLUDED
#define NMNETWORKHANDLESTATEPROVIDER_H_INCLUDED

#include <LogManager.h>
#include <NmStateMachine.h>
#include <ara/core/vector.h>
#include <ara/nm/networkstate_skeleton.h>
#include <functional> // needed for std::function
#include <memory>

namespace nm
{

/// @brief: Provide state of NetworkHandle
class CNmNetworkHandleStateProvider
{
public:
    explicit CNmNetworkHandleStateProvider(const ara::core::Vector<std::shared_ptr<CNmStateMachine>>& stateMachineList);
    ~CNmNetworkHandleStateProvider();
    // rule of five
    CNmNetworkHandleStateProvider()                                                = delete;
    CNmNetworkHandleStateProvider(const CNmNetworkHandleStateProvider&)            = delete;
    CNmNetworkHandleStateProvider(CNmNetworkHandleStateProvider&&)                 = delete;
    CNmNetworkHandleStateProvider& operator=(const CNmNetworkHandleStateProvider&) = delete;
    CNmNetworkHandleStateProvider& operator=(CNmNetworkHandleStateProvider&&)      = delete;

    /// initialize this instance
    void initialize();

    /// terminate this instance
    void terminate();

    /// Gets the value of current network state of this NetworkHandle.
    /// @return network state
    NetworkStateType getCurrentState() const;

    /// Gets the value of requested network state of this NetworkHandle.
    /// @return network state
    NetworkStateType getRequestedState() const;

    /// Sets the value of requested network state of this NetworkHandle.
    /// @param f_requestedState new requestedstate
    void setRequestedState(NetworkStateType f_requestedState);

    /// Update state machine associated with this NetworkHandle
    /// @return network state after updated
    NetworkStateType updateState();

    /// Gets the value of local node identifiers
    /// @param f_identifiers container for local node identifiers
    void getLocalNodeIdentifier(ara::core::Vector<uint8_t>& f_identifiers);

    /// Register a current state update callback function
    /// @param f_requestedState new requestedstate
    /* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    void registerCurrentStateUpdateCallback(const std::function<void(NetworkStateType)>& f_callback);

    /// Unregister a current state update callback function
    /// @param f_requestedState new requestedstate
    void unregisterCurrentStateUpdateCallback();

    /// Register a NM message receive callback function
    /// @param f_callback function object of callback
    /* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    void registerNmMessageReceivedCallback(const std::function<void(const CNmMessageData&)>& f_callback);

    /// Unregister a NM message receive  callback function
    void unregisterNmMessageReceivedCallback();

private:
    /// NM message receive handler
    /// @param f_message received NM message
    void onNmMessageReceived(const CNmMessageData& f_message) const;

private:
    ara::core::Vector<std::shared_ptr<CNmStateMachine>> m_stateMachineList;
    NetworkStateType m_currentState;
    NetworkStateType m_requestedState;
    /* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    std::function<void(NetworkStateType)> m_currentStateUpdateCallback;
    /* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    std::function<void(const CNmMessageData&)> m_nmMessageReceivedCallback;
};

} // namespace nm

#endif