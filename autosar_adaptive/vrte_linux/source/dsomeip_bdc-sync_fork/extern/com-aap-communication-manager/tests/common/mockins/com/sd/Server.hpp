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

    MOCK_METHOD2(handleRegistration, void(VersionedServiceId, VersionedInstanceId));

    MOCK_METHOD3(handleStartOffer, void(const ServiceInfo&, VersionedServiceId, VersionedInstanceId));

    MOCK_METHOD3(handleStopOffer, void(const ServiceInfo&, VersionedServiceId, VersionedInstanceId));

    MOCK_METHOD3(sendFindServiceReply,
                 void(pipc::network::Socket&, VersionedServiceId, const RequiredVersionedInstanceIdContainer&));

    MOCK_METHOD3(handleFindServiceNotifications, void(const ServiceInfo&, VersionedServiceId, InstanceId));

    MOCK_METHOD3(sendStartFindServiceReply,
                 void(pipc::network::Socket&, VersionedServiceId, RequiredVersionedInstanceIdContainer&));
};

} // namespace mockin
} // namespace sd
} // namespace com
