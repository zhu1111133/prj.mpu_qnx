//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

#include "sd/Server.hpp"

#include "com/ErrorHandler.hpp"
#include "iam/IamTypes.hpp"
#include "sd/Config.hpp"
#include "sd/ServerMsg.hpp"

#include <cstdint>

namespace com
{
namespace sd
{
using Logger = com::utils::Logger;

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Parameters are unrelated, so one cannot use a meaningful parameter-object", true)
// clang-format on
Server::Server(pipc::transport::Port port,
               const ProviderId& providerId,
               std::shared_ptr<iam::Iam> iamChecker,
               NetworkBindingEnum binding,
               pipc::rte::IRuntime& runtime)
    : pipc::rte::IApp(),
      providerId_(providerId),
      iamChecker_(iamChecker),
      binding_{binding},
      runtime_(runtime),
      port_(pipc::transport::MakePort(port))
{
}

void Server::doRegistration()
{
    auto callback{pipc::rte::IRuntime::MsgDispatcher::CallbackType::create<decltype(&Receive), &Receive>(*this)};
    auto ret{runtime_.getDispatcher().registerCbk(pipc::transport::GetPort(port_), callback)};
    // Can only happen due to internal error
    if (ret != pipc::ReturnCode::kOk)
    {
        ErrorHandler::CriticalError("Could not register callback for ARA SD Server!");
    }
    ret = runtime_.registerProvider(*this);
    if (ret != pipc::ReturnCode::kOk)
    {
        ErrorHandler::CriticalError("Could not register provider for ARA SD Server!");
    }
}

void Server::doUnregistration()
{
    runtime_.getDispatcher().unregisterCbk(pipc::transport::GetPort(port_));
    runtime_.unregisterProvider(*this);
}

/** @brief Overrides of the pipc::rte::IApp interface. */

const pipc::rte::IApp::ProviderId& Server::getProviderId()
{
    return providerId_;
}

pipc::rte::IApp::Port Server::getPort() const
{
    return pipc::transport::GetPort(port_);
}

size_t Server::getSegmentSize() const
{
    return 0UL;
}

bool Server::isProvider()
{
    return true;
}

void Server::init(bool)
{
    // No additional init steps required
}

void Server::onProviderOnline(Socket&, Port)
{
    // The server is a provider itself, no action required
}

void Server::onProviderOffline()
{
    // The server is a provider itself, no action required
}

void Server::onSocketOffline(Socket& socket)
{
    std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
    Logger::GetInstance().LogVerbose() << "Received SocketOfflineNotification for node " << socket.getNodeId();
    for (auto serviceIterator = services_.begin(); serviceIterator != services_.end();)
    {
        auto& item        = *serviceIterator;
        auto& serviceInfo = item.second;
        removeServiceRequesterBySocket(serviceInfo, socket);

        for (auto instance = instances_.getFirstMember(serviceInfo); instance != instances_.getInvalidIterator();)
        {
            auto& instanceInfo = instance->value;
            if (instanceInfo.socket == &socket)
            {
                if (instanceInfo.isOffered)
                {
                    instanceInfo.isOffered = false;
                    handleStopOffer(item.second, item.first, instanceInfo.versionedInstanceId);
                }
                instance = instances_.erase(instance);
            }
            else
            {
                instance++;
            }
        }

        if ((serviceInfo.instancesFirstEntry == nullptr) && (serviceInfo.allRequestersFirstEntry == nullptr)
            && (serviceInfo.someRequestersFirstEntry == nullptr))
        {
            serviceIterator = services_.erase(serviceIterator);
        }
        else
        {
            ++serviceIterator;
        }
    }
}

bool Server::isGrantDenied() const
{
    return grantDenied_;
}

void Server::setGrantDenied()
{
    grantDenied_ = true;
}

template<typename TMsg>
bool Server::addOrReplacePendingRequest(pipc::network::Socket& socket, const TMsg& msg)
{
    auto requestIt{pendingRequests_.find(&socket)};
    if (requestIt == pendingRequests_.end())
    {
        requestIt = pendingRequests_.addMember(&socket);
        if (requestIt == pendingRequests_.end())
        {
            Logger::GetInstance().LogError()
                << "Couldn't add a pending request for ServiceId|MajorVer|MinorVer|InstanceId: " << msg.serviceId << "|"
                << msg.majorVer << "|" << msg.minorVer << "|" << msg.instanceId
                << ". Pending requests registry is full.";
            return false;
        }
    }
    // HINT: Could happen due to internal error at the client side
    else
    {
        Logger::GetInstance().LogError() << "Overriding incomplete request.";
    }

    auto& request = requestIt->second;
    static_cast<void>(request.msg.emplace(msg));
    requiredInstances_.eraseAll(request);
    request.remainingInstanceIds = msg.remainingInstanceIds;
    auto instanceIt              = requiredInstances_.addMember(request,
                                                   RequiredVersionedInstanceId{msg.instanceId,
                                                                               msg.minorVer,
                                                                               msg.minimumMinorVersionFlag});
    if (instanceIt == requiredInstances_.getInvalidIterator())
    {
        Logger::GetInstance().LogError()
            << "Couldn't add a pending request for ServiceId|MajorVer|MinorVer|InstanceId: " << msg.serviceId << "|"
            << msg.majorVer << "|" << msg.minorVer << "|" << msg.instanceId << ". Required instances registry is full.";
        // It's also possible to mark the request as not having full instances, to keep it in the registry and return true
        pendingRequests_.erase(requestIt);
        return false;
    }

    return true;
}

bool Server::requesterHasInstanceId(SomeInstanceRequester& requester, InstanceId id)
{
    for (auto it = requiredInstances_.createIteratorFromEntry(requester.firstInstance);
         it != requiredInstances_.getInvalidIterator();
         ++it)
    {
        if (it->value.instanceId == id)
        {
            return true;
        }
    }
    return false;
}

Server::InstancesRegistry::Iterator Server::findInstanceFromService(const ServiceInfo& service, InstanceId id)
{
    auto invalidIt{instances_.getInvalidIterator()};

    for (auto it = instances_.getFirstMember(service); it != invalidIt; ++it)
    {
        if (it->value.versionedInstanceId.instanceId == id)
        {
            return it;
        }
    }

    return invalidIt;
}

// clang-format off
/* RULECHECKER_comment(6, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
// clang-format on
FindServiceId Server::addServiceRequester(ServiceInfo& service,
                                          pipc::network::Socket& socket,
                                          PendingRequestInstances::Iterator requestedInstanceIdsIt)
{
    FindServiceId findServiceId{INVALID_FINDSERVICE_ID};
    if (static_cast<InstanceId>(requestedInstanceIdsIt->value.instanceId) == ALL_INSTANCE_IDS)
    {
        auto it = allInstanceRequesters_
                      .addMember(service,
                                 AllInstanceRequester{&socket,
                                                      requestedInstanceIdsIt->value.minorVersion,
                                                      requestedInstanceIdsIt->value.minimumMinorVersionFlag});
        if (it == allInstanceRequesters_.getInvalidIterator())
        {
            Logger::GetInstance().LogError() << "Couldn't register all instance requester since registry is full.";
        }
        else
        {
            // clang-format off
            /* RULECHECKER_comment(3, 2, check_union_object, "Union is used for achieving desired behavior.", true); */
            // clang-format on
            // coverity[autosar_cpp14_a4_7_1_violation:FALSE] No data loss since registry size is capped.
            findServiceId.fullId = static_cast<uint16_t>(allInstanceRequesters_.getIndexFromIterator(it));
            findServiceId.fields.allInstanceRequester = 1U;
        }
    }
    else
    {
        auto it{someInstanceRequesters_.addMember(service, SomeInstanceRequester{&socket, *requestedInstanceIdsIt})};
        if (it == someInstanceRequesters_.getInvalidIterator())
        {
            Logger::GetInstance().LogError() << "Couldn't register some instance requester since registry is full.";
        }
        else
        {
            // clang-format off
            /* RULECHECKER_comment(3, 2, check_union_object, "Union is used for achieving desired behavior.", true); */
            // clang-format on
            // coverity[autosar_cpp14_a4_7_1_violation:FALSE] No data loss since registry size is capped.
            findServiceId.fullId = static_cast<uint16_t>(someInstanceRequesters_.getIndexFromIterator(it));
            findServiceId.fields.allInstanceRequester = 0U;
        }
    }
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    return findServiceId;
}

void Server::removeServiceRequesterBySocket(ServiceInfo& service, pipc::network::Socket& socket)
{
    for (auto it = allInstanceRequesters_.getFirstMember(service); it != allInstanceRequesters_.getInvalidIterator();)
    {
        auto& allInstanceRequester = it->value;

        if (allInstanceRequester.socket == &socket)
        {
            it = allInstanceRequesters_.erase(it);
            continue;
        }

        ++it;
    }

    for (auto it = someInstanceRequesters_.getFirstMember(service); it != someInstanceRequesters_.getInvalidIterator();)
    {
        auto& someInstanceRequester = it->value;

        if (someInstanceRequester.socket == &socket)
        {
            it = someInstanceRequesters_.erase(it);
            continue;
        }

        ++it;
    }
}

size_t Server::fillAvailableInstanceIds(VersionedInstanceIdArray& availableInstanceIds,
                                        VersionedServiceId versionedServiceId,
                                        PendingRequestInstances::Iterator requestedVersionedInstanceIdsIt)
{
    size_t availableInstanceIdsSize{0UL};
    auto serviceIt{services_.find(versionedServiceId)};
    if (serviceIt != services_.end())
    {
        auto& service = serviceIt->second;
        if (static_cast<InstanceId>(requestedVersionedInstanceIdsIt->value.instanceId) == ALL_INSTANCE_IDS)
        {
            for (auto it = instances_.getFirstMember(service); it != instances_.getInvalidIterator(); ++it)
            {
                auto instanceInfo{it->value};
                if (instanceInfo.isOffered)
                {
                    // clang-format off
                    // coverity[autosar_cpp14_a4_7_1_violation:FALSE] No data loss since registry size is capped.
                    availableInstanceIds[availableInstanceIdsSize++] = instanceInfo.versionedInstanceId;
                    // clang-format on
                }
            }
        }
        else
        {
            for (auto it = requestedVersionedInstanceIdsIt; it != requiredInstances_.getInvalidIterator(); ++it)
            {
                auto instance{findInstanceFromService(service, it->value.instanceId)};
                if ((instance != instances_.getInvalidIterator()) && (instance->value.isOffered))
                {
                    // clang-format off
                    // coverity[autosar_cpp14_a4_7_1_violation:FALSE] No data loss since registry size is capped.
                    availableInstanceIds[availableInstanceIdsSize++] = instance->value.versionedInstanceId;
                    // clang-format on
                }
            }
        }
    }
    if (availableInstanceIdsSize == 0UL)
    {
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] No data loss since registry size is capped.
        availableInstanceIds[availableInstanceIdsSize++] = VersionedInstanceId{NO_INSTANCE_IDS, NO_MINOR_VERSION};
        // clang-format on
    }
    return availableInstanceIdsSize;
}

void Server::Receive(Server& obj, pipc::network::Socket& socket, pipc::transport::Datagram<ClientMsg>& msg)
{
    obj.receive(socket, msg);
}

inline void Server::receive(pipc::network::Socket& socket, pipc::transport::Datagram<ClientMsg>& msg)
{
    auto& clientMsg = msg.payload();

    Logger::GetInstance().LogVerbose() << "Server::receive Message START, Id: " << clientMsg.index() << ".";

    ClientMsgs::Type type{static_cast<ClientMsgs::Type>(clientMsg.index())};
    switch (type)
    {
    case ClientMsgs::Type::kRegisterServiceRequest:
    {
        receiveRegisterServiceRequest(socket, clientMsg.get<ClientMsgs::RegisterServiceRequest>());
        break;
    }
    case ClientMsgs::Type::kUnregisterServiceNotification:
    {
        receiveUnregisterServiceNotification(socket, clientMsg.get<ClientMsgs::UnregisterServiceNotification>());
        break;
    }
    case ClientMsgs::Type::kStartOfferServiceNotification:
    {
        receiveStartOfferServiceNotification(socket, clientMsg.get<ClientMsgs::StartOfferServiceNotification>());
        break;
    }
    case ClientMsgs::Type::kStopOfferServiceNotification:
    {
        receiveStopOfferServiceNotification(socket, clientMsg.get<ClientMsgs::StopOfferServiceNotification>());
        break;
    }
    case ClientMsgs::Type::kFindServiceRequest:
    {
        receiveFindServiceRequest(socket, clientMsg.get<ClientMsgs::FindServiceRequest>());
        break;
    }
    case ClientMsgs::Type::kStartFindServiceRequest:
    {
        receiveStartFindServiceRequest(socket, clientMsg.get<ClientMsgs::StartFindServiceRequest>());
        break;
    }
    case ClientMsgs::Type::kStopFindServiceNotification:
    {
        receiveStopFindServiceNotification(socket, clientMsg.get<ClientMsgs::StopFindServiceNotification>());
        break;
    }
    case ClientMsgs::Type::kVersionedInstanceIdList:
    {
        receiveInstanceIdList(socket, clientMsg.get<ClientMsgs::VersionedInstanceIdList>());
        break;
    }
    case ClientMsgs::Type::kSyncIndication:
    {
        receiveSyncIndication(socket);
        break;
    }
    case ClientMsgs::Type::kCheckProxyGrant:
    {
        receiveCheckProxyGrant(socket, clientMsg.get<ClientMsgs::CheckProxyGrant>());
        break;
    }
    default:
    {
        Logger::GetInstance().LogError() << "Unknown ClientMsg with index: " << static_cast<int>(clientMsg.index())
                                         << ".";
        break;
    }
    }

    Logger::GetInstance().LogVerbose() << "Server::receive Message END, Id: " << clientMsg.index() << ".";
}

inline void Server::receiveRegisterServiceRequest(pipc::network::Socket& socket,
                                                  const ClientMsgs::RegisterServiceRequest& msg)
{
    Logger::GetInstance().LogVerbose() << "Received RegisterServiceRequest for ServiceId|MajorVer|MinorVer|InstanceId: "
                                       << msg.serviceId << "|" << msg.majorVer << "|" << msg.minorVer << "|"
                                       << msg.instanceId << ".";
    auto replyMsg{ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port_, ComErrc::kNetworkBindingFailure)};
    auto& replyContent = replyMsg.payload().get<ServerMsgs::RegisterServiceReply>();

    // Check if Skeleton has the grant to offer
    iam::OfferGrantInfo grantInfo = {socket.getPeerUID(),
                                     msg.instanceId,
                                     // clang-format off
                                     // coverity[autosar_cpp14_a4_7_1_violation] registerSkeleton is only for non implicit config, the needed serviceId here is always uint16_t.
                                     static_cast<uint16_t>(msg.serviceId),
                                     // clang-format on
                                     binding_};

    if (!iamChecker_->isOfferGranted(grantInfo))
    {
        replyContent.returnCode = ComErrc::kGrantEnforcementError;
        send(socket, replyMsg);
        return;
    }

    // Cannot register ALL_INSTANCE_IDS
    if (msg.instanceId == ALL_INSTANCE_IDS)
    {
        send(socket, replyMsg);
        return;
    }

    std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
    VersionedServiceId versionedServiceId{msg.serviceId, msg.majorVer};
    auto serviceIt{services_.addMember(versionedServiceId)};

    // Services registry full
    if (serviceIt == services_.end())
    {
        Logger::GetInstance().LogError() << "Couldn't register ServiceId|MajorVer|MinorVer|InstanceId: "
                                         << msg.serviceId << "|" << msg.majorVer << "|" << msg.minorVer << "|"
                                         << msg.instanceId << ". Service registry is full!";
        send(socket, replyMsg);
        return;
    }

    auto& serviceInfo = serviceIt->second;
    // The InstanceIdentifier shall be used for only one instance ([SWS_CM_EXT_10410])
    auto instance{findInstanceFromService(serviceInfo, msg.instanceId)};
    if (instance == instances_.getInvalidIterator())
    {
        if (handleRegistration(versionedServiceId, VersionedInstanceId{msg.instanceId, msg.minorVer}))
        {
            auto instancesIt = instances_.addMember(serviceInfo,
                                                    {&socket, VersionedInstanceId{msg.instanceId, msg.minorVer}, false});
            if (instancesIt == instances_.getInvalidIterator())
            {
                Logger::GetInstance().LogError()
                    << "Couldn't register ServiceId|MajorVer|MinorVer|InstanceId: " << msg.serviceId << "|"
                    << msg.majorVer << "|" << msg.minorVer << "|" << msg.instanceId << ". Instances registry is full!";
            }
            else
            {
                Logger::GetInstance().LogDebug()
                    << "Registered ServiceId|MajorVer|MinorVer|InstanceId: " << msg.serviceId << "|" << msg.majorVer
                    << "|" << msg.minorVer << "|" << msg.instanceId << ".";
                replyContent.returnCode = ComErrc::kOk;
            }
        }
    }

    send(socket, replyMsg);
}

inline void Server::receiveUnregisterServiceNotification(pipc::network::Socket& socket,
                                                         const ClientMsgs::UnregisterServiceNotification& msg)
{
    Logger::GetInstance().LogVerbose()
        << "Received UnregisterServiceNotification for ServiceId|MajorVer|MinorVer|InstanceId: " << msg.serviceId << "|"
        << msg.majorVer << "|" << msg.minorVer << "|" << msg.instanceId << ".";
    std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
    VersionedServiceId versionedServiceId{msg.serviceId, msg.majorVer};
    auto serviceIt{services_.find(versionedServiceId)};
    if (serviceIt == services_.end())
    {
        Logger::GetInstance().LogError() << "Received UnregisterServiceNotification for non-existing service: "
                                            "ServiceId|MajorVer|MinorVer|InstanceId: "
                                         << msg.serviceId << "|" << msg.majorVer << "|" << msg.minorVer << "|"
                                         << msg.instanceId << ".";
        return;
    }
    auto& service   = serviceIt->second;
    auto instanceIt{findInstanceFromService(service, msg.instanceId)};
    if (instanceIt == instances_.getInvalidIterator())
    {
        Logger::GetInstance().LogError() << "Received UnregisterServiceNotification for non-existing instance "
                                            "ServiceId|MajorVer|MinorVer|InstanceId: "
                                         << msg.serviceId << "|" << msg.majorVer << "|" << msg.minorVer << "|"
                                         << msg.instanceId << ".";
        return;
    }
    auto& instanceInfo = instanceIt->value;
    if (instanceInfo.socket != &socket)
    {
        Logger::GetInstance().LogError() << "Received UnregisterServiceNotification from invalid sender.";
        return;
    }
    if (instanceInfo.isOffered)
    {
        instanceInfo.isOffered = false;
        handleStopOffer(service, versionedServiceId, VersionedInstanceId{msg.instanceId, msg.minorVer});
    }
    static_cast<void>(instances_.erase(instanceIt));
}

inline void Server::receiveStartOfferServiceNotification(pipc::network::Socket& socket,
                                                         const ClientMsgs::StartOfferServiceNotification& msg)
{
    Logger::GetInstance().LogVerbose()
        << "Received StartOfferServiceNotification for ServiceId|MajorVer|MinorVer|InstanceId: " << msg.serviceId << "|"
        << msg.majorVer << "|" << msg.minorVer << "|" << msg.instanceId << ".";
    std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
    VersionedServiceId versionedServiceId{msg.serviceId, msg.majorVer};
    auto serviceIt{services_.find(versionedServiceId)};
    if (serviceIt == services_.end())
    {
        Logger::GetInstance().LogError() << "Received StartOfferServiceNotification for non-existing service "
                                            "ServiceId|MajorVer|MinorVer|InstanceId: "
                                         << msg.serviceId << "|" << msg.majorVer << "|" << msg.minorVer << "|"
                                         << msg.instanceId << ".";
        return;
    }
    auto& service   = serviceIt->second;
    auto instanceIt{findInstanceFromService(service, msg.instanceId)};
    if (instanceIt == instances_.getInvalidIterator())
    {
        Logger::GetInstance().LogError() << "Received StartOfferServiceNotification for non-existing instance "
                                            "ServiceId|MajorVer|MinorVer|InstanceId: "
                                         << msg.serviceId << "|" << msg.majorVer << "|" << msg.minorVer << "|"
                                         << msg.instanceId << ".";
        return;
    }
    auto& instanceInfo = instanceIt->value;
    if (instanceInfo.socket != &socket)
    {
        Logger::GetInstance().LogError() << "Received StartOfferServiceNotification from invalid sender.";
        return;
    }
    if (!instanceInfo.isOffered)
    {
        instanceInfo.isOffered = true;
        handleStartOffer(service, versionedServiceId, VersionedInstanceId{msg.instanceId, msg.minorVer});
    }
}

inline void Server::receiveStopOfferServiceNotification(pipc::network::Socket& socket,
                                                        const ClientMsgs::StopOfferServiceNotification& msg)
{
    Logger::GetInstance().LogVerbose()
        << "Received StopOfferServiceNotification for ServiceId|MajorVer|MinorVer|InstanceId: " << msg.serviceId << "|"
        << msg.majorVer << "|" << msg.minorVer << "|" << msg.instanceId << ".";
    std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
    VersionedServiceId versionedServiceId{msg.serviceId, msg.majorVer};
    auto serviceIt{services_.find(versionedServiceId)};
    if (serviceIt == services_.end())
    {
        Logger::GetInstance().LogError() << "Received StopOfferServiceNotification for non-existing service: "
                                            "ServiceId|MajorVer|MinorVer|InstanceId: "
                                         << msg.serviceId << "|" << msg.majorVer << "|" << msg.minorVer << "|"
                                         << msg.instanceId << ".";
        return;
    }
    auto& service   = serviceIt->second;
    auto instanceIt{findInstanceFromService(service, msg.instanceId)};
    if (instanceIt == instances_.getInvalidIterator())
    {
        Logger::GetInstance().LogError() << "Received StopOfferServiceNotification for non-existing instance "
                                            "ServiceId|MajorVer|MinorVer|InstanceId: "
                                         << msg.serviceId << "|" << msg.majorVer << "|" << msg.minorVer << "|"
                                         << msg.instanceId << ".";
        return;
    }
    auto& instanceInfo = instanceIt->value;
    if (instanceInfo.socket != &socket)
    {
        Logger::GetInstance().LogError() << "Received StopOfferServiceNotification from invalid sender.";
        return;
    }
    if (instanceInfo.isOffered)
    {
        instanceInfo.isOffered = false;
        handleStopOffer(service, versionedServiceId, VersionedInstanceId{msg.instanceId, msg.minorVer});
    }
}

inline void Server::receiveFindServiceRequest(pipc::network::Socket& socket, const ClientMsgs::FindServiceRequest& msg)
{
    Logger::GetInstance().LogVerbose() << "Received FindServiceRequest for ServiceId|MajorVer|MinorVer|InstanceId: "
                                       << msg.serviceId << "|" << msg.majorVer << "|" << msg.minorVer << "|"
                                       << msg.instanceId << ".";
    // No further messages -> immediate reply possible
    if (!msg.remainingInstanceIds)
    {
        PendingRequestInstances::EntryInfo instanceEntry{
            RequiredVersionedInstanceId{msg.instanceId, msg.minorVer, msg.minimumMinorVersionFlag}};
        auto instancesIdsIt{requiredInstances_.createIteratorFromEntry(instanceEntry)};
        sendFindServiceReply(socket, VersionedServiceId{msg.serviceId, msg.majorVer}, instancesIdsIt);
    }
    // We have to buffer the request and wait for further messages
    else
    {
        std::lock_guard<std::mutex> lk(pendingRequestsMutex_);
        if (!addOrReplacePendingRequest(socket, msg))
        {
            auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceReply>(
                port_,
                msg.serviceId,
                ComErrc::kNetworkBindingFailure,
                0U,
                0U,
                // clang-format off
                                                                                     // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
                                                                                     static_cast<uint8_t>(0U));
            // clang-format on

            send(socket, replyMsg);
            return;
        }
    }
}

inline void Server::receiveStartFindServiceRequest(pipc::network::Socket& socket,
                                                   const ClientMsgs::StartFindServiceRequest& msg)
{
    Logger::GetInstance().LogVerbose()
        << "Received StartFindServiceRequest for ServiceId|MajorVer|MinorVer|InstanceId: " << msg.serviceId << "|"
        << msg.majorVer << "|" << msg.minorVer << "|" << msg.instanceId << ".";
    // No further messages -> immediate reply possible
    if (!msg.remainingInstanceIds)
    {
        PendingRequestInstances::EntryInfo instanceEntry{
            RequiredVersionedInstanceId{msg.instanceId, msg.minorVer, msg.minimumMinorVersionFlag}};
        auto instancesIdsIt{requiredInstances_.createIteratorFromEntry(instanceEntry)};
        sendStartFindServiceReply(socket, VersionedServiceId{msg.serviceId, msg.majorVer}, instancesIdsIt);
    }
    // We have to buffer the request and wait for further messages
    else
    {
        std::lock_guard<std::mutex> lk(pendingRequestsMutex_);
        if (!addOrReplacePendingRequest(socket, msg))
        {
            auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port_,
                                                                                          ComErrc::kNetworkBindingFailure,
                                                                                          static_cast<uint16_t>(0U));
            send(socket, replyMsg);
            return;
        }
    }
}
// clang-format off
/* RULECHECKER_comment(2, 2, check_union_object, "Union is used for achieving desired behavior.", true); */
// clang-format on
inline void Server::receiveStopFindServiceNotification(pipc::network::Socket& socket,
                                                       ClientMsgs::StopFindServiceNotification msg)
{
    std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
    // clang-format off
    /* RULECHECKER_comment(2, 3, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    if (msg.findServiceId.fields.allInstanceRequester == 1U)
    {
        auto requesterIt{allInstanceRequesters_.createIteratorFromIndex(msg.findServiceId.fields.idx)};
        if (requesterIt == allInstanceRequesters_.getInvalidIterator())
        {
            Logger::GetInstance().LogError() << "Received StopFindServiceNotification with invalid findServiceId.";
            return;
        }
        if (requesterIt->value.socket != &socket)
        {
            Logger::GetInstance().LogError() << "Received StopFindServiceNotification from invalid sender.";
            return;
        }
        static_cast<void>(allInstanceRequesters_.erase(requesterIt));
    }
    else
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
        // clang-format on
        auto requesterIt{someInstanceRequesters_.createIteratorFromIndex(msg.findServiceId.fields.idx)};
        if (requesterIt == someInstanceRequesters_.getInvalidIterator())
        {
            Logger::GetInstance().LogError() << "Received StopFindServiceNotification with invalid findServiceId.";
            return;
        }
        if (requesterIt->value.socket != &socket)
        {
            Logger::GetInstance().LogError() << "Received StopFindServiceNotification from invalid sender.";
            return;
        }
        static_cast<void>(someInstanceRequesters_.erase(requesterIt));
    }
}

inline void Server::receiveInstanceIdList(pipc::network::Socket& socket, const ClientMsgs::VersionedInstanceIdList& msg)
{
    std::lock_guard<std::mutex> lk(pendingRequestsMutex_);
    auto requestIt{pendingRequests_.find(&socket)};
    if (requestIt == pendingRequests_.end())
    {
        Logger::GetInstance().LogError() << "Received unexpected InstanceIdList.";
        return;
    }

    auto& request              = requestIt->second;
    auto& remainingInstanceIds = request.remainingInstanceIds;
    uint8_t num{static_cast<uint8_t>(sizeof(msg.instanceIds) / sizeof(msg.instanceIds[0]))};
    uint8_t n{(remainingInstanceIds >= num) ? num : remainingInstanceIds};
    for (uint8_t i = 0U; i < n; i++)
    {
        auto instanceIt = requiredInstances_.addMember(request,
                                                       RequiredVersionedInstanceId{msg.instanceIds[i],
                                                                                   msg.minorVersions[i],
                                                                                   msg.minimumMinorVersionFlags[i]});
        if (instanceIt == requiredInstances_.getInvalidIterator())
        {
            Logger::GetInstance().LogError()
                << "Couldn't add a pending request for MinorVer|InstanceId: " << msg.minorVersions[i] << "|"
                << msg.instanceIds[i] << ". Required instances registry is full.";
            request.error = true;
        }
    }

    remainingInstanceIds = static_cast<uint8_t>(remainingInstanceIds - n);
    if (remainingInstanceIds > 0U)
    {
        return;
    }

    auto instanceIdsIt{requiredInstances_.getFirstMember(request)};
    if (request.msg.index() == static_cast<uint8_t>(ClientMsgs::Type::kFindServiceRequest))
    {
        auto& previousMsg = request.msg.get<ClientMsgs::FindServiceRequest>();
        if (request.error)
        {
            auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceReply>(port_,
                                                                                     previousMsg.serviceId,
                                                                                     ComErrc::kNetworkBindingFailure,
                                                                                     0U,
                                                                                     0U,
                                                                                     static_cast<uint8_t>(0U));
            send(socket, replyMsg);
        }
        else
        {
            sendFindServiceReply(socket, VersionedServiceId{previousMsg.serviceId, previousMsg.majorVer}, instanceIdsIt);
        }
    }
    else
    {
        auto& previousMsg = request.msg.get<ClientMsgs::StartFindServiceRequest>();
        if (request.error)
        {
            auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port_,
                                                                                          ComErrc::kNetworkBindingFailure,
                                                                                          static_cast<uint16_t>(0U));
            send(socket, replyMsg);
        }
        else
        {
            sendStartFindServiceReply(socket,
                                      VersionedServiceId{previousMsg.serviceId, previousMsg.majorVer},
                                      instanceIdsIt);
        }
    }
    requiredInstances_.eraseAll(request);
    pendingRequests_.erase(requestIt);
}

void Server::receiveSyncIndication(pipc::network::Socket& socket)
{
    auto replyMsg{ServerMsgs::CreateDatagram<ServerMsgs::SyncAcknowledge>(port_)};
    send(socket, replyMsg);
}

void Server::receiveCheckProxyGrant(pipc::network::Socket& socket, const ClientMsgs::CheckProxyGrant& msg)
{
    Logger::GetInstance().LogVerbose() << "Received CheckProxyGrant for UID|ServiceId|InstanceId: "
                                       << socket.getPeerUID() << "|" << msg.serviceId << "|" << msg.instanceId << ".";
    ComErrc reply{ComErrc::kOk};
    // Configure the grant for service finding
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] checkProxyGrant is only for non implicit config, the needed serviceId here is always uint16_t.
    iam::FindGrantInfo grantInfo{socket.getPeerUID(), msg.instanceId, static_cast<uint16_t>(msg.serviceId), binding_};
    // clang-format on

    if (!iamChecker_->isFindGranted(grantInfo))
    {
        reply = ComErrc::kGrantEnforcementError;
    }

    auto replyMsg{ServerMsgs::CreateDatagram<ServerMsgs::CheckProxyGrantReply>(port_, reply)};
    send(socket, replyMsg);
}

/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "function cannot be static", false);*/
bool Server::handleRegistration(VersionedServiceId&, VersionedInstanceId)
{
    // Nothing additional to do
    return true;
}

void Server::handleStartOffer(const ServiceInfo& service,
                              VersionedServiceId versionedServiceId,
                              VersionedInstanceId instanceId)
{
    handleFindServiceNotifications(service, versionedServiceId, instanceId.instanceId);
}

void Server::handleStopOffer(const ServiceInfo& service,
                             VersionedServiceId versionedServiceId,
                             VersionedInstanceId instanceId)
{
    handleFindServiceNotifications(service, versionedServiceId, instanceId.instanceId);
}

void Server::handleFindServiceNotifications(const ServiceInfo& service,
                                            VersionedServiceId versionedServiceId,
                                            InstanceId changedInstanceId)
{
    // For requesters of a subset we need to check whether the changed instanceId
    // affects the requester
    for (auto it = someInstanceRequesters_.getFirstMember(service); it != someInstanceRequesters_.getInvalidIterator();
         ++it)
    {
        auto& someInstanceRequester = it->value;
        if (requesterHasInstanceId(someInstanceRequester, changedInstanceId))
        {
            // HINT: This function is already called under lock of servicesMutex_
            // coverity[autosar_cpp14_a18_5_8_violation] Object created on stack by intention.
            VersionedInstanceIdArray availableInstanceIds{};
            auto instanceIdsIt{requiredInstances_.createIteratorFromEntry(someInstanceRequester.firstInstance)};
            size_t availableInstanceIdsSize = fillAvailableInstanceIds(availableInstanceIds,
                                                                       versionedServiceId,
                                                                       instanceIdsIt);
            if ((availableInstanceIdsSize == 0UL)
                || (std::numeric_limits<uint8_t>::max() < (availableInstanceIdsSize - 1U)))
            {
                Logger::GetInstance().LogError()
                    << "the value of availableInstanceIdsSize(" << availableInstanceIdsSize << ") is invalid";
                continue;
            }
            // clang-format off
            /* RULECHECKER_comment(2, 9, check_union_object, "Union is used for achieving desired behavior.", true); */
            // coverity[autosar_cpp14_a4_7_1_violation:FALSE] No data loss since registry size is capped.
            FindServiceId findServiceId{static_cast<uint16_t>(someInstanceRequesters_.getIndexFromIterator(it))};
            // clang-format on
            findServiceId.fields.allInstanceRequester = 0U;
            auto notifyMsg
                = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceNotification>(port_,
                                                                                  versionedServiceId.serviceId,
                                                                                  availableInstanceIds[0U].instanceId,
                                                                                  availableInstanceIds[0U].minorVersion,
                                                                                  findServiceId,
                                                                                  static_cast<uint8_t>(
                                                                                      availableInstanceIdsSize - 1U));
            {
                std::lock_guard<std::mutex> lk(txMutex_);
                send(*someInstanceRequester.socket, notifyMsg);
                sendRemainingInstanceIds(*someInstanceRequester.socket, availableInstanceIds, availableInstanceIdsSize);
            }
        }
    }

    auto firstAllInstanceRequesterIt{allInstanceRequesters_.getFirstMember(service)};
    if (firstAllInstanceRequesterIt == allInstanceRequesters_.getInvalidIterator())
    {
        return;
    }
    auto& firstAllInstanceRequester = firstAllInstanceRequesterIt->value;

    // For requesters of all instances we can simply send the current list
    // HINT: This function is already called under lock of servicesMutex
    // coverity[autosar_cpp14_a18_5_8_violation] Object created on stack by intention.
    VersionedInstanceIdArray availableInstanceIds{};
    PendingRequestInstances::EntryInfo instanceEntry{
        RequiredVersionedInstanceId{ALL_INSTANCE_IDS,
                                    firstAllInstanceRequester.minorVersion,
                                    firstAllInstanceRequester.minimumMinorVersionFlag}};
    auto instancesIdsIt{requiredInstances_.createIteratorFromEntry(instanceEntry)};
    size_t availableInstanceIdsSize{fillAvailableInstanceIds(availableInstanceIds, versionedServiceId, instancesIdsIt)};
    if ((availableInstanceIdsSize == 0UL) || (std::numeric_limits<uint8_t>::max() < (availableInstanceIdsSize - 1U)))
    {
        Logger::GetInstance().LogError() << "the value of availableInstanceIdsSize(" << availableInstanceIdsSize
                                         << ") is invalid";
        return;
    }
    for (auto it = firstAllInstanceRequesterIt; it != allInstanceRequesters_.getInvalidIterator(); ++it)
    {
        auto& allInstanceRequester = it->value;
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] No data loss since registry size is capped.
        FindServiceId findServiceId{static_cast<uint16_t>(allInstanceRequesters_.getIndexFromIterator(it))};
        // clang-format on

        // rational for the rulechecker below: even if the size of available instance IDs are over the max of uint8_t,
        // capping is intended, to match the needs of the corresponding value. The lower limit is not reached, because
        // the value of the size is at least 1, due to the logic from the implementation (see first lines from this file).

        // clang-format off
        /* RULECHECKER_comment(2, 10, check_union_object, "Union is used for achieving desired behavior.", true); */
        // clang-format on
        findServiceId.fields.allInstanceRequester = 1U;
        auto notifyMsg                            = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceNotification>(
            port_,
            versionedServiceId.serviceId,
            availableInstanceIds[0U].instanceId,
            availableInstanceIds[0U].minorVersion,
            findServiceId,
            // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint8_t.
                                                                              static_cast<uint8_t>(availableInstanceIdsSize - 1U));
        // clang-format on
        {
            std::lock_guard<std::mutex> lk(txMutex_);
            send(*allInstanceRequester.socket, notifyMsg);
            sendRemainingInstanceIds(*allInstanceRequester.socket, availableInstanceIds, availableInstanceIdsSize);
        }
    }
}

void Server::sendFindServiceReply(pipc::network::Socket& socket,
                                  VersionedServiceId versionedServiceId,
                                  PendingRequestInstances::Iterator requestedVersionedInstanceIdsIt)
{
    if (!checkFindGrants(socket, versionedServiceId, requestedVersionedInstanceIdsIt))
    {
        auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceReply>(port_,
                                                                                 versionedServiceId.serviceId,
                                                                                 ComErrc::kGrantEnforcementError,
                                                                                 0U,
                                                                                 0U,
                                                                                 static_cast<uint8_t>(0U));
        send(socket, replyMsg);
        return;
    }

    VersionedInstanceIdArray availableInstanceIds{};
    size_t availableInstanceIdsSize{0UL};
    {
        std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
        availableInstanceIdsSize = fillAvailableInstanceIds(availableInstanceIds,
                                                            versionedServiceId,
                                                            requestedVersionedInstanceIdsIt);
    }
    if ((availableInstanceIdsSize == 0UL) || (std::numeric_limits<uint8_t>::max() < (availableInstanceIdsSize - 1U)))
    {
        Logger::GetInstance().LogError() << "the value of availableInstanceIdsSize(" << availableInstanceIdsSize
                                         << ") is invalid";
        auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceReply>(port_,
                                                                                 versionedServiceId.serviceId,
                                                                                 ComErrc::kNetworkBindingFailure,
                                                                                 0U,
                                                                                 0U,
                                                                                 static_cast<uint8_t>(0U));
        send(socket, replyMsg);
        return;
    }
    auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceReply>(port_,
                                                                             versionedServiceId.serviceId,
                                                                             ComErrc::kOk,
                                                                             availableInstanceIds[0U].instanceId,
                                                                             availableInstanceIds[0U].minorVersion,
                                                                             static_cast<uint8_t>(
                                                                                 availableInstanceIdsSize - 1U));
    {
        std::lock_guard<std::mutex> lk(txMutex_);
        send(socket, replyMsg);
        sendRemainingInstanceIds(socket, availableInstanceIds, availableInstanceIdsSize);
    }
}

void Server::sendStartFindServiceReply(pipc::network::Socket& socket,
                                       VersionedServiceId versionedServiceId,
                                       PendingRequestInstances::Iterator requestedVersionedInstanceIdsIt)
{
    // clang-format off
    /* RULECHECKER_comment(2, 10, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    FindServiceId findServiceId{INVALID_FINDSERVICE_ID};

    if (!checkFindGrants(socket, versionedServiceId, requestedVersionedInstanceIdsIt))
    {
        auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port_,
                                                                                      ComErrc::kGrantEnforcementError,
                                                                                      findServiceId);
        send(socket, replyMsg);
        return;
    }

    // Get the initial list of available services and store the requester for availability updates
    // HINT: addServiceRequester needs to be called last, as requestedVersionedInstanceId is consumed by this function
    VersionedInstanceIdArray availableInstanceIds{};
    size_t availableInstanceIdsSize{0UL};
    {
        // TODO: Do we need to send everything under lock?
        // A concurrent disconnect might lead to message order reversal for the requester
        std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
        availableInstanceIdsSize = fillAvailableInstanceIds(availableInstanceIds,
                                                            versionedServiceId,
                                                            requestedVersionedInstanceIdsIt);
        auto serviceIt{services_.addMember(versionedServiceId)};
        if (serviceIt == services_.end())
        {
            Logger::GetInstance().LogError()
                << "Couldn't register requester for service " << versionedServiceId.serviceId
                << ". Service not registered before and registry is full.";
            auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port_,
                                                                                          ComErrc::kNetworkBindingFailure,
                                                                                          findServiceId);
            send(socket, replyMsg);
            return;
        }
        // clang-format off
        /* RULECHECKER_comment(2, 9, check_union_object, "Union is used for achieving desired behavior.", true); */
        // clang-format on
        findServiceId = addServiceRequester(serviceIt->second, socket, requestedVersionedInstanceIdsIt);
        if (findServiceId == INVALID_FINDSERVICE_ID)
        {
            auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port_,
                                                                                          ComErrc::kNetworkBindingFailure,
                                                                                          findServiceId);
            send(socket, replyMsg);
            return;
        }
    }

    // Send the reply to StartFindService first and then the notification with the initial list
    {
        // clang-format off
        /* RULECHECKER_comment(2, 4, check_union_object, "Union is used for achieving desired behavior.", true); */
        // clang-format on
        auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port_,
                                                                                      ComErrc::kOk,
                                                                                      findServiceId);
        send(socket, replyMsg);
    }
    if ((availableInstanceIdsSize == 0UL) || (std::numeric_limits<uint8_t>::max() < (availableInstanceIdsSize - 1U)))
    {
        Logger::GetInstance().LogError() << "the value of availableInstanceIdsSize(" << availableInstanceIdsSize
                                         << ") is invalid";
        return;
    }
    {
        // clang-format off
        /* RULECHECKER_comment(2, 8, check_union_object, "Union is used for achieving desired behavior.", true); */
        // clang-format on
        std::lock_guard<std::mutex> lk(txMutex_);
        auto replyMsg
            = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceNotification>(port_,
                                                                              versionedServiceId.serviceId,
                                                                              availableInstanceIds[0U].instanceId,
                                                                              availableInstanceIds[0U].minorVersion,
                                                                              findServiceId,
                                                                              static_cast<uint8_t>(
                                                                                  availableInstanceIdsSize - 1U));
        send(socket, replyMsg);
        sendRemainingInstanceIds(socket, availableInstanceIds, availableInstanceIdsSize);
    }
}

void Server::send(pipc::network::Socket& socket, pipc::transport::Datagram<ServerMsg>& msg)
{
    if (socket.trySend(msg) != pipc::ReturnCode::kOk)
    {
        // TODO: Server shall not crash, but Client is still in an unexpected state
        Logger::GetInstance().LogError() << "Could not send message to SD Client.";
    }
}

void Server::sendRemainingInstanceIds(pipc::network::Socket& socket,
                                      const VersionedInstanceIdArray& instanceIds,
                                      size_t instanceIdsSize)
{
    size_t remainingInstanceIds{instanceIdsSize - 1UL};
    if (remainingInstanceIds != 0UL)
    {
        size_t i{1UL};
        pipc::transport::Datagram<ServerMsg> idListMsg;
        idListMsg.header().dstPort = port_;
        auto& idListContent        = idListMsg.payload().template emplace<ServerMsgs::VersionedInstanceIdList>();
        size_t num{sizeof(idListContent.instanceIds) / sizeof(idListContent.instanceIds[0])};
        while (remainingInstanceIds >= num)
        {
            for (size_t j = 0UL; (j < num) && (i < instanceIds.size()); j++, i++)
            {
                idListContent.instanceIds[j]   = instanceIds[i].instanceId;
                idListContent.minorVersions[j] = instanceIds[i].minorVersion;
            }
            send(socket, idListMsg);
            remainingInstanceIds -= num;
        }
        if (remainingInstanceIds != 0U)
        {
            for (size_t j = 0UL; (j < remainingInstanceIds) && (i < instanceIds.size()); j++, i++)
            {
                idListContent.instanceIds[j]   = instanceIds[i].instanceId;
                idListContent.minorVersions[j] = instanceIds[i].minorVersion;
            }
            send(socket, idListMsg);
        }
    }
}

bool Server::checkFindGrants(pipc::network::Socket& socket,
                             VersionedServiceId versionedServiceId,
                             PendingRequestInstances::Iterator requestedVersionedInstanceIdsIt) const
{
    for (auto it = requestedVersionedInstanceIdsIt; it != requiredInstances_.getInvalidIterator(); ++it)
    {
        iam::FindGrantInfo grantInfo = {socket.getPeerUID(),
                                        it->value.instanceId,
                                        // clang-format off
                                        // coverity[autosar_cpp14_a4_7_1_violation] findService/startFindService is only for non implicit config, the needed serviceId here is always uint16_t.
                                        static_cast<uint16_t>(versionedServiceId.serviceId),
                                        // clang-format on
                                        binding_};
        if (!iamChecker_->isFindGranted(grantInfo))
        {
            return false;
        }
    }
    return true;
}

} // namespace sd
} // namespace com
