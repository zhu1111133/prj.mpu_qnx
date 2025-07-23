/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SD_CLIENT_HPP
#define COM_SD_CLIENT_HPP

#include "com/Types.hpp"
#include "config/Service.hpp"
#include "mocks/pipc/utils/Mock_Semaphore.hpp"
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
    Client(T0&&, pipc::network::Socket& socket, pipc::transport::Port port)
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

    MOCK_METHOD2(registerSkeleton, Result<void>(const config::VersionedServiceId&, const config::VersionedInstanceId&));

    MOCK_METHOD2(unregisterSkeleton, void(const config::VersionedServiceId&, const config::VersionedInstanceId&));

    MOCK_METHOD2(registerProxy, Result<void>(const config::VersionedServiceId&, const config::VersionedInstanceId&));

    MOCK_METHOD2(offerService, void(const config::VersionedServiceId&, const config::VersionedInstanceId&));

    MOCK_METHOD2(stopOfferService, void(const config::VersionedServiceId&, const config::VersionedInstanceId&));

    MOCK_METHOD2(findService,
                 Result<ServiceHandleContainer>(const config::VersionedServiceId&,
                                                const RequiredVersionedInstanceIdContainer&));

    MOCK_METHOD3(startFindService,
                 Result<FindServiceHandle>(const FindServiceHandler&,
                                           config::VersionedServiceId,
                                           const RequiredVersionedInstanceIdContainer&));

    MOCK_METHOD1(stopFindService, void(FindServiceHandle));

    MOCK_METHOD0(sdSync, void());

    /** @brief Members required for testing of inherited classes. */
    pipc::network::Socket* socket_;
    pipc::transport::Port port_;
    pipc::rte::IRuntime& runtime_;
    std::mutex transactionMutex_;
    pipc::utils::mock::Mock_Semaphore replyReceivedSignal_;
};

} // namespace mockin
} // namespace sd
} // namespace com

#endif // COM_SD_CLIENT_HPP
