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

#include "sd/Client.hpp"

#include "com/ErrorHandler.hpp"
#include "com/Types.hpp"
#include "sd/IRuntime.hpp"
#include "utils/Logger.hpp"

#include <cstdint>

namespace com
{
namespace sd
{
using Logger = com::utils::Logger;

// Rationale for RULECHECKER_comment check_max_parameters below:
// - Parameters are unrelated, so one cannot use a meaningful parameter-object.
// - Parameters 'findServiceDispatcher' and 'runtime' are references needed for instantiating the class, so
//   builder-pattern or named-parameter-pattern is not feasible.
// - Parameters 'binding' and 'port' are not meant to be changed, so removing from constructor parameter list
//   and adding a setter is not a viable option.
// clang-format off
/* RULECHECKER_comment(3, 19, check_union_object, "Union is used for achieving desired behavior.", true); */
// RULECHECKER_comment(2, 4, check_max_parameters, "Constructor of the Client class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on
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
// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Constructor of the Client class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on
Client::Client(FindServiceDispatcher& findServiceDispatcher,
               pipc::network::Socket& socket,
               NetworkBindingEnum binding,
               pipc::transport::Port port)
    : Client(findServiceDispatcher, binding, port, pipc::rte::StandaloneRuntime::GetInstance())
{
    socket_ = &socket;
}

void Client::doRegistration()
{
    Logger::GetInstance().LogVerbose() << "Client doRegistration, port_: " << pipc::transport::GetPort(port_)
                                       << " binding_: " << static_cast<uint32_t>(binding_);
    auto callback{pipc::rte::IRuntime::MsgDispatcher::CallbackType::create<decltype(&Receive), &Receive>(*this)};
    auto ret{runtime_.getDispatcher().registerCbk(pipc::transport::GetPort(port_), callback)};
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

Result<void> Client::registerSkeleton(VersionedServiceId versionedServiceId, VersionedInstanceId versionedInstanceId)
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

void Client::unregisterSkeleton(VersionedServiceId versionedServiceId, VersionedInstanceId versionedInstanceId)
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

Result<void> Client::registerProxy(VersionedServiceId, VersionedInstanceId)
{
    return Result<void>::FromValue();
}

void Client::offerService(VersionedServiceId versionedServiceId, VersionedInstanceId versionedInstanceId)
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

void Client::stopOfferService(VersionedServiceId versionedServiceId, VersionedInstanceId versionedInstanceId)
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
                                       << static_cast<uint32_t>(findServiceHandle.id(binding_)) << "]";
    if (findServiceDispatcher_.removeFindServiceHandler(
            FindServiceDispatcherId{binding_, findServiceHandle.id(binding_)}))
    {
        auto msg = ClientMsgs::CreateDatagram<ClientMsgs::StopFindServiceNotification>(port_,
                                                                                       findServiceHandle.id(binding_));
        send(msg);
    }
    else
    {
        Logger::GetInstance().LogError() << "Tried to remove non-existing findServiceHandle.";
    }
}

void Client::sdSync()
{
    auto msg{ClientMsgs::CreateDatagram<ClientMsgs::SyncIndication>(port_)};
    std::lock_guard<std::mutex> lk(transactionMutex_);
    send(msg);
    replyReceivedSignal_.wait();
}

/**
 * @brief Private member functions.
 */

Result<ServiceHandleContainer> Client::findService(VersionedServiceId versionedServiceId,
                                                   const RequiredVersionedInstanceIdContainer& instanceIds)
{
    Logger::GetInstance().LogVerbose() << "Client::findService [versionedServiceId: " << versionedServiceId.serviceId
                                       << "," << versionedServiceId.majorVer << "] START";

    size_t instanceIdsSize{instanceIds.size()};
    if ((instanceIdsSize == 0UL) || (std::numeric_limits<uint8_t>::max() < (instanceIdsSize - 1UL)))
    {
        Logger::GetInstance().LogError() << "the value of instanceIdsSize(" << instanceIdsSize << ") is invalid";
        return Result<ServiceHandleContainer>::FromError(ComErrc::kNetworkBindingFailure);
    }

    uint8_t remainingInstanceIds{static_cast<uint8_t>(instanceIdsSize - 1UL)};
    auto msg                     = ClientMsgs::CreateDatagram<ClientMsgs::FindServiceRequest>(port_,
                                                                          versionedServiceId,
                                                                          instanceIds[0U],
                                                                          remainingInstanceIds);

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

Result<void> Client::checkProxyGrant(ServiceId serviceId, InstanceId instanceId)
{
    auto msg{ClientMsgs::CreateDatagram<ClientMsgs::CheckProxyGrant>(port_, serviceId, instanceId)};

    ComErrc returnCode;
    Logger::GetInstance().LogVerbose() << "Client::checkProxyGrant [serviceId|instanceId: " << serviceId << "|"
                                       << instanceId << "] START";
    {
        std::lock_guard<std::mutex> lk(transactionMutex_);
        expectedReply_ = ServerMsgs::Type::kCheckProxyGrantReply;
        send(msg);
        replyReceivedSignal_.wait();
        returnCode = replyBuffer_.msg.get<ServerMsgs::CheckProxyGrantReply>().returnCode;
    }

    Logger::GetInstance().LogVerbose() << "Client::checkProxyGrant [serviceId: " << serviceId << "|" << instanceId
                                       << "] END, returnCode: " << static_cast<uint32_t>(returnCode);

    if (returnCode != ComErrc::kOk)
    {
        return Result<void>::FromError(returnCode);
    }

    return Result<void>::FromValue();
}

Result<FindServiceId> Client::startFindService(const FindServiceHandler& findServiceHandler,
                                               VersionedServiceId versionedServiceId,
                                               const RequiredVersionedInstanceIdContainer& instanceIds)
{
    Logger::GetInstance().LogVerbose() << "Client::startFindService [versionedServiceId: "
                                       << versionedServiceId.serviceId << "," << versionedServiceId.majorVer
                                       << "] START";

    size_t instanceIdsSize{instanceIds.size()};
    if ((instanceIdsSize == 0UL) || (std::numeric_limits<uint8_t>::max() < (instanceIdsSize - 1UL)))
    {
        Logger::GetInstance().LogError() << "the value of instanceIdsSize(" << instanceIdsSize << ") is invalid";
        return Result<FindServiceId>::FromError(ComErrc::kNetworkBindingFailure);
    }

    uint8_t remainingInstanceIds{static_cast<uint8_t>(instanceIdsSize - 1UL)};
    auto msg                     = ClientMsgs::CreateDatagram<ClientMsgs::StartFindServiceRequest>(port_,
                                                                               versionedServiceId,
                                                                               instanceIds[0U],
                                                                               remainingInstanceIds);

    ComErrc returnCode;
    // clang-format off
    /* RULECHECKER_comment(2, 12, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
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
    // clang-format off
    /* RULECHECKER_comment(4, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    if (returnCode != ComErrc::kOk)
    {
        return Result<FindServiceId>::FromError(returnCode);
    }

    // clang-format off
    /* RULECHECKER_comment(2, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    return Result<FindServiceId>::FromValue(findServiceId);
}

void Client::Receive(Client& obj, pipc::network::Socket& socket, pipc::transport::Datagram<ServerMsg>& msg)
{
    obj.receive(socket, msg);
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

    ServerMsgs::Type type{static_cast<ServerMsgs::Type>(serverMsg.index())};
    switch (type)
    {
    case ServerMsgs::Type::kRegisterServiceReply:
    {
        receiveRegisterServiceReply(serverMsg.get<ServerMsgs::RegisterServiceReply>());
        break;
    }
    case ServerMsgs::Type::kFindServiceReply:
    {
        receiveFindServiceReply(serverMsg.get<ServerMsgs::FindServiceReply>());
        break;
    }
    case ServerMsgs::Type::kStartFindServiceReply:
    {
        receiveStartFindServiceReply(serverMsg.get<ServerMsgs::StartFindServiceReply>());
        break;
    }
    case ServerMsgs::Type::kFindServiceNotification:
    {
        receiveFindServiceNotification(serverMsg.get<ServerMsgs::FindServiceNotification>());
        break;
    }
    case ServerMsgs::Type::kInstanceIdList:
    {
        receiveInstanceIdList(serverMsg.get<ServerMsgs::VersionedInstanceIdList>());
        break;
    }
    case ServerMsgs::Type::kSyncAcknowledge:
    {
        receiveSyncAcknowledge();
        break;
    }
    case ServerMsgs::Type::kCheckProxyGrantReply:
    {
        receiveCheckProxyGrantReply(serverMsg.get<ServerMsgs::CheckProxyGrantReply>());
        break;
    }
    case ServerMsgs::Type::kNone:
    default:
    {
        Logger::GetInstance().LogError() << "Unknown ServerMsg with index: " << static_cast<int>(serverMsg.index())
                                         << ".";
        break;
    }
    }

    Logger::GetInstance().LogVerbose() << "Client::receive Message END, Id: " << serverMsg.index() << ".";
}

inline void Client::receiveRegisterServiceReply(ServerMsgs::RegisterServiceReply msg)
{
    Logger::GetInstance().LogVerbose() << "Client::receiveRegisterServiceReply";

    if (expectedReply_ == ServerMsgs::Type::kRegisterServiceReply)
    {
        static_cast<void>(replyBuffer_.msg.emplace(msg));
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
        static_cast<void>(replyBuffer_.msg.emplace(msg));
        expectedReply_ = ServerMsgs::Type::kNone;
        if (msg.instanceId != NO_INSTANCE_IDS)
        {
            replyBuffer_.serviceHandles.emplace_back(ServiceHandle{binding_,
                                                                   msg.instanceId,
                                                                   static_cast<uint16_t>(msg.serviceId & 0xFFFFU),
                                                                   msg.minorVersion});
        }

        if (!msg.remainingInstanceIds)
        {
            replyReceivedSignal_.post();
        }
        else
        {
            remainingInstanceIds_      = msg.remainingInstanceIds;
            activeServiceHandleBuffer_ = &replyBuffer_.serviceHandles;
            static_cast<void>(msgBuffer_.msg.emplace(msg));
        }
    }
    else
    {
        Logger::GetInstance().LogError() << "Received unexpected FindServiceReply.";
    }
}

// clang-format off
/* RULECHECKER_comment(2, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
// clang-format on
inline void Client::receiveStartFindServiceReply(ServerMsgs::StartFindServiceReply msg)
{
    Logger::GetInstance().LogVerbose() << "Client::receiveStartFindServiceReply";
    if (expectedReply_ == ServerMsgs::Type::kStartFindServiceReply)
    {
        static_cast<void>(replyBuffer_.msg.emplace(msg));
        expectedReply_ = ServerMsgs::Type::kNone;
        if (msg.returnCode == ComErrc::kOk)
        {
            // clang-format off
            /* RULECHECKER_comment(2, 2, check_union_object, "Union is used for achieving desired behavior.", true); */
            // clang-format on
            findServiceDispatcher_.addFindServiceHandler(FindServiceDispatcherId{binding_, msg.findServiceId},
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
        msgBuffer_.serviceHandles.emplace_back(
            ServiceHandle{binding_, msg.instanceId, static_cast<uint16_t>(msg.serviceId & 0xFFFFU), msg.minorVersion});
    }

    if (!msg.remainingInstanceIds)
    {
        findServiceDispatcher_.addFindServiceInvocation(msgBuffer_.serviceHandles,
                                                        FindServiceDispatcherId{binding_, msg.findServiceId});
    }
    else
    {
        remainingInstanceIds_      = msg.remainingInstanceIds;
        activeServiceHandleBuffer_ = &msgBuffer_.serviceHandles;
        static_cast<void>(msgBuffer_.msg.emplace(msg));
    }
}

inline void Client::receiveInstanceIdList(const ServerMsgs::VersionedInstanceIdList& msg)
{
    Logger::GetInstance().LogVerbose() << "Client::receiveInstanceIdList";
    if (remainingInstanceIds_ != 0U)
    {
        auto serviceId{activeServiceHandleBuffer_->at(0U).GetInstanceId().getServiceId()};
        uint8_t num{static_cast<uint8_t>(sizeof(msg.instanceIds) / sizeof(msg.instanceIds[0]))};
        uint8_t n{(remainingInstanceIds_ >= num) ? num : remainingInstanceIds_};
        for (uint8_t i = 0U; i < n; i++)
        {
            activeServiceHandleBuffer_->emplace_back(
                ServiceHandle{binding_, msg.instanceIds[i], serviceId, msg.minorVersions[i]});
        }

        remainingInstanceIds_ = static_cast<uint8_t>(remainingInstanceIds_ - n);

        if (!remainingInstanceIds_)
        {
            if (msgBuffer_.msg.index() == static_cast<uint8_t>(ServerMsgs::Type::kFindServiceReply))
            {
                replyReceivedSignal_.post();
            }
            else
            {
                auto& previousMsg = msgBuffer_.msg.get<ServerMsgs::FindServiceNotification>();
                findServiceDispatcher_.addFindServiceInvocation(*activeServiceHandleBuffer_,
                                                                FindServiceDispatcherId{binding_,
                                                                                        previousMsg.findServiceId});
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

inline void Client::receiveCheckProxyGrantReply(const ServerMsgs::CheckProxyGrantReply& msg)
{
    Logger::GetInstance().LogVerbose() << "Client::receiveCheckProxyGrantReply";
    if (expectedReply_ == ServerMsgs::Type::kCheckProxyGrantReply)
    {
        static_cast<void>(replyBuffer_.msg.emplace(msg));
        expectedReply_ = ServerMsgs::Type::kNone;
        replyReceivedSignal_.post();
    }
    else
    {
        Logger::GetInstance().LogError() << "Received unexpected CheckProxyGrantReply.";
    }
}

/* RULECHECKER_comment(1, 1, check_member_function_missing_const, "the state of the object is changed", true_no_defect) */
void Client::send(pipc::transport::Datagram<ClientMsg>& msg)
{
    if (socket_ == nullptr)
    {
        ErrorHandler::CriticalError("Socket was not assigned.");
    }

    if (socket_->trySend(msg) != pipc::ReturnCode::kOk)
    {
        ErrorHandler::CriticalError("Could not send message to SD Server.");
    }
}

void Client::sendRemainingInstanceIds(const RequiredVersionedInstanceIdContainer& instanceIds)
{
    size_t remainingInstanceIds{instanceIds.size() - 1U};
    if (remainingInstanceIds != 0U)
    {
        size_t i{1U};
        pipc::transport::Datagram<ClientMsg> idListMsg;
        idListMsg.header().dstPort = port_;
        auto& idListContent        = idListMsg.payload().template emplace<ClientMsgs::VersionedInstanceIdList>();
        size_t num{sizeof(idListContent.instanceIds) / sizeof(idListContent.instanceIds[0])};
        while (remainingInstanceIds >= num)
        {
            for (size_t j = 0U; (j < num) && (i < instanceIds.size()); j++, i++)
            {
                idListContent.instanceIds[j]              = instanceIds[i].instanceId;
                idListContent.minorVersions[j]            = instanceIds[i].minorVersion;
                idListContent.minimumMinorVersionFlags[j] = instanceIds[i].minimumMinorVersionFlag;
            }
            send(idListMsg);
            remainingInstanceIds -= num;
        }

        if (remainingInstanceIds != 0U)
        {
            for (size_t j = 0U; (j < remainingInstanceIds) && (i < instanceIds.size()); j++, i++)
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
