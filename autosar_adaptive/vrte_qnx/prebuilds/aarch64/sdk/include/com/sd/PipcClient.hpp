//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2022-2025 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

#ifndef COM_SD_PIPCCLIENT_HPP
#define COM_SD_PIPCCLIENT_HPP

#include "IClient.hpp"
#include "ClientMsg.hpp"
#include "ServerMsg.hpp"
#include "com/Types.hpp"
#include "pipc/rte/StandaloneRuntime.hpp"
#include "pipc/utils/Semaphore.hpp"
#include "sd/FindServiceDispatcher.hpp"

#include <cstdint>

namespace com
{
namespace sd
{
/**
 * @brief Implementation for ARA SD with IPC deployments.
 *
 * This implementation realizes the Client side of the ARA SD protocol via PIPC & PIMP Sockets.
 * It is directly utilized for IPC deployments, in which case the ARA SD Server lies with in
 * the com daemon and is always available.
 *
 * @todo
 * Add the IApp interface, we need it for handling SocketOfflineNotification.
 */
class PipcClient : public IClient
{
protected:
    /** @brief Protected constructor for inheriting classes. */
    PipcClient(FindServiceDispatcher& findServiceDispatcher,
               NetworkBindingEnum binding,
               pipc::transport::Port port,
               pipc::rte::IRuntime& runtime);

public:
    /** @brief Constructor with registration at the pipc Runtime. */
    PipcClient(FindServiceDispatcher& findServiceDispatcher,
               pipc::network::Socket& socket,
               NetworkBindingEnum binding,
               pipc::transport::Port port);

    /**
     * @brief Do a registration at the pipc runtime.
     */
    void sendRegistrationMessage();

    /**
     * @brief Do an unregistration at the pipc runtime.
     */
    void sendUnregistrationMessage();

    /**
     * @brief Register a skeleton.
     *
     * @param versionedServiceId
     * @param versionedInstanceId
     * @return Result<void> Whether the registration was successful.
     */
    Result<void> sendRegisterSkeletonMessage(VersionedServiceId versionedServiceId, VersionedInstanceId versionedInstanceId);

    /**
     * @brief Unregister a skeleton.
     *
     * @param versionedServiceId
     * @param versionedInstanceId
     */
    void sendUnregisterSkeletonMessage(VersionedServiceId versionedServiceId, VersionedInstanceId versionedInstanceId);

    /**
     * @brief Register a proxy.
     *
     * @remark Stub for future implementations
     *
     * @param versionedServiceId
     * @param versionedInstanceId
     * @return Result<void> Whether the registration was successful.
     */
    static Result<void> sendRegisterProxyMessage(VersionedServiceId versionedServiceId, VersionedInstanceId versionedInstanceId);

    /**
     * @brief Start offering a service.
     *
     * @param versionedServiceId
     * @param versionedInstanceId
     */
    void sendOfferServiceMessage(VersionedServiceId versionedServiceId, VersionedInstanceId versionedInstanceId);

    /**
     * @brief Stop offering a service.
     *
     * @param versionedServiceId
     * @param versionedInstanceId
     */
    void sendStopOfferServiceMessage(VersionedServiceId versionedServiceId, VersionedInstanceId versionedInstanceId);

    /**
     * @brief Request FindService with an RequiredVersionedInstanceIdContainer.
     *
     * @param versionedServiceId
     * @param requiredInstanceIds
     * @return Result<ServiceHandleContainer> Returned service handles.
     */
    Result<ServiceHandleContainer> sendFindServiceMessage(VersionedServiceId versionedServiceId,
                                                          const RequiredVersionedInstanceIdContainer& requiredInstanceIds);

    /**
     * @brief Request StartFindService with a RequiredVersionedInstanceIdContainer.
     *
     * @param findServiceHandler
     * @param versionedServiceId
     * @param requiredInstanceIds
     * @return Result<FindServiceHandle> The received find service handle.
     */
    Result<FindServiceId> sendStartFindServiceMessage(const FindServiceHandler& findServiceHandler,
                                                     VersionedServiceId versionedServiceId,
                                                     const RequiredVersionedInstanceIdContainer& requiredInstanceIds);

    /**
     * @brief Stop finding a service.
     *
     * @param findServiceHandle
     */
    void sendStopFindServiceMessage(FindServiceHandle findServiceHandle);

    /**
     * @brief Synchronize with a SD synchronization.
     *
     * The SD synchronization sets up a synchronization point with the server
     * and waits for it to acknowledge the synchronization.
     * This mechanism can be used to reduce backpressure on the SD socket.
     */
    void sendSdSyncMessage();

    /**
     * @brief IAM check to tell if the User is granted access for creating a Proxy.
     *
     * @param serviceId
     * @param instanceId
     * @return Result<void> returns kGrantEnforcementError if "Find" was not granted, otherwise reutrns void.
     */
    Result<void> sendCheckProxyGrantMessage(ServiceId serviceId, InstanceId instanceId);

protected:
    /**
     * @brief A buffer for storing received messages and instance lists from the Server.
     *
     * Requests are transmitted in a sender context, received in a receiver context
     * and eventually evaluated in the sender context.
     * A safe evaluation without overrides of received replies is ensured via a transaction mutex,
     * which protects the request-reply transaction to the server.
     *
     * However, pending notifications might already be present in the socket and require processing before the reply of
     * a request can be received. Using the transaction mutex would result in a deadlock, thus we need a separate buffer
     * for handling notifications.
     */
    struct RxBuffer
    {
        /** @brief Default constructor. */
        RxBuffer()
        {
        }

        /** @brief The received message from the Server. */
        ServerMsg msg{};
        /** @brief The list of received serviceHandles. */
        ServiceHandleContainer serviceHandles{};
    };

    /** @brief Wrapper to receive a msg. */
    static void Receive(PipcClient& obj, pipc::network::Socket& socket, pipc::transport::Datagram<ServerMsg>& msg);

    /** @brief Function to receive a SD message. */
    inline void receive(pipc::network::Socket& socket, pipc::transport::Datagram<ServerMsg>& msg);

    /** @brief Logic for receiving a RegisterServiceReply message. */
    inline void receiveRegisterServiceReply(ServerMsgs::RegisterServiceReply msg);

    /** @brief Logic for receiving a FindServiceReply message. */
    inline void receiveFindServiceReply(const ServerMsgs::FindServiceReply& msg);

    // RULECHECKER_comment(2, 1, check_union_object, "Union is used for achieving desired behavior.", true);
    /** @brief Logic for receiving a StartFindServiceReply message. */
    inline void receiveStartFindServiceReply(ServerMsgs::StartFindServiceReply msg);

    /** @brief Logic for receiving a FindServiceNotification message. */
    inline void receiveFindServiceNotification(const ServerMsgs::FindServiceNotification& msg);

    /** @brief Logic for receiving a InstanceIdList message. */
    inline void receiveInstanceIdList(const ServerMsgs::VersionedInstanceIdList& msg);

    /** @brief Logic for receiving a SyncAcknowledge message. */
    inline void receiveSyncAcknowledge();

    /** @brief Logic for receiveing a CheckProxyGrantReply message. */
    inline void receiveCheckProxyGrantReply(const ServerMsgs::CheckProxyGrantReply& msg);

    /** @brief Send a message to the server. */
    void send(pipc::transport::Datagram<ClientMsg>& msg);

    /**
     * @brief Send messages with remaining requiredInstanceIds to the server.
     *
     * If there is more than one element in requiredInstanceIds,
     * starts with the second element and keeps sending InstanceIdList messages,
     * until all InstanceIdentifiers are transmitted.
     */
    void sendRemainingInstanceIds(const RequiredVersionedInstanceIdContainer& requiredInstanceIds);

    /** @brief The PIMP Socket used to communicate to the SD Server. */
    pipc::network::Socket* socket_;
    /** @brief The PIPC Port used to communicate to the SD Server. */
    pipc::transport::Port port_;
    /** @brief The PIPC Runtime. */
    pipc::rte::IRuntime& runtime_;
    /** @brief Dispatcher to handle calling of FindServiceHandlers. */
    FindServiceDispatcher& findServiceDispatcher_;
    /**
     * @brief Last FindServiceHandler given to a startFindService call.
     *
     * @remark
     * We need to buffer the address of the FindServiceHandler, so we can
     * add it to the findServiceDispatcher in the context of the thread
     * receiving the reply.
     * If we add it in the sending thread, a race condition might lead to
     * the first FindServiceNotification of the request not being resolvable.
     */
    const FindServiceHandler* lastFindServiceHandler_{};
    /**
     * @brief Buffer for incoming messages.
     *
     * @remark
     * Only used if we need to buffer multi-part messages.
     */
    RxBuffer msgBuffer_{};
    /**
     * @brief Buffer for received replies.
     *
     * @remark
     * Always used to protect against overrides of followup
     * notifications.
     */
    RxBuffer replyBuffer_{};
    /** @brief Pointer to the active instanceId container to be filled. */
    ServiceHandleContainer* activeServiceHandleBuffer_{};
    /** @brief Signal for a completed reception of a reply. */
    pipc::utils::Semaphore replyReceivedSignal_;
    /**
     * @brief Mutex for sending to and receiving from the Server.
     *
     * @remark
     * The Client only supports synchronous RPC calls for requests,
     * this mutex assures that exclusive access to it is given for
     * each RPC transaction.
     */
    std::mutex transactionMutex_{};
    /** @brief Check whether what we receive is what we expect. */
    ServerMsgs::Type expectedReply_;
    /** @brief Remaining instanceIds to be received. */
    uint8_t remainingInstanceIds_;
    /** @brief Information for which binding the client is used. */
    NetworkBindingEnum binding_;
};

} // namespace sd
} // namespace com

#endif // COM_SD_PIPCCLIENT_HPP
