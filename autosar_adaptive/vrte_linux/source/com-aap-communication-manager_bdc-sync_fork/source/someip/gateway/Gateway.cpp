/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "Gateway.hpp"

#include "pipc/sd/Runtime.hpp"
#include "sd/Config.hpp"

namespace com
{
namespace someip
{
Gateway::Gateway()
    : BaseClass(sd::SdPortSomeIp, pipc::sd::Runtime::GetInstance()),
      logger_(ara::log::CreateLogger(std::string("SIGW"), std::string("Logging context for Com Some/Ip Gateway"))),
      isRunning_(false),
      verificationStatusSkeleton_(ara::com::InstanceIdentifier("VerificationStatus")),
      verificationStatusConfigurationByDataId_(ara::com::InstanceIdentifier("VerificationStatusConfigurationByDataId")),
      verificationStatusConfigurationByFreshnessId_(
          ara::com::InstanceIdentifier("VerificationStatusConfigurationByFreshnessId"))
{
    if (!setConfigData())
    {
        logger_.LogFatal() << "ECUCFG config could not be read.";
        std::exit(1);
    }
    someIpRuntime_.emplace();
    if (!someIpRuntime_->isValid())
    {
        logger_.LogFatal() << "Initialization of some/ip lib failed.";
        someIpRuntime_.reset();
        std::exit(1);
    }

    initSecOCServices();
}

void Gateway::start()
{
    if (!isRunning_)
    {
        runtime_.startOffer(*this);
        isRunning_ = true;
    }
}

void Gateway::stop()
{
    if (isRunning_)
    {
        runtime_.stopOffer(*this);
        isRunning_ = false;
    }
}

/** @brief Overrides of the pipc::rte::IApp interface. */

auto Gateway::getProviderId() -> const ProviderId&
{
    return sd::ProviderIdSomeIp;
}

/** @brief Overrides of the sd::Server class. */

bool Gateway::handleRegistration(sd::VersionedServiceId& versionedServiceId, sd::VersionedInstanceId instanceId)
{
    ServiceId sipServiceId   = static_cast<ServiceId>(versionedServiceId.serviceId);
    MajorVersion sipMajorVer = versionedServiceId.majorVer;
    InstanceId sipInstanceId = static_cast<InstanceId>(instanceId.instanceId);
    MinorVersion sipMinorVer = instanceId.minorVersion;
    ServiceDeployment serviceDeployment{sipServiceId, sipMajorVer, NO_MINOR_VERSION, sipInstanceId};

    // HINT:
    // In most cases the proxyDelegate will not exist yet, but we have to check
    // to cover the case of a Skeleton unregistering and registering again.
    // Executing Client::unregisterSkeleton does not delete the proxyDelegate, so even if it
    // exists, it will not be an error.
    std::unique_lock<std::mutex> lock(delegatesMutex_);
    auto proxyDelegate = proxyDelegates_.find(serviceDeployment);
    if (proxyDelegate == proxyDelegates_.end())
    {
        // Only continue if a valid service config is available
        auto serviceDefinition = getProvidedServiceDefinition(sipServiceId, sipMajorVer, sipMinorVer, sipInstanceId);
        if (!serviceDefinition)
        {
            Logger::GetInstance().LogError() << "Gateway::handleRegistration: Cannot register skeleton "
                                                "sipServiceId|sipMajorVer|sipMinorVer|sipInstanceId "
                                             << sipServiceId << "|" << static_cast<size_t>(sipMajorVer) << "|"
                                             << sipMinorVer << "|" << sipInstanceId << ", no config available!";
            return false;
        }

        proxyDelegate = proxyDelegates_
                            .emplace(std::piecewise_construct, std::make_tuple(serviceDeployment), std::make_tuple())
                            .first;
        lock.unlock();
        proxyDelegate->second.createDelegates(*serviceDefinition, *someIpRuntime_, secOcMutex_);
    }
    return true;
}

void Gateway::handleStartOffer(const ServiceInfo& service,
                               const sd::VersionedServiceId& versionedServiceId,
                               sd::VersionedInstanceId instanceId)
{
    BaseClass::handleStartOffer(service, versionedServiceId, instanceId);

    ServiceId sipServiceId   = static_cast<ServiceId>(versionedServiceId.serviceId);
    MajorVersion sipMajorVer = versionedServiceId.majorVer;
    InstanceId sipInstanceId = static_cast<InstanceId>(instanceId.instanceId);
    MinorVersion sipMinorVer = instanceId.minorVersion;

    Logger::GetInstance().LogDebug()
        << "Gateway::handleStartOffer->offerService(sipServiceId, sipMajorVer, sipMinorVer, sipInstanceId):"
        << sipServiceId << "," << static_cast<size_t>(sipMajorVer) << "," << sipMinorVer << "," << sipInstanceId << ".";
    someIpRuntime_->offerService(sipServiceId, sipMajorVer, sipMinorVer, sipInstanceId);
}

/** @brief Handle a stop offer of a service. */
void Gateway::handleStopOffer(const ServiceInfo& service,
                              const sd::VersionedServiceId& versionedServiceId,
                              sd::VersionedInstanceId instanceId)
{
    BaseClass::handleStopOffer(service, versionedServiceId, instanceId);

    ServiceId sipServiceId   = static_cast<ServiceId>(versionedServiceId.serviceId);
    MajorVersion sipMajorVer = versionedServiceId.majorVer;
    InstanceId sipInstanceId = static_cast<InstanceId>(instanceId.instanceId);
    MinorVersion sipMinorVer = instanceId.minorVersion;

    Logger::GetInstance().LogDebug()
        << "Gateway::handleStopOffer->stopOfferService(sipServiceId, sipMajorVer, sipMinorVer, sipInstanceId):"
        << sipServiceId << "," << static_cast<size_t>(sipMajorVer) << "," << sipMinorVer << "," << sipInstanceId << ".";
    someIpRuntime_->stopOfferService(sipServiceId, sipMajorVer, sipMinorVer, sipInstanceId);
}

void Gateway::sendFindServiceReply(pipc::network::Socket& socket,
                                   const sd::VersionedServiceId& versionedServiceId,
                                   const sd::RequiredVersionedInstanceIdContainer& requestedVersionedInstanceIds)
{
    // HINT:
    // We also get updates for services which are handled locally.
    // We have to be able to handle this, because ANY instance searches would nevertheless lead to this situation.
    std::lock_guard<std::mutex> lock(availabilityHandlersMutex_);
    for (auto& requestedVersionedInstanceId : requestedVersionedInstanceIds)
    {
        addAvailabilityHandler(versionedServiceId, requestedVersionedInstanceId);
    }
    BaseClass::sendFindServiceReply(socket, versionedServiceId, requestedVersionedInstanceIds);
}

void Gateway::sendStartFindServiceReply(pipc::network::Socket& socket,
                                        const sd::VersionedServiceId& versionedServiceId,
                                        sd::RequiredVersionedInstanceIdContainer& requestedVersionedInstanceIds)
{
    // HINT:
    // We also get updates for services which are handled locally.
    // We have to be able to handle this, because ANY instance searches would nevertheless lead to this situation.
    std::lock_guard<std::mutex> lock(availabilityHandlersMutex_);
    for (auto& requestedVersionedInstanceId : requestedVersionedInstanceIds)
    {
        addAvailabilityHandler(versionedServiceId, requestedVersionedInstanceId);
    }
    BaseClass::sendStartFindServiceReply(socket, versionedServiceId, requestedVersionedInstanceIds);
}

/** @brief Additional functions required for the gw server. */

bool Gateway::setConfigData()
{
    com::someip::FlatCfgReader configReader;
    bool cfgAvailable = configReader.prepareServiceInstances();
    if (!cfgAvailable)
    {
        logger_.LogError() << "Flatcfg configuration not available!";
        return false;
    }

    serviceDefinitions_ = std::move(configReader.getServiceInstances());
    size_t i            = 0UL;
    for (auto it = serviceDefinitions_.begin(); it != serviceDefinitions_.end(); ++it)
    {
        logger_.LogDebug() << "Service " << i << ":\n"
                           << "    Interface ID: " << it->getServiceID() << "\n"
                           << "    Instance ID : " << it->getInstanceID();
        i++;
    }
    return true;
}

const ServiceDefinition* Gateway::getProvidedServiceDefinition(ServiceId serviceId,
                                                               MajorVersion majorVer,
                                                               MinorVersion minorVer,
                                                               InstanceId instanceId)
{
    for (auto& serviceDefinition : serviceDefinitions_)
    {
        if ((serviceDefinition.getServiceID() == serviceId) && (serviceDefinition.getMajorVersion() == majorVer)
            && (serviceDefinition.getMinorVersion() == minorVer) && (serviceDefinition.getInstanceID() == instanceId)
            && serviceDefinition.getIsProvided())
        {
            return &serviceDefinition;
        }
    }
    return nullptr;
}

const ServiceDefinition* Gateway::getRequiredServiceDefinition(ServiceId serviceId,
                                                               MajorVersion majorVer,
                                                               InstanceId instanceId)
{
    ServiceDefinition* ret = nullptr;
    for (auto& serviceDefinition : serviceDefinitions_)
    {
        if ((serviceDefinition.getServiceID() == serviceId) && (serviceDefinition.getMajorVersion() == majorVer)
            && (serviceDefinition.getInstanceID() == instanceId) && !serviceDefinition.getIsProvided())
        {
            if (!ret)
            {
                ret = &serviceDefinition;
            }
            else if (serviceDefinition.getMinorVersion() > ret->getMinorVersion())
            {
                ret = &serviceDefinition;
            }
        }
    }
    return ret;
}

void Gateway::addAvailabilityHandler(const sd::VersionedServiceId& versionedServiceId,
                                     sd::RequiredVersionedInstanceId instanceId)
{
    ServiceId sipServiceId   = static_cast<ServiceId>(versionedServiceId.serviceId);
    MajorVersion sipMajorVer = versionedServiceId.majorVer;
    MinorVersion sipMinorVer = instanceId.minorVersion;
    InstanceId sipInstanceId = static_cast<InstanceId>(instanceId.instanceId);
    ServiceDeployment serviceDeployment{sipServiceId, sipMajorVer, sipMinorVer, sipInstanceId};
    // Register the handlers only once
    if (availabilityHandlers_.find(serviceDeployment) == availabilityHandlers_.end())
    {
        bool& doFindServiceUpdates = availabilityHandlers_[serviceDeployment];
        doFindServiceUpdates       = false;
        // TODO: Check lambda capture, whether we really capture the address of the map value and not the address of the
        // stack var
        auto handler = [this, &doFindServiceUpdates](ServiceId serviceId,
                                                     MajorVersion majorVer,
                                                     MinorVersion minorVer,
                                                     InstanceId instanceId,
                                                     bool available) {
            onSomeIpAvailabilityChange(sd::VersionedServiceId{serviceId, majorVer},
                                       sd::VersionedInstanceId{instanceId, minorVer},
                                       available,
                                       doFindServiceUpdates);
        };

        Logger::GetInstance().LogDebug() << "Gateway::addAvailabilityHandler->registerAvailabilityHandler(sipServiceId,"
                                            " sipMajorVer, sipMinorVer, sipInstanceId):"
                                         << sipServiceId << "," << static_cast<size_t>(sipMajorVer) << ","
                                         << sipMinorVer << "," << sipInstanceId << ".";
        someIpRuntime_->registerAvailabilityHandler(handler,
                                                    sipServiceId,
                                                    sipMajorVer,
                                                    sipMinorVer,
                                                    sipInstanceId,
                                                    instanceId.minimumMinorVersionFlag);
        doFindServiceUpdates = true;
    }
}

void Gateway::onSomeIpAvailabilityChange(const sd::VersionedServiceId& versionedServiceId,
                                         sd::VersionedInstanceId versionedInstanceId,
                                         bool available,
                                         bool doFindServiceUpdates)
{
    auto serviceId        = static_cast<ServiceId>(versionedServiceId.serviceId);
    auto majorVer         = versionedServiceId.majorVer;
    MinorVersion minorVer = versionedInstanceId.minorVersion;
    InstanceId instanceId = static_cast<InstanceId>(versionedInstanceId.instanceId);

    Logger::GetInstance().LogVerbose()
        << "Received Some/Ip availability change ServiceId|MajorVer|MinorVer|InstanceId|IsAvailable " << serviceId
        << "|" << majorVer << "|" << minorVer << "|" << instanceId << "|" << available << ".";
    // Cannot handle ANY_INSTANCE, this should never happen
    if (instanceId == ara::com::someip::ANY_INSTANCE)
    {
        Logger::GetInstance().LogError() << "Cannot handle ANY_INSTANCE with ServiceId|MajorVer|MinorVer"
                                         << versionedServiceId.serviceId << "|" << majorVer << "|" << minorVer << "!";
        return;
    }
    // Only handle services for which we have a valid config
    auto serviceDefinition = getRequiredServiceDefinition(serviceId, versionedServiceId.majorVer, instanceId);
    // TODO: Warning or error?
    if (!serviceDefinition)
    {
        Logger::GetInstance().LogError() << "Cannot offer remote service|majorVer|instance " << serviceId << "|"
                                         << majorVer << "|" << instanceId << " locally, no config available!";
        return;
    }

    std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
    auto& service   = this->services_[versionedServiceId];
    auto& instances = service.instances;
    auto instance   = service.find(instanceId);
    // New instance
    if (instance == instances.end())
    {
        // HINT:
        // Don't consider stop offer info from some/ip lib for non-existing entries,
        // this could be a deleted local service.
        if (available)
        {
            Logger::GetInstance().LogDebug()
                << "Registered new remote ServiceId|MajorVer|InstanceId|MinorVer " << serviceId << "|" << majorVer
                << "|" << instanceId << "|" << minorVer << ".";
            instances.emplace_back(nullptr, versionedInstanceId, available);
            handleRemoteStartOffer(versionedServiceId, instanceId);
            if (doFindServiceUpdates)
            {
                handleFindServiceNotifications(service, versionedServiceId, instanceId);
            }
        }
    }
    // Only process remote availability changes, local ones are already handled.
    // Also make sure we only forward effective changes, we could have multiple handlers firing
    // for the same instance
    else if ((instance->socket == nullptr) && (instance->isOffered != available))
    {
        instance->isOffered                        = available;
        instance->versionedInstanceId.minorVersion = minorVer;
        if (available)
        {
            handleRemoteStartOffer(versionedServiceId, instanceId);
        }
        else
        {
            handleRemoteStopOffer(versionedServiceId, instanceId);
        }
        if (doFindServiceUpdates)
        {
            handleFindServiceNotifications(service, versionedServiceId, instanceId);
        }
    }
}

void Gateway::handleRemoteStartOffer(const sd::VersionedServiceId& versionedServiceId, InstanceId instanceId)
{
    auto serviceId = static_cast<ServiceId>(versionedServiceId.serviceId);
    auto majorVer  = versionedServiceId.majorVer;
    Logger::GetInstance().LogDebug() << "Some/Ip service with ServiceId|MajorVer|InstanceId " << serviceId << "|"
                                     << majorVer << "|" << instanceId

                                     << "|"
                                     << " is now available.";
    // HINT:
    // Function can only be called from the some/ip runtime, we don't have to check the runtime
    // Valid config is also checked within onSomeIpAvailabilityChange
    ServiceDeployment serviceDeployment{serviceId, majorVer, NO_MINOR_VERSION, instanceId};

    std::unique_lock<std::mutex> lock(delegatesMutex_);
    auto skeletonDelegate = skeletonDelegates_.find(serviceDeployment);
    if (skeletonDelegate == skeletonDelegates_.end())
    {
        skeletonDelegate = skeletonDelegates_
                               .emplace(std::piecewise_construct, std::make_tuple(serviceDeployment), std::make_tuple())
                               .first;
        lock.unlock();

        // HINT: Service config availability already checked
        auto serviceDefinition = getRequiredServiceDefinition(serviceId, majorVer, instanceId);
        skeletonDelegate->second.createDelegates(*serviceDefinition,
                                                 *someIpRuntime_,
                                                 secOcMutex_,
                                                 verificationStatusSkeleton_);
    }
    skeletonDelegate->second.startOffer();
}

void Gateway::handleRemoteStopOffer(const sd::VersionedServiceId& versionedServiceId, InstanceId instanceId)
{
    auto serviceId = static_cast<ServiceId>(versionedServiceId.serviceId);
    auto majorVer  = versionedServiceId.majorVer;
    Logger::GetInstance().LogDebug() << "Some/Ip service with ServiceId|MajorVer|InstanceId " << serviceId << "|"
                                     << majorVer << "|" << instanceId

                                     << " is not available anymore.";
    // HINT:
    // Function can only be called from the some/ip runtime, we don't have to check the runtime
    // Valid config is also checked within onSomeIpAvailabilityChange
    ServiceDeployment serviceDeployment{serviceId, majorVer, NO_MINOR_VERSION, instanceId};

    std::unique_lock<std::mutex> lock(delegatesMutex_);
    // HINT:
    // Find will always succeed, as stop offers of not-yet locally existing some/ip services are ignored
    auto skeletonDelegate = skeletonDelegates_.find(serviceDeployment);
    lock.unlock();
    skeletonDelegate->second.stopOffer();
}

void Gateway::initSecOCServices()
{
    verificationStatusConfigurationByDataId_.registerOverrideCallBack(
        [&](uint16_t dataID, OverrideStatus overrideStatus, uint8_t numberOfMessagesToOverride) {
            std::unique_lock<std::mutex> lock(delegatesMutex_);
            for (auto i = skeletonDelegates_.begin(); i != skeletonDelegates_.end(); ++i)
            {
                i->second.overrideByDataId(dataID, overrideStatus, numberOfMessagesToOverride);
            }
        });

    verificationStatusConfigurationByFreshnessId_.registerOverrideCallBack(
        [&](uint16_t freshnessID, OverrideStatus overrideStatus, uint8_t numberOfMessagesToOverride) {
            std::unique_lock<std::mutex> lock(delegatesMutex_);
            for (auto i = skeletonDelegates_.begin(); i != skeletonDelegates_.end(); ++i)
            {
                i->second.overrideByFreshnessId(freshnessID, overrideStatus, numberOfMessagesToOverride);
            }
        });

    verificationStatusSkeleton_.OfferService();
    verificationStatusConfigurationByDataId_.OfferService();
    verificationStatusConfigurationByFreshnessId_.OfferService();
}

} // namespace someip
} // namespace com
