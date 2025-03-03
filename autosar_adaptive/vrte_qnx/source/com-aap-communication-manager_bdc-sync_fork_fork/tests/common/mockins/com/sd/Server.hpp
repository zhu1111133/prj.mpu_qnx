//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
class Server : public ::testing::NiceMock<::com::sd::ServerOrig>
{
    using BaseClass = ::testing::NiceMock<::com::sd::ServerOrig>;

public:
    using BaseClass::BaseClass;

    MOCK_METHOD2(handleRegistration, void(VersionedServiceId, VersionedInstanceId));

    MOCK_METHOD3(handleStartOffer, void(const ServiceInfo&, VersionedServiceId, VersionedInstanceId));

    MOCK_METHOD3(handleStopOffer, void(const ServiceInfo&, VersionedServiceId, VersionedInstanceId));

    MOCK_METHOD3(sendFindServiceReply,
                 void(pipc::network::Socket&, VersionedServiceId, ServerOrig::PendingRequestInstances::Iterator));

    MOCK_METHOD3(handleFindServiceNotifications, void(const ServiceInfo&, VersionedServiceId, InstanceId));

    MOCK_METHOD3(sendStartFindServiceReply,
                 void(pipc::network::Socket&, VersionedServiceId, ServerOrig::PendingRequestInstances::Iterator));

    MOCK_METHOD1(onSocketOffline, void(pipc::network::Socket&));
    MOCK_METHOD(void, doRegistration, (), ());
    MOCK_METHOD(void, doUnregistration, (), ());
};

} // namespace mockin
} // namespace sd
} // namespace com
