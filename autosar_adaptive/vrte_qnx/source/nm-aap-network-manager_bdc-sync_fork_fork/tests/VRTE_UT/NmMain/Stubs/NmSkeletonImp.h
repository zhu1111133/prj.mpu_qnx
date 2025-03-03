#ifndef NMSKELETONIMP_H_INCLUDED
#define NMSKELETONIMP_H_INCLUDED

#include "NmNetworkHandleStateProvider.h"
#include "ara/nm/networkstate_skeleton.h"
#include <ara/com/types.h>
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
    explicit CNmSkeletonImp(const ara::com::InstanceIdentifier& f_instance, std::shared_ptr<CNmNetworkHandleStateProvider>)
        : NetworkStateSkeleton(f_instance)
    {
    }
    ~CNmSkeletonImp()
    {
    }

    ENmResultInit initialize() { return initFlg ? ENmResultInit::ok : ENmResultInit::errorRegisterHandler; };
    MOCK_METHOD0(terminate, void());
    MOCK_METHOD0(updateState, void());
    MOCK_METHOD0(getCurrentStateHandler, ara::core::Future<NetworkStateType>());
    MOCK_METHOD1(setRequestedStateHandler, ara::core::Future<NetworkStateType>(const NetworkStateType&));
    MOCK_METHOD0(getRequestedStateHandler, ara::core::Future<NetworkStateType>());
public:
    static bool initFlg;
};
} // namespace nm

#endif
