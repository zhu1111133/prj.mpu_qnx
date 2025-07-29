/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "sd/Server.hpp"

#include "com/ErrorHandler.hpp"
#include "sd/Config.hpp"

namespace com
{
namespace sd
{
using Logger = com::utils::Logger;

Server::Server(pipc::transport::Port port, pipc::rte::IRuntime& runtime)
    : runtime_(runtime),
      services_(),
      servicesMutex_(),
      pendingRequests_(),
      pendingRequestsMutex_(),
      txMutex_(),
      port_(pipc::transport::MakePort(port)),
      nextFindServiceId_(0U)
{
}

void Server::doRegistration()
{
    auto ret = runtime_.getDispatcher().registerCbk(pipc::transport::GetPort(port_), Receive, *this);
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

auto Server::getProviderId() -> const ProviderId&
{
    return ProviderIdIpc;
}

auto Server::getPort() const -> Port
{
    return pipc::transport::GetPort(port_);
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
    for (auto& item : services_)
    {
        auto& instances = item.second.instances;
        for (auto instance = instances.begin(); instance != instances.end();)
        {
            if (instance->socket == &socket)
            {
                if (instance->isOffered)
                {
                    instance->isOffered = false;
                    handleStopOffer(item.second, item.first, instance->versionedInstanceId);
                }
                instance = instances.erase(instance);
            }
            else
            {
                instance++;
            }
        }
    }
}

VersionedInstanceIdContainer Server::getAvailableInstanceIds(
    const VersionedServiceId& versionedServiceId,
    const RequiredVersionedInstanceIdContainer& requestedVersionedInstanceIds)
{
    VersionedInstanceIdContainer availableInstanceIds;
    {
        auto& service   = services_[versionedServiceId];
        auto& instances = service.instances;

        if (static_cast<InstanceId>(requestedVersionedInstanceIds[0U].instanceId) == ALL_INSTANCE_IDS)
        {
            for (auto& instance : instances)
            {
                if (instance.isOffered)
                {
                    availableInstanceIds.emplace_back(instance.versionedInstanceId);
                }
            }
        }
        else
        {
            for (auto& requestedVersionedInstanceId : requestedVersionedInstanceIds)
            {
                auto instance = service.find(requestedVersionedInstanceId.instanceId);
                if (instance != instances.end() && (instance->isOffered))
                {
                    availableInstanceIds.emplace_back(instance->versionedInstanceId);
                }
            }
        }
    }
    if (availableInstanceIds.empty())
    {
        availableInstanceIds.emplace_back(VersionedInstanceId{NO_INSTANCE_IDS, NO_MINOR_VERSION});
    }
    return availableInstanceIds;
}

void Server::Receive(Server& obj, pipc::network::Socket& socket, pipc::transport::Datagram<ClientMsg>* msg)
{
    obj.receive(socket, *msg);
}

inline void Server::receive(pipc::network::Socket& socket, pipc::transport::Datagram<ClientMsg>& msg)
{
    auto& clientMsg = msg.payload();

    Logger::GetInstance().LogVerbose() << "Server::receive Message START, Id: " << clientMsg.index() << ".";

    switch (clientMsg.index())
    {
    case ClientMsgs::kRegisterServiceRequest:
    {
        receiveRegisterServiceRequest(socket, clientMsg.get<ClientMsgs::RegisterServiceRequest>());
        break;
    }
    case ClientMsgs::kUnregisterServiceNotification:
    {
        receiveUnregisterServiceNotification(socket, clientMsg.get<ClientMsgs::UnregisterServiceNotification>());
        break;
    }
    case ClientMsgs::kStartOfferServiceNotification:
    {
        receiveStartOfferServiceNotification(socket, clientMsg.get<ClientMsgs::StartOfferServiceNotification>());
        break;
    }
    case ClientMsgs::kStopOfferServiceNotification:
    {
        receiveStopOfferServiceNotification(socket, clientMsg.get<ClientMsgs::StopOfferServiceNotification>());
        break;
    }
    case ClientMsgs::kFindServiceRequest:
    {
        receiveFindServiceRequest(socket, clientMsg.get<ClientMsgs::FindServiceRequest>());
        break;
    }
    case ClientMsgs::kStartFindServiceRequest:
    {
        receiveStartFindServiceRequest(socket, clientMsg.get<ClientMsgs::StartFindServiceRequest>());
        break;
    }
    case ClientMsgs::kStopFindServiceNotification:
    {
        receiveStopFindServiceNotification(socket, clientMsg.get<ClientMsgs::StopFindServiceNotification>());
        break;
    }
    case ClientMsgs::kVersionedInstanceIdList:
    {
        receiveInstanceIdList(socket, clientMsg.get<ClientMsgs::VersionedInstanceIdList>());
        break;
    }
    case ClientMsgs::kSyncIndication:
    {
        receiveSyncIndication(socket);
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
    auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::RegisterServiceReply>(port_, ComErrc::kNetworkBindingFailure);
    auto& replyContent = replyMsg.payload().get<ServerMsgs::RegisterServiceReply>();

    std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
    VersionedServiceId versionedServiceId{msg.serviceId, msg.majorVer};
    auto& service   = services_[versionedServiceId];
    auto& instances = service.instances;
    // Cannot register ALL_INSTANCE_IDS
    if (msg.instanceId != ALL_INSTANCE_IDS)
    {
        // The InstanceIdentifier shall be used for only one instance ([SWS_CM_10410])
        auto instance = service.find(msg.instanceId);
        if (instance == instances.end())
        {
            Logger::GetInstance().LogDebug()
                << "Registered ServiceId|MajorVer|MinorVer|InstanceId: " << msg.serviceId << "|" << msg.majorVer << "|"
                << msg.minorVer << "|" << msg.instanceId << ".";
            if (handleRegistration(versionedServiceId, VersionedInstanceId{msg.instanceId, msg.minorVer}))
            {
                instances.emplace_back(&socket, VersionedInstanceId{msg.instanceId, msg.minorVer}, false);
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
    auto& service   = services_[versionedServiceId];
    auto& instances = service.instances;
    auto instance   = service.find(msg.instanceId);
    if (instance == instances.end())
    {
        Logger::GetInstance().LogError() << "Received UnregisterServiceNotification for non-existing instance.";
        return;
    }
    if (instance->socket != &socket)
    {
        Logger::GetInstance().LogError() << "Received UnregisterServiceNotification from invalid sender.";
        return;
    }
    if (instance->isOffered)
    {
        instance->isOffered = false;
        handleStopOffer(service, versionedServiceId, VersionedInstanceId{msg.instanceId, msg.minorVer});
    }

    instances.erase(instance);
}

inline void Server::receiveStartOfferServiceNotification(pipc::network::Socket& socket,
                                                         const ClientMsgs::StartOfferServiceNotification& msg)
{
    Logger::GetInstance().LogVerbose()
        << "Received StartOfferServiceNotification for ServiceId|MajorVer|MinorVer|InstanceId: " << msg.serviceId << "|"
        << msg.majorVer << "|" << msg.minorVer << "|" << msg.instanceId << ".";
    std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
    VersionedServiceId versionedServiceId{msg.serviceId, msg.majorVer};
    auto& service   = services_[versionedServiceId];
    auto& instances = service.instances;
    auto instance   = service.find(msg.instanceId);
    if (instance == instances.end())
    {
        Logger::GetInstance().LogError() << "Received StartOfferServiceNotification for non-existing instance.";
        return;
    }
    if (instance->socket != &socket)
    {
        Logger::GetInstance().LogError() << "Received StartOfferServiceNotification from invalid sender.";
        return;
    }
    if (!instance->isOffered)
    {
        instance->isOffered = true;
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
    auto& service   = services_[versionedServiceId];
    auto& instances = service.instances;
    auto instance   = service.find(msg.instanceId);
    if (instance == instances.end())
    {
        Logger::GetInstance().LogError() << "Received StopOfferServiceNotification for non-existing instance.";
        return;
    }
    if (instance->socket != &socket)
    {
        Logger::GetInstance().LogError() << "Received StopOfferServiceNotification from invalid sender.";
        return;
    }
    if (instance->isOffered)
    {
        instance->isOffered = false;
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
        sendFindServiceReply(socket,
                             VersionedServiceId{msg.serviceId, msg.majorVer},
                             {RequiredVersionedInstanceId{msg.instanceId, msg.minorVer, msg.minimumMinorVersionFlag}});
    }
    // We have to buffer the request and wait for further messages
    else
    {
        std::lock_guard<std::mutex> lk(pendingRequestsMutex_);
        pendingRequests_.addOrReplace(socket, msg);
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
        RequiredVersionedInstanceIdContainer instanceIds{{msg.instanceId, msg.minorVer, msg.minimumMinorVersionFlag}};
        sendStartFindServiceReply(socket, VersionedServiceId{msg.serviceId, msg.majorVer}, instanceIds);
    }
    // We have to buffer the request and wait for further messages
    else
    {
        std::lock_guard<std::mutex> lk(pendingRequestsMutex_);
        pendingRequests_.addOrReplace(socket, msg);
    }
}

inline void Server::receiveStopFindServiceNotification(pipc::network::Socket& socket,
                                                       const ClientMsgs::StopFindServiceNotification& msg)
{
    // As there is no mapping from findServiceId to some entry,
    // we need to iterate through everything until we find it
    std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
    for (auto& item : services_)
    {
        auto& service = item.second;

        for (auto allInstanceRequester = service.allInstanceRequesters.begin();
             allInstanceRequester != service.allInstanceRequesters.end();
             allInstanceRequester++)
        {
            if (allInstanceRequester->findServiceId == msg.findServiceId)
            {
                if (allInstanceRequester->socket != &socket)
                {
                    Logger::GetInstance().LogError() << "Received StopFindServiceNotification from invalid sender.";
                    return;
                }
                service.allInstanceRequesters.erase(allInstanceRequester);
                return;
            }
        }

        for (auto someInstanceRequester = service.someInstanceRequesters.begin();
             someInstanceRequester != service.someInstanceRequesters.end();
             someInstanceRequester++)
        {
            if (someInstanceRequester->findServiceId == msg.findServiceId)
            {
                if (someInstanceRequester->socket != &socket)
                {
                    Logger::GetInstance().LogError() << "Received StopFindServiceNotification from invalid sender.";
                    return;
                }
                service.someInstanceRequesters.erase(someInstanceRequester);
                return;
            }
        }
    }
    Logger::GetInstance().LogError() << "Received StopFindServiceNotification with invalid findServiceId.";
}

inline void Server::receiveInstanceIdList(pipc::network::Socket& socket, const ClientMsgs::VersionedInstanceIdList& msg)
{
    std::lock_guard<std::mutex> lk(pendingRequestsMutex_);
    auto request = pendingRequests_.find(socket);
    if (request == pendingRequests_.items.end())
    {
        Logger::GetInstance().LogError() << "Received unexpected InstanceIdList.";
        return;
    }

    auto& remainingInstanceIds = request->remainingInstanceIds;
    size_t num                 = sizeof(msg.instanceIds) / sizeof(msg.instanceIds[0]);
    size_t n                   = (remainingInstanceIds >= num) ? num : remainingInstanceIds;
    for (size_t i = 0UL; i < n; i++)
    {
        request->requestedInstanceIds.emplace_back(
            RequiredVersionedInstanceId{msg.instanceIds[i], msg.minorVersions[i], msg.minimumMinorVersionFlags[i]});
    }
    remainingInstanceIds = static_cast<uint8_t>(remainingInstanceIds - n);

    if (!remainingInstanceIds)
    {
        if (request->msg.index() == ClientMsgs::kFindServiceRequest)
        {
            auto& previousMsg = request->msg.get<ClientMsgs::FindServiceRequest>();
            sendFindServiceReply(socket,
                                 VersionedServiceId{previousMsg.serviceId, previousMsg.majorVer},
                                 request->requestedInstanceIds);
        }
        else
        {
            auto& previousMsg = request->msg.get<ClientMsgs::StartFindServiceRequest>();
            sendStartFindServiceReply(socket,
                                      VersionedServiceId{previousMsg.serviceId, previousMsg.majorVer},
                                      request->requestedInstanceIds);
        }
        pendingRequests_.items.erase(request);
    }
}

void Server::receiveSyncIndication(pipc::network::Socket& socket)
{
    auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::SyncAcknowledge>(port_);
    send(socket, replyMsg);
}

bool Server::handleRegistration(VersionedServiceId&, VersionedInstanceId)
{
    // Nothing additional to do
    return true;
}

void Server::handleStartOffer(const ServiceInfo& service,
                              const VersionedServiceId& versionedServiceId,
                              VersionedInstanceId instanceId)
{
    handleFindServiceNotifications(service, versionedServiceId, instanceId.instanceId);
}

void Server::handleStopOffer(const ServiceInfo& service,
                             const VersionedServiceId& versionedServiceId,
                             VersionedInstanceId instanceId)
{
    handleFindServiceNotifications(service, versionedServiceId, instanceId.instanceId);
}

void Server::handleFindServiceNotifications(const ServiceInfo& service,
                                            const VersionedServiceId& versionedServiceId,
                                            InstanceId changedInstanceId)
{
    // For requesters of a subset we need to check whether the changed instanceId
    // affects the requester
    for (auto someInstanceRequester = service.someInstanceRequesters.begin();
         someInstanceRequester != service.someInstanceRequesters.end();
         someInstanceRequester++)
    {
        if (someInstanceRequester->requests(changedInstanceId))
        {
            // HINT: This function is already called under lock of servicesMutex_
            auto availableInstanceIds = getAvailableInstanceIds(versionedServiceId, someInstanceRequester->instanceIds);
            auto notifyMsg
                = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceNotification>(port_,
                                                                                  availableInstanceIds[0U].instanceId,
                                                                                  availableInstanceIds[0U].minorVersion,
                                                                                  someInstanceRequester->findServiceId,
                                                                                  static_cast<uint8_t>(
                                                                                      availableInstanceIds.size() - 1U));
            {
                std::lock_guard<std::mutex> lk(txMutex_);
                send(*someInstanceRequester->socket, notifyMsg);
                sendRemainingInstanceIds(*someInstanceRequester->socket, availableInstanceIds);
            }
        }
    }

    if (service.allInstanceRequesters.size() == 0UL)
    {
        return;
    }

    // For requesters of all instances we can simply send the current list
    // HINT: This function is already called under lock of servicesMutex
    auto availableInstanceIds = getAvailableInstanceIds(
        versionedServiceId,
        {RequiredVersionedInstanceId{ALL_INSTANCE_IDS,
                                     service.allInstanceRequesters.begin()->minorVersion,
                                     service.allInstanceRequesters.begin()->minimumMinorVersionFlag}});
    for (auto allInstanceRequester = service.allInstanceRequesters.begin();
         allInstanceRequester != service.allInstanceRequesters.end();
         allInstanceRequester++)
    {
        auto notifyMsg
            = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceNotification>(port_,
                                                                              availableInstanceIds[0U].instanceId,
                                                                              availableInstanceIds[0U].minorVersion,
                                                                              allInstanceRequester->findServiceId,
                                                                              static_cast<uint8_t>(
                                                                                  availableInstanceIds.size() - 1U));
        {
            std::lock_guard<std::mutex> lk(txMutex_);
            send(*allInstanceRequester->socket, notifyMsg);
            sendRemainingInstanceIds(*allInstanceRequester->socket, availableInstanceIds);
        }
    }
}

void Server::sendFindServiceReply(pipc::network::Socket& socket,
                                  const VersionedServiceId& versionedServiceId,
                                  const RequiredVersionedInstanceIdContainer& requestedVersionedInstanceId)
{
    VersionedInstanceIdContainer availableInstanceIds;
    {
        std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
        availableInstanceIds = getAvailableInstanceIds(versionedServiceId, requestedVersionedInstanceId);
    }
    auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceReply>(port_,
                                                                             ComErrc::kOk,
                                                                             availableInstanceIds[0U].instanceId,
                                                                             availableInstanceIds[0U].minorVersion,
                                                                             static_cast<uint8_t>(
                                                                                 availableInstanceIds.size() - 1U));
    {
        std::lock_guard<std::mutex> lk(txMutex_);
        send(socket, replyMsg);
        sendRemainingInstanceIds(socket, availableInstanceIds);
    }
}

void Server::sendStartFindServiceReply(pipc::network::Socket& socket,
                                       const VersionedServiceId& versionedServiceId,
                                       RequiredVersionedInstanceIdContainer& requestedVersionedInstanceId)
{
    auto findServiceId = nextFindServiceId_++;

    // Get the initial list of available services and store the requester for availability updates
    // HINT: addRequester needs to be called last, as requestedVersionedInstanceId is consumed by this function
    VersionedInstanceIdContainer availableInstanceIds;
    {
        // TODO: Do we need to send everything under lock?
        // A concurrent disconnect might lead to message order reversal for the requester
        std::lock_guard<std::recursive_mutex> lk(servicesMutex_);
        availableInstanceIds = getAvailableInstanceIds(versionedServiceId, requestedVersionedInstanceId);
        services_[versionedServiceId].addRequester(socket, requestedVersionedInstanceId, findServiceId);
    }

    // Send the reply to StartFindService first and then the notification with the initial list
    {
        auto replyMsg = ServerMsgs::CreateDatagram<ServerMsgs::StartFindServiceReply>(port_,
                                                                                      ComErrc::kOk,
                                                                                      findServiceId);
        send(socket, replyMsg);
    }
    {
        std::lock_guard<std::mutex> lk(txMutex_);
        auto replyMsg
            = ServerMsgs::CreateDatagram<ServerMsgs::FindServiceNotification>(port_,
                                                                              availableInstanceIds[0U].instanceId,
                                                                              availableInstanceIds[0U].minorVersion,
                                                                              findServiceId,
                                                                              static_cast<uint8_t>(
                                                                                  availableInstanceIds.size() - 1U));
        send(socket, replyMsg);
        sendRemainingInstanceIds(socket, availableInstanceIds);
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

void Server::sendRemainingInstanceIds(pipc::network::Socket& socket, const VersionedInstanceIdContainer& instanceIds)
{
    size_t remainingInstanceIds = instanceIds.size() - 1U;
    if (remainingInstanceIds)
    {
        size_t i = 1U;
        pipc::transport::Datagram<ServerMsg> idListMsg;
        idListMsg.header().dstPort = port_;
        auto& idListContent        = idListMsg.payload().template emplace<ServerMsgs::VersionedInstanceIdList>();
        size_t num                 = sizeof(idListContent.instanceIds) / sizeof(idListContent.instanceIds[0]);
        while (remainingInstanceIds >= num)
        {
            for (size_t j = 0UL; j < num; j++, i++)
            {
                idListContent.instanceIds[j]   = instanceIds[i].instanceId;
                idListContent.minorVersions[j] = instanceIds[i].minorVersion;
            }
            send(socket, idListMsg);
            remainingInstanceIds -= num;
        }
        if (remainingInstanceIds)
        {
            for (size_t j = 0UL; j < remainingInstanceIds; j++, i++)
            {
                idListContent.instanceIds[j]   = instanceIds[i].instanceId;
                idListContent.minorVersions[j] = instanceIds[i].minorVersion;
            }
            send(socket, idListMsg);
        }
    }
}

} // namespace sd
} // namespace com
