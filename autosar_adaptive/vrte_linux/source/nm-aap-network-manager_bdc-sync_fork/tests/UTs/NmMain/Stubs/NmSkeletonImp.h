#ifndef NMSKELETONIMP_H_INCLUDED
#define NMSKELETONIMP_H_INCLUDED

#include "NmNetworkHandleStateProvider.h"
#include "ara/nm/networkstate_skeleton.h"
#include <ara/com/types.h>
#include <memory>

namespace nm
{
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

    MOCK_METHOD0(initialize, void());
    MOCK_METHOD0(terminate, void());
    MOCK_METHOD0(updateState, void());
    MOCK_METHOD0(getCurrentStateHandler, ara::core::Future<NetworkStateType>());
    MOCK_METHOD1(setRequestedStateHandler, ara::core::Future<NetworkStateType>(const NetworkStateType&));
    MOCK_METHOD0(getRequestedStateHandler, ara::core::Future<NetworkStateType>());
};
} // namespace nm

#endif
