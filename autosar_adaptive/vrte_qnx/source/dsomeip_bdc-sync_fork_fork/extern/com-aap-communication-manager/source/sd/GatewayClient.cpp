//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "sd/GatewayClient.hpp"

#include "com/ErrorHandler.hpp"
#include "utils/Logger.hpp"

#include <cstdint>

namespace com
{
namespace sd
{
using Logger = com::utils::Logger;

using namespace std::chrono_literals;

/**
 * @brief Public member functions.
 */

// Rationale for RULECHECKER_comment check_max_parameters below:
// - Parameters are unrelated, so one cannot use a meaningful parameter-object.
// - Parameters 'findServiceDispatcher', 'binding', 'port' and 'runtime' are needed by constructor of base class.
// - Parameter 'providerId' is not meant to be changed, so removing from constructor parameter list
//   and adding a setter is not a viable option.
// RULECHECKER_comment(1, 1, check_max_parameters, "Parameters needed at instantiation time. See rationale.", true)
GatewayClient::GatewayClient(FindServiceDispatcher& findServiceDispatcher,
                             NetworkBindingEnum binding,
                             const pipc::session::ProviderId& providerId,
                             pipc::transport::Port port,
                             pipc::rte::IRuntime& runtime)
    : BaseClass(findServiceDispatcher, binding, port, runtime),
      pipc::rte::IApp(),
      providerId_(providerId),
      connected_(false),
      used_(false)
{
}

void GatewayClient::doRegistration()
{
    BaseClass::doRegistration();
    auto ret{runtime_.registerUser(*this)};
    if (ret != pipc::ReturnCode::kOk)
    {
        ErrorHandler::CriticalError("Could not register user for ARA GW SD Server!");
    }
    used_ = true;
}

void GatewayClient::doUnregistration()
{
    if (connected_)
    {
        BaseClass::doUnregistration();
        runtime_.unregisterUser(*this);
    }
}

Result<void> GatewayClient::registerSkeleton(VersionedServiceId versionedServiceId,
                                             VersionedInstanceId versionedInstanceId)
{
    waitForConnection();
    return BaseClass::registerSkeleton(versionedServiceId, versionedInstanceId);
}

Result<void> GatewayClient::registerProxy(VersionedServiceId versionedServiceId, VersionedInstanceId versionedInstanceId)
{
    waitForConnection();
    return BaseClass::registerProxy(versionedServiceId, versionedInstanceId);
}

Result<ServiceHandleContainer> GatewayClient::findService(VersionedServiceId versionedServiceId,
                                                          const RequiredVersionedInstanceIdContainer& instanceIds)
{
    waitForConnection();
    return BaseClass::findService(versionedServiceId, instanceIds);
}

Result<FindServiceId> GatewayClient::startFindService(const FindServiceHandler& findServiceHandler,
                                                      VersionedServiceId versionedServiceId,
                                                      const RequiredVersionedInstanceIdContainer& instanceIds)
{
    waitForConnection();
    return BaseClass::startFindService(findServiceHandler, versionedServiceId, instanceIds);
}

/**
 * @brief Overrides of the pipc::rte::IApp interface.
 */

const GatewayClient::ProviderId& GatewayClient::getProviderId()
{
    return providerId_;
}

GatewayClient::Port GatewayClient::getPort() const
{
    return port_;
}

size_t GatewayClient::getSegmentSize() const
{
    return 0UL;
}

bool GatewayClient::isProvider()
{
    return false;
}

void GatewayClient::init(bool)
{
}

void GatewayClient::onProviderOnline(Socket& socket, Port)
{
    socket_    = &socket;
    connected_ = true;
    replyReceivedSignal_.post();
}

void GatewayClient::onProviderOffline()
{
    if (used_)
    {
        ErrorHandler::CriticalError("Gateway has become offline (reinit capability not implemented)!");
    }
    connected_ = false;
}

void GatewayClient::onSocketOffline(Socket& socket)
{
    if (&socket == socket_)
    {
        if (used_)
        {
            ErrorHandler::CriticalError("Gateway has become offline (reinit capability not implemented)!");
        }
        connected_ = false;
    }
}

bool GatewayClient::isGrantDenied() const
{
    return grantDenied_;
}

void GatewayClient::setGrantDenied()
{
    grantDenied_ = true;
}

/**
 * @brief Private member functions.
 */

void GatewayClient::waitForConnection()
{
    if (!connected_)
    {
        // Make sure only one thread initiates the connection
        std::lock_guard<std::mutex> lk(transactionMutex_);
        // Check connected_ flag again, multiple threads could have observed it being false
        if (!connected_)
        {
            doRegistration();
            // We give the gateway 30 seconds to become online.
            // If it's not online then, we abort.
            // HINT: For bigger configurations the dsomeip lib might need
            // a very long time to initialize
            pipc::utils::TimeSpec t0;
            auto success{replyReceivedSignal_.waitFor(30s)};
            pipc::utils::TimeSpec t1;
            if (!success)
            {
                ErrorHandler::CriticalError("Connection to gateway timed out!");
                return;
            }

            size_t duration{static_cast<size_t>(t1.get().tv_sec) - static_cast<size_t>(t0.get().tv_sec)};
            if (duration > 5UL)
            {
                Logger::GetInstance().LogWarn()
                    << "Had to wait " << duration << " seconds for the some/ip gateway to become available.";
            }
        }
    }
}

} // namespace sd
} // namespace com
