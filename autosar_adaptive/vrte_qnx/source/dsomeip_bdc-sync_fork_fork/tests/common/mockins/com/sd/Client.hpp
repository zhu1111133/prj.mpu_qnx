/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SD_CLIENT_HPP
#define COM_SD_CLIENT_HPP

#include "com/Types.hpp"
#include "pipc/rte/IRuntime.hpp"
#include "sd/Service.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace sd
{
inline namespace mockin
{
class Client
{
public:
    
    template<typename T0>
    Client(T0&&, pipc::pimp::Socket& socket, pipc::transport::Port port)
        : socket_(&socket), port_(port), runtime_(*reinterpret_cast<pipc::rte::IRuntime*>(0))
    {
        EXPECT_CALL(*this, doRegistration).Times(testing::AnyNumber());
    }

    template<typename T0>
    Client(T0&&, const NetworkBindingEnum&, const pipc::transport::Port port, pipc::rte::IRuntime& runtime)
        : socket_(), port_(port), runtime_(runtime)
    {
        EXPECT_CALL(*this, doRegistration).Times(testing::AnyNumber());
    }

    MOCK_METHOD0(doRegistration, void());

    MOCK_METHOD0(doUnregistration, void());

    MOCK_METHOD2(registerSkeleton, Result<void>(ServiceId, const InstanceIdentifier&));

    MOCK_METHOD2(unregisterSkeleton, void(ServiceId, const InstanceIdentifier&));

    MOCK_METHOD2(registerProxy, Result<void>(ServiceId, const InstanceIdentifier&));

    MOCK_METHOD2(offerService, void(ServiceId, const InstanceIdentifier&));

    MOCK_METHOD2(stopOfferService, void(ServiceId, const InstanceIdentifier&));

    MOCK_METHOD2(findService, Result<ServiceHandleContainer>(ServiceId, const InstanceIdentifierContainer&));

    MOCK_METHOD3(startFindService,
                 Result<FindServiceHandle>(const FindServiceHandler&, ServiceId, const InstanceIdentifierContainer&));

    MOCK_METHOD1(stopFindService, void(FindServiceHandle));

    /** @brief Members required for testing of inherited classes. */
    pipc::pimp::Socket* socket_;
    pipc::transport::Port port_;
    pipc::rte::IRuntime& runtime_;
    std::mutex transactionMutex_;
};

} // namespace mockin
} // namespace sd
} // namespace com

#endif // COM_SD_CLIENT_HPP
