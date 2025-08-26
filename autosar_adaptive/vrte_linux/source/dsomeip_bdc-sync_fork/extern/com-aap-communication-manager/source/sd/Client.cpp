/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "sd/Client.hpp"

#include "com/ErrorHandler.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace sd
{
using Logger = com::utils::Logger;

Client::Client(FindServiceDispatcher& findServiceDispatcher,
               NetworkBindingEnum binding,
               pipc::transport::Port port,
               pipc::rte::IRuntime& runtime)
    : socket_(nullptr),
      port_(pipc::transport::MakePort(port)),
      runtime_(runtime),
      findServiceDispatcher_(findServiceDispatcher),
      lastFindServiceHandler_(),
      msgBuffer_(),
      replyBuffer_(),
      activeServiceHandleBuffer_(),
      replyReceivedSignal_(0, false),
      transactionMutex_(),
      expectedReply_(ServerMsgs::Type::kNone),
      remainingInstanceIds_(0U),
      binding_(binding)
{
}

Client::Client(FindServiceDispatcher& findServiceDispatcher, pipc::network::Socket& socket, pipc::transport::Port port)
    : Client(findServiceDispatcher, NetworkBindingEnum::IPC, port, pipc::rte::StandaloneRuntime::GetInstance())
{
    socket_ = &socket;
}

void Client::doRegistration()
{
    Logger::GetInstance().LogVerbose() << "Client doRegistration, port_: " << pipc::transport::GetPort(port_)
                                       << " binding_: " << static_cast<uint32_t>(binding_);
    auto ret = runtime_.getDispatcher().registerCbk(pipc::transport::GetPort(port_), Receive, *this);
    // Can only happen due to internal error
    if (ret != pipc::ReturnCode::kOk)
    {
        ErrorHandler::CriticalError("Could not register callback for ARA SD Client!");
    }
}

void Client::doUnregistration()
{
    Logger::GetInstance().LogVerbose() << "Client doUnregistration, port_: " << pipc::transport::GetPort(port_)
                                       << " binding_: " << static_cast<uint32_t>(binding_);
    runtime_.getDispatcher().unregisterCbk(pipc::transport::GetPort(port_));
}

/**
 * @brief Public member functions.
 */

Result<void> Client::registerSkeleton(const VersionedServiceId& versionedServiceId,
                                      const VersionedInstanceId& versionedInstanceId)
{
    Logger::GetInstance().LogVerbose() << "Client::registerSkeleton [versionedServiceId: "
                                       << versionedServiceId.serviceId << "," << versionedServiceId.majorVer
                                       << ", versionedInstanceId: "
                                       << static_cast<uint32_t>(versionedInstanceId.instanceId) << ","
                                       << versionedInstanceId.minorVersion << "] START";
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::RegisterServiceRequest>(port_,
                                                                              versionedServiceId,
                                                                              versionedInstanceId);
    ComErrc returnCode;
    {
        std::lock_guard<std::mutex> lk(transactionMutex_);
        expectedReply_ = ServerMsgs::Type::kRegisterServiceReply;
        send(msg);
        replyReceivedSignal_.wait();
        returnCode = replyBuffer_.msg.get<ServerMsgs::RegisterServiceReply>().returnCode;
    }

    Logger::GetInstance().LogVerbose() << "Client::registerSkeleton [versionedServiceId: "
                                       << versionedServiceId.serviceId << "," << versionedServiceId.majorVer
                                       << ", versionedInstanceIdentifier: "
                                       << static_cast<uint32_t>(versionedInstanceId.instanceId) << ","
                                       << versionedInstanceId.minorVersion
                                       << "] END, returnCode: " << static_cast<uint32_t>(returnCode);

    if (returnCode != ComErrc::kOk)
    {
        return Result<void>::FromError(returnCode);
    }
    return Result<void>::FromValue();
}

void Client::unregisterSkeleton(const VersionedServiceId& versionedServiceId,
                                const VersionedInstanceId& versionedInstanceId)
{
    Logger::GetInstance().LogVerbose() << "Client::unregisterSkeleton [versionedServiceId: "
                                       << versionedServiceId.serviceId << "," << versionedServiceId.majorVer
                                       << ", versionedInstanceIdentifier: "
                                       << static_cast<uint32_t>(versionedInstanceId.instanceId) << ","
                                       << versionedInstanceId.minorVersion << "]";
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::UnregisterServiceNotification>(port_,
                                                                                     versionedServiceId,
                                                                                     versionedInstanceId);
    send(msg);
}

Result<void> Client::registerProxy(const VersionedServiceId&, const VersionedInstanceId&)
{
    return Result<void>::FromValue();
}

void Client::offerService(const VersionedServiceId& versionedServiceId,
                          const VersionedInstanceId& versionedInstanceId)
{
    Logger::GetInstance().LogVerbose() << "Client::offerService [versionedServiceId: " << versionedServiceId.serviceId
                                       << "," << versionedServiceId.majorVer << ", versionedInstanceIdentifier: "
                                       << static_cast<uint32_t>(versionedInstanceId.instanceId) << ","
                                       << versionedInstanceId.minorVersion << "]";
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StartOfferServiceNotification>(port_,
                                                                                     versionedServiceId,
                                                                                     versionedInstanceId);
    send(msg);
}

void Client::stopOfferService(const VersionedServiceId& versionedServiceId,
                              const VersionedInstanceId& versionedInstanceId)
{
    Logger::GetInstance().LogVerbose() << "Client::stopOfferService [versionedServiceId: "
                                       << versionedServiceId.serviceId << "," << versionedServiceId.majorVer
                                       << ", versionedInstanceIdentifier: "
                                       << static_cast<uint32_t>(versionedInstanceId.instanceId) << ","
                                       << versionedInstanceId.minorVersion << "]";
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StopOfferServiceNotification>(port_,
                                                                                    versionedServiceId,
                                                                                    versionedInstanceId);
    send(msg);
}

void Client::stopFindService(FindServiceHandle findServiceHandle)
{
    Logger::GetInstance().LogVerbose() << "Client::stopFindService [handle id: "
                                       << static_cast<uint32_t>(findServiceHandle) << "]";
    if (findServiceDispatcher_.removeFindServiceHandler(findServiceHandle))
    {
        auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StopFindServiceNotification>(port_, findServiceHandle.id());
        send(msg);
    }
    else
    {
        Logger::GetInstance().LogError() << "Tried to remove non-existing findServiceHandle.";
    }
}

void Client::sdSync()
{
    auto msg = ClientMsgs::CreateDatagram<ClientMsgs::SyncIndication>(port_);
    std::lock_guard<std::mutex> lk(transactionMutex_);
    send(msg);
    replyReceivedSignal_.wait();
}

/**
 * @brief Private member functions.
 */

Result<ServiceHandleContainer> Client::findService(const VersionedServiceId& versionedServiceId,
                                                   const RequiredVersionedInstanceIdContainer& instanceIds)
{
    uint8_t remainingInstanceIds = static_cast<uint8_t>(instanceIds.size() - 1UL);
    auto msg                     = ClientMsgs::CreateDatagram<ClientMsgs::FindServiceRequest>(port_,
                                                                          versionedServiceId,
                                                                          instanceIds[0U],
                                                                          remainingInstanceIds);

    Logger::GetInstance().LogVerbose() << "Client::findService [versionedServiceId: " << versionedServiceId.serviceId
                                       << "," << versionedServiceId.majorVer << "] START";
    ServiceHandleContainer receivedServiceHandles;
    ComErrc returnCode;
    {
        std::lock_guard<std::mutex> lk(transactionMutex_);
        expectedReply_ = ServerMsgs::Type::kFindServiceReply;
        send(msg);
        sendRemainingInstanceIds(instanceIds);
        replyReceivedSignal_.wait();
        receivedServiceHandles = std::move(replyBuffer_.serviceHandles);
        replyBuffer_.serviceHandles.clear();
        returnCode = replyBuffer_.msg.get<ServerMsgs::FindServiceReply>().returnCode;
    }

    Logger::GetInstance().LogVerbose() << "Client::findService [versionedServiceId: " << versionedServiceId.serviceId
                                       << "," << versionedServiceId.majorVer
                                       << "] END, returnCode: " << static_cast<uint32_t>(returnCode);

    if (returnCode != ComErrc::kOk)
    {
        return Result<ServiceHandleContainer>::FromError(returnCode);
    }

    return receivedServiceHandles;
}

Result<FindServiceHandle> Client::startFindService(const FindServiceHandler& findServiceHandler,
                                                   const VersionedServiceId& versionedServiceId,
                                                   const RequiredVersionedInstanceIdContainer& instanceIds)
{
    uint8_t remainingInstanceIds = static_cast<uint8_t>(instanceIds.size() - 1UL);
    auto msg                     = ClientMsgs::CreateDatagram<ClientMsgs::StartFindServiceRequest>(port_,
                                                                               versionedServiceId,
                                                                               instanceIds[0U],
                                                                               remainingInstanceIds);

    Logger::GetInstance().LogVerbose() << "Client::startFindService [versionedServiceId: "
                                       << versionedServiceId.serviceId << "," << versionedServiceId.majorVer
                                       << "] START";
    ComErrc returnCode;
    FindServiceId findServiceId;
    {
        std::lock_guard<std::mutex> lk(transactionMutex_);
        lastFindServiceHandler_ = &findServiceHandler;
        expectedReply_          = ServerMsgs::Type::kStartFindServiceReply;
        send(msg);
        sendRemainingInstanceIds(instanceIds);
        replyReceivedSignal_.wait();
        auto& startFindServiceReply = replyBuffer_.msg.get<ServerMsgs::StartFindServiceReply>();
        returnCode                  = startFindServiceReply.returnCode;
        findServiceId               = startFindServiceReply.findServiceId;
    }

    Logger::GetInstance().LogVerbose() << "Client::startFindService [versionedServiceId: "
                                       << versionedServiceId.serviceId << "," << versionedServiceId.majorVer
                                       << "] END, returnCode: " << static_cast<uint32_t>(returnCode);

    if (returnCode != ComErrc::kOk)
    {
        return Result<FindServiceHandle>::FromError(returnCode);
    }

    return Result<FindServiceHandle>::FromValue(binding_, findServiceId);
}

void Client::Receive(Client& obj, pipc::network::Socket& socket, pipc::transport::Datagram<ServerMsg>* msg)
{
    obj.receive(socket, *msg);
}

inline void Client::receive(pipc::network::Socket& socket, pipc::transport::Datagram<ServerMsg>& msg)
{
    // Check the correct identity of the sender
    if (&socket != socket_)
    {
        Logger::GetInstance().LogError() << "Got SD message from invalid sender.";
        return;
    }

    auto& serverMsg = msg.payload();

    Logger::GetInstance().LogVerbose() << "Client::receive Message START, Id: " << serverMsg.index() << ".";

    switch (serverMsg.index())
    {
    case ServerMsgs::kRegisterServiceReply:
    {
        receiveRegisterServiceReply(serverMsg.get<ServerMsgs::RegisterServiceReply>());
        break;
    }
    case ServerMsgs::kFindServiceReply:
    {
        receiveFindServiceReply(serverMsg.get<ServerMsgs::FindServiceReply>());
        break;
    }
    case ServerMsgs::kStartFindServiceReply:
    {
        receiveStartFindServiceReply(serverMsg.get<ServerMsgs::StartFindServiceReply>());
        break;
    }
    case ServerMsgs::kFindServiceNotification:
    {
        receiveFindServiceNotification(serverMsg.get<ServerMsgs::FindServiceNotification>());
        break;
    }
    case ServerMsgs::kInstanceIdList:
    {
        receiveInstanceIdList(serverMsg.get<ServerMsgs::VersionedInstanceIdList>());
        break;
    }
    case ServerMsgs::kSyncAcknowledge:
    {
        receiveSyncAcknowledge();
        break;
    }
    default:
    {
        Logger::GetInstance().LogError() << "Unknown ServerMsg with index: " << static_cast<int>(serverMsg.index())
                                         << ".";
        break;
    }
    }

    Logger::GetInstance().LogVerbose() << "Client::receive Message END, Id: " << serverMsg.index() << ".";
}

inline void Client::receiveRegisterServiceReply(const ServerMsgs::RegisterServiceReply& msg)
{
    Logger::GetInstance().LogVerbose() << "Client::receiveRegisterServiceReply";

    if (expectedReply_ == ServerMsgs::Type::kRegisterServiceReply)
    {
        replyBuffer_.msg.emplace(msg);
        expectedReply_ = ServerMsgs::Type::kNone;
        replyReceivedSignal_.post();
    }
    else
    {
        Logger::GetInstance().LogError() << "Received unexpected RegisterServiceReply.";
    }
}

inline void Client::receiveFindServiceReply(const ServerMsgs::FindServiceReply& msg)
{
    Logger::GetInstance().LogVerbose() << "Client::receiveFindServiceReply";
    if (expectedReply_ == ServerMsgs::Type::kFindServiceReply)
    {
        replyBuffer_.msg.emplace(msg);
        expectedReply_ = ServerMsgs::Type::kNone;
        if (msg.instanceId != NO_INSTANCE_IDS)
        {
            replyBuffer_.serviceHandles.emplace_back(ServiceHandle{binding_, msg.instanceId, msg.minorVersion});
        }

        if (!msg.remainingInstanceIds)
        {
            replyReceivedSignal_.post();
        }
        else
        {
            remainingInstanceIds_      = msg.remainingInstanceIds;
            activeServiceHandleBuffer_ = &replyBuffer_.serviceHandles;
            msgBuffer_.msg.emplace(msg);
        }
    }
    else
    {
        Logger::GetInstance().LogError() << "Received unexpected FindServiceReply.";
    }
}

inline void Client::receiveStartFindServiceReply(const ServerMsgs::StartFindServiceReply& msg)
{
    Logger::GetInstance().LogVerbose() << "Client::receiveStartFindServiceReply";
    if (expectedReply_ == ServerMsgs::Type::kStartFindServiceReply)
    {
        replyBuffer_.msg.emplace(msg);
        expectedReply_ = ServerMsgs::Type::kNone;
        if (msg.returnCode == ComErrc::kOk)
        {
            findServiceDispatcher_.addFindServiceHandler(FindServiceHandle{binding_, msg.findServiceId},
                                                         *lastFindServiceHandler_);
        }
        replyReceivedSignal_.post();
    }
    else
    {
        Logger::GetInstance().LogError() << "Received unexpected StartFindServiceReply.";
    }
}

inline void Client::receiveFindServiceNotification(const ServerMsgs::FindServiceNotification& msg)
{
    Logger::GetInstance().LogVerbose() << "Client::receiveFindServiceNotification";
    if (msg.instanceId != NO_INSTANCE_IDS)
    {
        msgBuffer_.serviceHandles.emplace_back(ServiceHandle{binding_, msg.instanceId, msg.minorVersion});
    }

    if (!msg.remainingInstanceIds)
    {
        findServiceDispatcher_.addFindServiceInvocation(msgBuffer_.serviceHandles,
                                                        FindServiceHandle{binding_, msg.findServiceId});
    }
    else
    {
        remainingInstanceIds_      = msg.remainingInstanceIds;
        activeServiceHandleBuffer_ = &msgBuffer_.serviceHandles;
        msgBuffer_.msg.emplace(msg);
    }
}

inline void Client::receiveInstanceIdList(const ServerMsgs::VersionedInstanceIdList& msg)
{
    Logger::GetInstance().LogVerbose() << "Client::receiveInstanceIdList";
    if (remainingInstanceIds_)
    {
        size_t num = sizeof(msg.instanceIds) / sizeof(msg.instanceIds[0]);
        size_t n   = (remainingInstanceIds_ >= num) ? num : remainingInstanceIds_;
        for (size_t i = 0U; i < n; i++)
        {
            activeServiceHandleBuffer_->emplace_back(ServiceHandle{binding_, msg.instanceIds[i], msg.minorVersions[i]});
        }
        remainingInstanceIds_ = static_cast<uint8_t>(remainingInstanceIds_ - n);

        if (!remainingInstanceIds_)
        {
            if (msgBuffer_.msg.index() == ServerMsgs::kFindServiceReply)
            {
                replyReceivedSignal_.post();
            }
            else
            {
                auto& previousMsg = msgBuffer_.msg.get<ServerMsgs::FindServiceNotification>();
                findServiceDispatcher_.addFindServiceInvocation(*activeServiceHandleBuffer_,
                                                                FindServiceHandle{binding_, previousMsg.findServiceId});
            }
        }
    }
    else
    {
        Logger::GetInstance().LogError() << "Received unexpected InstanceIdList.";
    }
}

inline void Client::receiveSyncAcknowledge()
{
    replyReceivedSignal_.post();
}

void Client::send(pipc::transport::Datagram<ClientMsg>& msg)
{
    if (socket_->trySend(msg) != pipc::ReturnCode::kOk)
    {
        ErrorHandler::CriticalError("Could not send message to SD Server.");
    }
}

void Client::sendRemainingInstanceIds(const RequiredVersionedInstanceIdContainer& instanceIds)
{
    size_t remainingInstanceIds = instanceIds.size() - 1U;
    if (remainingInstanceIds)
    {
        size_t i = 1U;
        pipc::transport::Datagram<ClientMsg> idListMsg;
        idListMsg.header().dstPort = port_;
        auto& idListContent        = idListMsg.payload().template emplace<ClientMsgs::VersionedInstanceIdList>();
        size_t num                 = sizeof(idListContent.instanceIds) / sizeof(idListContent.instanceIds[0]);
        while (remainingInstanceIds >= num)
        {
            for (size_t j = 0U; j < num; j++, i++)
            {
                idListContent.instanceIds[j]              = instanceIds[i].instanceId;
                idListContent.minorVersions[j]            = instanceIds[i].minorVersion;
                idListContent.minimumMinorVersionFlags[j] = instanceIds[i].minimumMinorVersionFlag;
            }
            send(idListMsg);
            remainingInstanceIds -= num;
        }

        if (remainingInstanceIds)
        {
            for (size_t j = 0U; j < remainingInstanceIds; j++, i++)
            {
                idListContent.instanceIds[j]              = instanceIds[i].instanceId;
                idListContent.minorVersions[j]            = instanceIds[i].minorVersion;
                idListContent.minimumMinorVersionFlags[j] = instanceIds[i].minimumMinorVersionFlag;
            }
            send(idListMsg);
        }
    }
}

} // namespace sd
} // namespace com
