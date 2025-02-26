//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef STATE_H_INCLUDED
#define STATE_H_INCLUDED

namespace nm
{
enum class ENetworkMode : std::uint32_t
{
    busSleep = 0,
    prepareBusSleep,
    network,
    size
};

/// @brief: State Interface
class CState
{
public:
    /// initialize StateMachines
    virtual void initialize() = 0;

    /// terminate StateMachines
    virtual void terminate() = 0;

    /// Performs processing upon entry to new mode.
    /// @param f_networkRequested NetworkRequestedState status
    /// @return ENetworkMode mode
    virtual ENetworkMode onEntry(const bool) = 0;

    /// Performs processing upon re-entry to current mode.
    /// @param f_networkRequested NetworkRequestedState status
    /// @param f_messageAppears Message received status
    /// @return ENetworkMode mode
    virtual ENetworkMode process(const bool f_networkRequested, const bool f_messageAppears) = 0;

    /// Performs processing when sending message.
    virtual void onNmMessageSent() = 0;

    /// Performs processing when the Requested State of the related PN changes.
    /// @param f_requestedState Requested state of related PN
    virtual void onNmPnRequestedStateUpdate(const bool f_requestedState) = 0;

    CState()                         = default;
    virtual ~CState()                = default;
    CState& operator=(const CState&) = delete;
    CState& operator=(CState&&)      = delete;

protected:
    CState(const CState&) = default;
    CState(CState&&)      = default;
};
} // namespace nm

#endif
