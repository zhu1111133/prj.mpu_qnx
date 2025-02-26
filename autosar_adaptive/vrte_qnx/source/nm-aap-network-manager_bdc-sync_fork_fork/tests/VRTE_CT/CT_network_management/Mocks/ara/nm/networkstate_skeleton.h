#ifndef SERVICE_NETWORKSTATE_SKELETON_H_INCLUDED
#define SERVICE_NETWORKSTATE_SKELETON_H_INCLUDED

#include "gmock/gmock.h"
#include <ara/nm/NetworkCurrentState.h>
#include <ara/nm/NetworkRequestedState.h>
#include <ara/com/types.h>

namespace ara
{

namespace nm
{
namespace skeleton
{
class NetworkStateSkeleton
{
public:
    explicit NetworkStateSkeleton(const ara::com::InstanceIdentifier& f_instance)
        : /*fields*/
          NetworkCurrentState(f_instance),
          NetworkRequestedState(f_instance)
    {
    }
    virtual ~NetworkStateSkeleton(){}

    ara::core::Result<void> OfferService(){
        ara::core::Result<void> ret;
        ret = ara::core::Result<void>::FromValue();
        return ret;
    }
    void StopOfferService(){}
    //MOCK_METHOD0(OfferService, void());
    //MOCK_METHOD0(StopOfferService, void());
    ara::com::NetworkCurrentState NetworkCurrentState;
    ara::com::NetworkRequestedState NetworkRequestedState;
};

} // namespace skeleton
} // namespace nm
} // namespace ara

#endif // SERVICE_NETWORKSTATE_SKELETON_H_INCLUDED
