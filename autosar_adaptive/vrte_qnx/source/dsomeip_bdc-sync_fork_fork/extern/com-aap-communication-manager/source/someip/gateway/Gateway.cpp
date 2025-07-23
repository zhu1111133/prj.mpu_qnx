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

#include "Gateway.hpp"

#include "iam/IamTypes.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/sd/Runtime.hpp"
#include "sd/Config.hpp"

namespace com
{
namespace someip
{
Gateway::Gateway(std::shared_ptr<iam::Iam> iamChecker)
    : BaseClass(sd::SdPortSomeIp,
                sd::Config::ProviderIdSomeIp,
                iamChecker,
                NetworkBindingEnum::SOME_IP,
                pipc::sd::Runtime::GetInstance()),
      logger_(ara::log::CreateLogger(ara::core::StringView(std::string("SIGW")),
                                     ara::core::StringView(std::string("Logging context for Com Some/Ip Gateway")))),
      verificationStatusSkeleton_(
          ara::core::InstanceSpecifier("com_sipgateway/com_sipgateway_RootSwComponent/pp_VerificationStatus")),
      verificationStatusConfigurationByDataId_(ara::core::InstanceSpecifier(
          "com_sipgateway/com_sipgateway_RootSwComponent/pp_VerificationStatusConfigurationByDataId")),
      verificationStatusConfigurationByFreshnessId_(ara::core::InstanceSpecifier(
          "com_sipgateway/com_sipgateway_RootSwComponent/pp_VerificationStatusConfigurationByFreshnessId"))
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
    runtime_.startOffer(*this);
    workerThread_ = std::thread([&]() { runWorkerThread(); });
}

void Gateway::stop()
{
    runtime_.stopOffer(*this);
    ThreadMsgVariant exitMsg{msgs::Exit{}};
    static_cast<void>(workerMsgs_.try_push(std::move(exitMsg)));
    workerSemaphore_.post();
    workerThread_.join();
}

void Gateway::onSocketOffline(Socket& socket)
{
    ThreadMsgVariant socketOfflineMsg{msgs::PipcSocketOffline{&socket}};
    if (workerMsgs_.try_push(std::move(socketOfflineMsg)) != pipc::ReturnCode::kOk)
    {
        Logger::GetInstance().LogError() << "Gateway::onSocketOffline: Cannot queue message for the worker thread!";
    }
    workerSemaphore_.post();
}

/** @brief Overrides of the sd::Server class. */

bool Gateway::handleRegistration(sd::VersionedServiceId& versionedServiceId, sd::VersionedInstanceId instanceId)
{
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
    ServiceId sipServiceId{static_cast<ServiceId>(versionedServiceId.serviceId)};
    // clang-format on
    MajorVersion sipMajorVer{versionedServiceId.majorVer};
    InstanceId sipInstanceId{static_cast<InstanceId>(instanceId.instanceId)};
    MinorVersion sipMinorVer{instanceId.minorVersion};
    ServiceDeployment serviceDeployment{sipServiceId, sipMajorVer, NO_MINOR_VERSION, sipInstanceId};

    // HINT:
    // In most cases the proxyDelegate will not exist yet, but we have to check
    // to cover the case of a Skeleton unregistering and registering again.
    // Executing Client::unregisterSkeleton does not delete the proxyDelegate, so even if it
    // exists, it will not be an error.
    std::unique_lock<std::mutex> lock(delegatesMutex_);
    auto proxyDelegate{proxyDelegates_.find(serviceDeployment)};
    if (proxyDelegate == proxyDelegates_.end())
    {
        // Only continue if a valid service config is available
        auto serviceDefinition{getProvidedServiceDefinition(sipServiceId, sipMajorVer, sipMinorVer, sipInstanceId)};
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
        proxyDelegate->second.createDelegates(*serviceDefinition, *someIpRuntime_);
    }
    return true;
}

void Gateway::handleStartOffer(const ServiceInfo& service,
                               sd::VersionedServiceId versionedServiceId,
                               sd::VersionedInstanceId instanceId)
{
    BaseClass::handleStartOffer(service, versionedServiceId, instanceId);
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
    ServiceId sipServiceId{static_cast<ServiceId>(versionedServiceId.serviceId)};
    // clang-format on
    MajorVersion sipMajorVer{versionedServiceId.majorVer};
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
    InstanceId sipInstanceId{static_cast<InstanceId>(instanceId.instanceId)};
    // clang-format on
    MinorVersion sipMinorVer{instanceId.minorVersion};

    Logger::GetInstance().LogDebug()
        << "Gateway::handleStartOffer->offerService(sipServiceId, sipMajorVer, sipMinorVer, sipInstanceId):"
        << sipServiceId << "," << static_cast<size_t>(sipMajorVer) << "," << sipMinorVer << "," << sipInstanceId << ".";
    someIpRuntime_->offerService(sipServiceId, sipMajorVer, sipMinorVer, sipInstanceId);
}

/** @brief Handle a stop offer of a service. */
void Gateway::handleStopOffer(const ServiceInfo& service,
                              sd::VersionedServiceId versionedServiceId,
                              sd::VersionedInstanceId instanceId)
{
    BaseClass::handleStopOffer(service, versionedServiceId, instanceId);
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
    ServiceId sipServiceId{static_cast<ServiceId>(versionedServiceId.serviceId)};
    // clang-format on
    MajorVersion sipMajorVer{versionedServiceId.majorVer};
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
    InstanceId sipInstanceId{static_cast<InstanceId>(instanceId.instanceId)};
    // clang-format on
    MinorVersion sipMinorVer{instanceId.minorVersion};

    Logger::GetInstance().LogDebug()
        << "Gateway::handleStopOffer->stopOfferService(sipServiceId, sipMajorVer, sipMinorVer, sipInstanceId):"
        << sipServiceId << "," << static_cast<size_t>(sipMajorVer) << "," << sipMinorVer << "," << sipInstanceId << ".";
    someIpRuntime_->stopOfferService(sipServiceId, sipMajorVer, sipMinorVer, sipInstanceId);
}

void Gateway::sendFindServiceReply(pipc::network::Socket& socket,
                                   sd::VersionedServiceId versionedServiceId,
                                   sd::Server::PendingRequestInstances::Iterator requestedVersionedInstanceIdsIt)
{
    // HINT:
    // We also get updates for services which are handled locally.
    // We have to be able to handle this, because ANY instance searches would nevertheless lead to this situation.
    std::lock_guard<std::mutex> lock(availabilityHandlersMutex_);
    for (auto it = requestedVersionedInstanceIdsIt; it != this->requiredInstances_.getInvalidIterator(); ++it)
    {
        addAvailabilityHandler(versionedServiceId, it->value);
    }
    BaseClass::sendFindServiceReply(socket, versionedServiceId, requestedVersionedInstanceIdsIt);
}

void Gateway::sendStartFindServiceReply(pipc::network::Socket& socket,
                                        sd::VersionedServiceId versionedServiceId,
                                        sd::Server::PendingRequestInstances::Iterator requestedVersionedInstanceIdsIt)
{
    // HINT:
    // We also get updates for services which are handled locally.
    // We have to be able to handle this, because ANY instance searches would nevertheless lead to this situation.
    std::lock_guard<std::mutex> lock(availabilityHandlersMutex_);
    for (auto it = requestedVersionedInstanceIdsIt; it != this->requiredInstances_.getInvalidIterator(); ++it)
    {
        addAvailabilityHandler(versionedServiceId, it->value);
    }
    BaseClass::sendStartFindServiceReply(socket, versionedServiceId, requestedVersionedInstanceIdsIt);
}

/** @brief Additional functions required for the gw server. */

bool Gateway::setConfigData()
{
    com::someip::FlatCfgReader configReader;
    bool cfgAvailable{configReader.prepareServiceInstances()};
    if (!cfgAvailable)
    {
        logger_.LogError() << "Flatcfg configuration not available!";
        return false;
    }

    serviceDefinitions_ = std::move(configReader.getServiceInstances());
    size_t i{0UL};
    for (auto it = serviceDefinitions_.begin(); it != serviceDefinitions_.end(); ++it)
    {
        logger_.LogDebug() << "Service " << i << ":\n"
                           << "    Interface ID: " << it->getServiceID() << "\n"
                           << "    Instance ID : " << it->getInstanceID();
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
        i++;
        // clang-format on
    }
    return true;
}
// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Function getProvidedServiceDefinition() the ServiceDefinition class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on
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

void Gateway::addAvailabilityHandler(sd::VersionedServiceId versionedServiceId,
                                     sd::RequiredVersionedInstanceId instanceId)
{
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
    ServiceId sipServiceId{static_cast<ServiceId>(versionedServiceId.serviceId)};
    // clang-format on
    MajorVersion sipMajorVer{versionedServiceId.majorVer};
    MinorVersion sipMinorVer{instanceId.minorVersion};
    InstanceId sipInstanceId{static_cast<InstanceId>(instanceId.instanceId)};
    ServiceDeployment serviceDeployment{sipServiceId, sipMajorVer, sipMinorVer, sipInstanceId};
    // Register the handlers only once
    if (availabilityHandlers_.find(serviceDeployment) == availabilityHandlers_.end())
    {
        static_cast<void>(availabilityHandlers_.insert(serviceDeployment));
        auto handler = [this](ServiceId serviceId,
                              MajorVersion majorVer,
                              MinorVersion minorVer,
                              InstanceId instanceId,
                              bool available) {
            ThreadMsgVariant availabilityChanged = msgs::SomeipAvailabilityChanged{sd::VersionedServiceId{serviceId,
                                                                                                          majorVer},
                                                                                   sd::VersionedInstanceId{instanceId,
                                                                                                           minorVer},
                                                                                   available};
            if (workerMsgs_.try_push(std::move(availabilityChanged)) != pipc::ReturnCode::kOk)
            {
                Logger::GetInstance().LogError()
                    << "Gateway::addAvailabilityHandler: Cannot queue message for the worker thread!";
            }
            workerSemaphore_.post();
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
    }
}

void Gateway::onSomeIpAvailabilityChange(sd::VersionedServiceId versionedServiceId,
                                         sd::VersionedInstanceId versionedInstanceId,
                                         bool available)
{
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
    ServiceId serviceId{static_cast<ServiceId>(versionedServiceId.serviceId)};
    // clang-format on
    MajorVersion majorVer{versionedServiceId.majorVer};
    MinorVersion minorVer{versionedInstanceId.minorVersion};
    InstanceId instanceId{static_cast<InstanceId>(versionedInstanceId.instanceId)};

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
    auto serviceDefinition{getRequiredServiceDefinition(serviceId, versionedServiceId.majorVer, instanceId)};
    // TODO: Warning or error?
    if (!serviceDefinition)
    {
        Logger::GetInstance().LogError() << "Cannot offer remote service|majorVer|instance " << serviceId << "|"
                                         << majorVer << "|" << instanceId << " locally, no config available!";
        return;
    }

    std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
    auto serviceIt{this->services_.addMember(versionedServiceId)};
    if (serviceIt == this->services_.end())
    {
        Logger::GetInstance().LogError() << "Couldn't add new service to registry since it's full " << serviceId << "|"
                                         << majorVer << "|" << instanceId;
        return;
    }
    auto& service = serviceIt->second;                                                                                
    auto instanceIt{findInstanceFromService(service, static_cast<::com::InstanceId>(instanceId))};
    auto& instanceInfo = instanceIt->value;
    // New instance
    if (instanceIt == this->instances_.getInvalidIterator())
    {
        // HINT:
        // Don't consider stop offer info from some/ip lib for non-existing entries,
        // this could be a deleted local service.
        if (available)
        {
            instanceIt = this->instances_.addMember(service, {nullptr, versionedInstanceId, available});
            if (instanceIt == this->instances_.getInvalidIterator())
            {
                Logger::GetInstance().LogError()
                    << "Couldn't add new instance for ServiceId|MajorVer|InstanceId|MinorVer " << serviceId << "|"
                    << majorVer << "|" << instanceId << "|" << minorVer << ". Instances registry is full!";
                return;
            }
            Logger::GetInstance().LogDebug()
                << "Registered new remote ServiceId|MajorVer|InstanceId|MinorVer " << serviceId << "|" << majorVer
                << "|" << instanceId << "|" << minorVer << ".";
            handleRemoteStartOffer(versionedServiceId, instanceId, *serviceDefinition);
            handleFindServiceNotifications(service, versionedServiceId, static_cast<::com::InstanceId>(instanceId));
        }
    }
    // Only process remote availability changes, local ones are already handled.
    // Also make sure we only forward effective changes, we could have multiple handlers firing
    // for the same instance
    else if ((instanceInfo.socket == nullptr) && (instanceInfo.isOffered != available))
    {
        instanceInfo.isOffered                        = available;
        instanceInfo.versionedInstanceId.minorVersion = minorVer;
        if (available)
        {
            handleRemoteStartOffer(versionedServiceId, instanceId, *serviceDefinition);
        }
        else
        {
            handleRemoteStopOffer(versionedServiceId, instanceId);
        }
        handleFindServiceNotifications(service, versionedServiceId, static_cast<::com::InstanceId>(instanceId));
    }
}

void Gateway::handleRemoteStartOffer(sd::VersionedServiceId versionedServiceId,
                                     InstanceId instanceId,
                                     const ServiceDefinition& serviceDefinition)
{
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
    ServiceId serviceId{static_cast<ServiceId>(versionedServiceId.serviceId)};
    // clang-format on
    MajorVersion majorVer{versionedServiceId.majorVer};
    Logger::GetInstance().LogDebug() << "Some/Ip service with ServiceId|MajorVer|InstanceId " << serviceId << "|"
                                     << majorVer << "|" << instanceId

                                     << "|"
                                     << " is now available.";
    // HINT:
    // Function can only be called from the some/ip runtime, we don't have to check the runtime
    // Valid config is also checked within onSomeIpAvailabilityChange
    ServiceDeployment serviceDeployment{serviceId, majorVer, NO_MINOR_VERSION, instanceId};

    std::unique_lock<std::mutex> lock(delegatesMutex_);
    auto skeletonDelegate{skeletonDelegates_.find(serviceDeployment)};
    if (skeletonDelegate == skeletonDelegates_.end())
    {
        skeletonDelegate = skeletonDelegates_
                               .emplace(std::piecewise_construct, std::make_tuple(serviceDeployment), std::make_tuple())
                               .first;
        lock.unlock();

        skeletonDelegate->second.createDelegates(serviceDefinition, *someIpRuntime_, verificationStatusSkeleton_);
    }
    skeletonDelegate->second.startOffer();
}

void Gateway::handleRemoteStopOffer(sd::VersionedServiceId versionedServiceId, InstanceId instanceId)
{
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
    ServiceId serviceId{static_cast<ServiceId>(versionedServiceId.serviceId)};
    // clang-format on
    MajorVersion majorVer{versionedServiceId.majorVer};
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
    auto skeletonDelegate{skeletonDelegates_.find(serviceDeployment)};
    if (skeletonDelegate == skeletonDelegates_.end())
    {
        lock.unlock();
        Logger::GetInstance().LogError()
            << "Gateway::handleRemoteStopOffer: Stop offers of not-yet locally existing some/ip services is called!";
        return;
    }
    lock.unlock();
    skeletonDelegate->second.stopOffer();
}

void Gateway::initSecOCServices()
{
    verificationStatusConfigurationByDataId_.registerOverrideCallBack(
        [&](uint16_t dataID, ara::com::secoc::OverrideStatus overrideStatus, uint8_t numberOfMessagesToOverride) {
            std::unique_lock<std::mutex> lock(delegatesMutex_);
            for (auto i = skeletonDelegates_.begin(); i != skeletonDelegates_.end(); ++i)
            {
                i->second.overrideByDataId(dataID, overrideStatus, numberOfMessagesToOverride);
            }
        });

    verificationStatusConfigurationByFreshnessId_.registerOverrideCallBack(
        [&](uint16_t freshnessID, ara::com::secoc::OverrideStatus overrideStatus, uint8_t numberOfMessagesToOverride) {
            std::unique_lock<std::mutex> lock(delegatesMutex_);
            for (auto i = skeletonDelegates_.begin(); i != skeletonDelegates_.end(); ++i)
            {
                i->second.overrideByFreshnessId(freshnessID, overrideStatus, numberOfMessagesToOverride);
            }
        });

    static_cast<void>(verificationStatusSkeleton_.OfferService());
    static_cast<void>(verificationStatusConfigurationByDataId_.OfferService());
    static_cast<void>(verificationStatusConfigurationByFreshnessId_.OfferService());
}

/// We need to execute onSocketOffline() and onSomeIpAvailabilityChange() on the same thread to avoid deadlock on
/// servicesMutex_. If there is a onSocketOffline() and onSomeIpAvailabilityChange() at the same time,
/// the onSomeIpAvailabilityChange thread will be blocked on sdSync() because it will not receive the reply from the
/// arapipcd. The onSocketOffline thread will also be blocked because sdSync() is done under locked servicesMutex_, and
/// sdSync() will not receive the reply because its needs to be executed on the same thread as onSocketOffline() - which
/// is blocked. To solve this issues, both messages are queued and executed on a single thread.
/// More info can be seen in defect 47687
void Gateway::runWorkerThread()
{
    bool stop{false};
    do
    {
        workerSemaphore_.wait();
        ThreadMsgVariant msg;
        if (workerMsgs_.try_pop(msg) != pipc::ReturnCode::kOk)
        {
            Logger::GetInstance().LogError() << "Gateway::runWorkerThread: Something went wrong with the worker queue "
                                                "(Eg: some threads were unable to push messages)!";
            return;
        }

        ThreadMsg threadMsg{static_cast<ThreadMsg>(msg.index())};
        switch (threadMsg)
        {
        case ThreadMsg::kPipcSocketOffline:
        {
            msgs::PipcSocketOffline* socketOffline = msg.get<msgs::PipcSocketOffline>();
            // clang-format off
            // coverity[NULL_RETURNS] socketOffline is not null because get it using the variant's get().
            // coverity[cert_exp34_c_violation] socketOffline is not null because get it using the variant's get().
            if (socketOffline->socket == nullptr)
            // clang-format on
            {
                Logger::GetInstance().LogError() << "Gateway::runWorkerThread: Get pipc socket is faild.";
                return;
            }
            BaseClass::onSocketOffline(*(socketOffline->socket));
        }
        break;
        case ThreadMsg::kSomeipAvailabilityChanged:
        {
            msgs::SomeipAvailabilityChanged* availabilityChanged = msg.get<msgs::SomeipAvailabilityChanged>();
            // clang-format off
            // coverity[NULL_RETURNS] availabilityChanged is not null because get is using the variant's get().
            // coverity[cert_exp34_c_violation] availabilityChanged is not null because get is using the variant's get().
            onSomeIpAvailabilityChange(availabilityChanged->versionedServiceId,
                                       availabilityChanged->versionedInstanceId,
                                       availabilityChanged->available);
            // clang-format on
        }
        break;
        case ThreadMsg::kExit:
        default:
            stop = true;
            break;
        }
    } while (!stop);
}

} // namespace someip
} // namespace com
