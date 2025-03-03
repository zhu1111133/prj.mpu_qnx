//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMSKELETONIMP_H_INCLUDED
#define NMSKELETONIMP_H_INCLUDED

#include <LogManager.h>
#include <NmNetworkHandleStateProvider.h>
#include <ara/nm/networkstate_skeleton.h>
#include <memory>

namespace nm
{
/// @brief result type definition for initialize
enum class ENmResultInit : uint8_t
{
    ok = 0x00U,                ///< Succeeded to initialize.
    errorRegisterHandler,      ///< Failed to register handler.
    errorCurrentStateUpdate,   ///< Failed to Update(NetworkCurrentState).
    errorRequestedStateUpdate, ///< Failed to Update(NetworkRequestedState).
    errorOfferService,         ///< Failed to OfferService.
    none,                      ///< Before initialize.
};

/// @brief: Handles ara::com communication.
class CNmSkeletonImp : public ara::nm::skeleton::NetworkStateSkeleton
{
public:
    /* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    explicit CNmSkeletonImp(const ara::com::InstanceIdentifier& f_instance,
                            std::shared_ptr<CNmNetworkHandleStateProvider> f_networkHandleState)
        : NetworkStateSkeleton(f_instance), m_networkHandleState(f_networkHandleState)
    {
    }
    ~CNmSkeletonImp() override
    {
    }
    // rule of five
    CNmSkeletonImp()                                 = delete;
    CNmSkeletonImp(const CNmSkeletonImp&)            = delete;
    CNmSkeletonImp(CNmSkeletonImp&&)                 = delete;
    CNmSkeletonImp& operator=(const CNmSkeletonImp&) = delete;
    CNmSkeletonImp& operator=(CNmSkeletonImp&&)      = delete;

    /// Initialize skeleton (register com handler and execute OfferService and so on)
    /// @return initialization result
    ENmResultInit initialize();

    /// Terminate skeleton (execute StopOfferService and so on)
    void terminate();

    /// Update state machine associated with this skeleton.
    void updateState() const;

    /// Gets the value of CurrentStateHandler.
    /// @return network state
    ara::core::Future<NetworkStateType> getCurrentStateHandler(void) const;

    /// Sets the value of RequestedStateHandler.
    /// @param f_newState new requestedstate
    /// @return network state
    ara::core::Future<NetworkStateType> setRequestedStateHandler(const NetworkStateType f_newState) const;

    /// Gets the value of RequestedStateHandler.
    /// @return network state
    ara::core::Future<NetworkStateType> getRequestedStateHandler(void) const;

private:
    std::shared_ptr<CNmNetworkHandleStateProvider> m_networkHandleState;
    ENmResultInit m_resultInit{ENmResultInit::none};
};
} // namespace nm

#endif
