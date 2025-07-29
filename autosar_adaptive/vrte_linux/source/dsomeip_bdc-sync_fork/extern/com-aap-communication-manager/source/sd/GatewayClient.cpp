/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "sd/GatewayClient.hpp"

#include "com/ErrorHandler.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace sd
{
using Logger = com::utils::Logger;

using namespace std::chrono_literals;

/**
 * @brief Public member functions.
 */

GatewayClient::GatewayClient(FindServiceDispatcher& findServiceDispatcher,
                             NetworkBindingEnum binding,
                             const pipc::session::ProviderId& providerId,
                             pipc::transport::Port port,
                             pipc::rte::IRuntime& runtime)
    : BaseClass(findServiceDispatcher, binding, port, runtime), providerId_(providerId), connected_(false), used_(false)
{
}

void GatewayClient::doRegistration()
{
    BaseClass::doRegistration();
    auto ret = runtime_.registerUser(*this);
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

Result<void> GatewayClient::registerSkeleton(const VersionedServiceId& versionedServiceId,
                                             const VersionedInstanceId& versionedInstanceId)
{
    waitForConnection();
    return BaseClass::registerSkeleton(versionedServiceId, versionedInstanceId);
}

Result<void> GatewayClient::registerProxy(const VersionedServiceId& versionedServiceId,
                                          const VersionedInstanceId& versionedInstanceId)
{
    waitForConnection();
    return BaseClass::registerProxy(versionedServiceId, versionedInstanceId);
}

Result<ServiceHandleContainer> GatewayClient::findService(
    const VersionedServiceId& versionedServiceId,
    const RequiredVersionedInstanceIdContainer& instanceIds)
{
    waitForConnection();
    return BaseClass::findService(versionedServiceId, instanceIds);
}

Result<FindServiceHandle> GatewayClient::startFindService(const FindServiceHandler& findServiceHandler,
                                                          const VersionedServiceId& versionedServiceId,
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
            auto success = replyReceivedSignal_.waitFor(30s);
            pipc::utils::TimeSpec t1;
            if (!success)
            {
                ErrorHandler::CriticalError("Connection to gateway timed out!");
                return;
            }

            size_t duration = static_cast<size_t>(t1.get().tv_sec) - static_cast<size_t>(t0.get().tv_sec);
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
