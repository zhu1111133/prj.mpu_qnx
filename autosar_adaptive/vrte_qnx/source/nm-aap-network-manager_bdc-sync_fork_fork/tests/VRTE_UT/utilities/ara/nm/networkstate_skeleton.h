#ifndef SERVICE_NETWORKSTATE_SKELETON_H_INCLUDED
#define SERVICE_NETWORKSTATE_SKELETON_H_INCLUDED

#include "gmock/gmock.h"
#include <ara/nm/NetworkCurrentState.h>
#include <ara/nm/NetworkRequestedState.h>
#include <ara/com/types.h>
#include <ara/com/com_error_domain.h>

namespace ara
{

namespace nm
{
namespace skeleton
{
class NetworkStateSkeleton
{
public:
    explicit NetworkStateSkeleton(const ara::com::InstanceIdentifier&)
        : /*fields*/
          NetworkCurrentState(),
          NetworkRequestedState()
    {
    }
    virtual ~NetworkStateSkeleton(){}

    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    MOCK_METHOD0(StopOfferService, void());
    ara::com::NetworkCurrentState NetworkCurrentState;
    ara::com::NetworkRequestedState NetworkRequestedState;
};

} // namespace skeleton
} // namespace nm
} // namespace ara

#endif // SERVICE_NETWORKSTATE_SKELETON_H_INCLUDED
