/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#define Server ServerOrig

#define private public
#define protected public
#include "Server.cpp"
#undef private
#undef protected

#undef Server

#include "gmock/gmock.h"

namespace com
{
namespace sd
{
inline namespace mockin
{
class Server : public ::com::sd::ServerOrig
{
    using BaseClass = ::com::sd::ServerOrig;

public:
    using BaseClass::BaseClass;

    // MOCK_METHOD2(getAvailableInstanceIds, InstanceIdContainer(ServiceId, const InstanceIdContainer&));

    MOCK_METHOD3(handleStartOffer, void(const ServiceInfo&, ServiceId, InstanceId));

    MOCK_METHOD3(handleStopOffer, void(const ServiceInfo&, ServiceId, InstanceId));

    MOCK_METHOD3(sendFindServiceReply, void(pipc::pimp::Socket&, ServiceId, const InstanceIdContainer&));

    MOCK_METHOD3(handleFindServiceNotifications, void(const ServiceInfo&, ServiceId, InstanceId));

    MOCK_METHOD3(sendStartFindServiceReply, void(pipc::pimp::Socket&, ServiceId, InstanceIdContainer&));
};

} // namespace mockin
} // namespace sd
} // namespace com
