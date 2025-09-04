/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_SD_RUNTIME_HPP
#define PIPC_SD_RUNTIME_HPP

#include "AppRegistry.hpp"
#include "ClientMsg.hpp"
#include "ProcConnectionRegistry.hpp"
#include "SdPort.hpp"
#include "SdSocket.hpp"
#include "ServerMsg.hpp"
#include "pipc/network/Listener.hpp"
#include "pipc/proc_reg/Client.hpp"
#include "pipc/rte/IRuntime.hpp"
#include "pipc/utils/ErrorHandler.hpp"
#include "pipc/utils/FastSemaphore.hpp"

#include <cstring>
#include <mutex>
#include <stdlib.h>

namespace pipc
{
namespace sd
{
/**
 * @brief Runtime with Service Discovery.
 */
class Runtime : public rte::IRuntime
{
public:
    /**
     * @brief Returns the runtime instance.
     *
     * The first call of this function should provide a unique name (by this name the process is identified).
     * On the next consecutive calls, the name can be omitted.
     */
    static Runtime& GetInstance(const char* name = nullptr);

    /**
     * @brief Destructor.
     */
    ~Runtime();

    /** @brief Get the message dispatcher. */
    MsgDispatcher& getDispatcher() override
    {
        return transport::Runtime::GetDispatcher();
    }

    /** @brief Get the processId. */
    const char* getProcessId() const
    {
        return processId_;
    }

    /** @brief Get the SD Socket. */
    network::Socket& getSdSocket()
    {
        return sdSocket_;
    }

    /**
     * @brief Synchronize with a thread synchronization.
     *
     * The thread synchronization sets up a synchronization point for all threads handled by the runtime.
     * Upon exiting this function, it is ensured that all threads have passed the synchronization point.
     *
     * @remark
     * Note that the thread synchronization needs its own synchronization mutex and signal to not interfere
     * with concurrent message reception. Otherwise a locked mutex due to a thread synchronization and
     * an attempt to lock the same in the message reception would lead to a deadlock.
     */
    void threadSync();

    /**
     * @brief Synchronize with a SD synchronization.
     *
     * The SD synchronization sets up a synchronization point with the server
     * and waits for it to acknowledge the synchronization.
     * This mechanism can be used to reduce backpressure on the SD socket.
     */
    void sdSync();

    /**
     * @brief Function used to register a new Service Provider.
     *
     * @return ReturnCode::kOk if successful. See @ref ReturnCode.
     */
    ReturnCode registerProvider(rte::IApp& app) override;

    /**
     * @brief Function used to register a new Service User.
     *
     * @return ReturnCode::kOk if successful. See @ref ReturnCode.
     */
    ReturnCode registerUser(rte::IApp& app) override;

    /** @brief Notify the runtime that a provider is starting to offer. */
    void startOffer(rte::IApp& app) override;

    /** @brief Notify the runtime that a provider is stopping to offer. */
    void stopOffer(rte::IApp& app) override;

    /** @brief Unregister a Service Provider from the runtime. */
    void unregisterProvider(rte::IApp& app) override;

    /** @brief Unregister a Service User from the runtime. */
    void unregisterUser(rte::IApp& app) override;

    /** @brief Return the Node Id assigned to this process. */
    network::NodeId getNodeId() const override
    {
        return nodeId_;
    }

protected:
    /** @brief Private constructor with RAII initialization. */
    Runtime(const char* name);

private:
    /** @brief Constructor used for testing. */
    Runtime()
    {
    }

    /** @brief Initialization function. */
    void init(const char* name);

    /**
     * @brief Function wrapper to process a thread synchronization.
     *
     * @param obj Pointer to the runtime object.
     */
    static void ProcessThreadSync(Runtime* obj);

    /**
     * @brief Process a thread synchronization.
     *
     * Decrements the thread synchronization count and signals the semaphore,
     * if the count reaches zero.
     */
    void processThreadSync();

    /**
     * @brief Function wrapper to receive a SD message.
     */
    static void ReceiveSdMessage(Runtime& obj, network::Socket& socket, transport::Datagram<ServerMsgs::Container>* msg);

    /**
     * @brief Function to receive a SD message.
     */
    void receiveSdMessage(network::Socket& socket, transport::Datagram<ServerMsgs::Container>& msg);

    /** @brief Method that will be called in case of Register Provider Reply. */
    void receiveRegisterProviderReply(const sd::ServerMsgs::RegisterProviderReply& msg);

    /** @brief Method that will be called in case of Start Find Provider Reply. */
    void receiveRegisterUserReply(const sd::ServerMsgs::RegisterUserReply& msg);

    /** @brief Method that will be called in case of Provider Online Notification. */
    void receiveProviderOnlineNotification(const sd::ServerMsgs::ProviderOnlineNotification& msg);

    /** @brief Method that will be called in case of Provider Offline Notification. */
    void receiveProviderOfflineNotification(const sd::ServerMsgs::ProviderOfflineNotification& msg);

    /** @brief Method that will be called in case of Socket Connect Notification. */
    void receiveSocketOnlineNotification(const sd::ServerMsgs::SocketOnlineNotification& msg);

    /** @brief Method that will be called in case of Socket Offline Notification. */
    void receiveSocketOfflineNotification(const sd::ServerMsgs::SocketOfflineNotification& msg);

    /** @brief Method that will be called in case of Sync Acknowledge. */
    void receiveSyncAcknowledge();

    /**
     * @brief Wrapper to send a message to the daemon.
     *
     * Failing to send a message to the daemon is considered critical,
     * as the condition is not handled and we enter an undefined state.
     */
    template<typename T>
    void send(T& msg);

    /** @brief Process ID String. */
    char processId_[PIPC_MAX_PROCID_STRING_LENGTH];
    /** @brief Client's socket used for Service Discovery. */
    SdSocket sdSocket_;
    /** @brief Listener for the SD Socket. */
    network::Listener<transport::MsgDispatcher> sdListener_{sdSocket_, transport::Runtime::GetDispatcher()};
    /** @brief Id of this node. */
    network::NodeId nodeId_{0U};
    /** @brief Process connection registry (contains connections to other processes). */
    ProcConnectionRegistry procConnectionsRegistry_;
    /** @brief Registry with all Apps managed by the runtime. */
    AppRegistry apps_;
    /** @brief Mutex protecting the app registry. */
    std::mutex appsMutex_;
    /** @brief Mutex for doing an atomic transaction over multiple threads. */
    std::mutex transactionMutex_;
    /** @brief Signal for doing an atomic transaction over multiple threads. */
    utils::FastSemaphore transactionSignal_{0, false};
    /** @brief Buffer for reply to the last registration request. */
    ReturnCode lastRegisterResponse_;
    /** @brief Counter for the thread synchronization. */
    std::atomic<size_t> threadSyncCnt_;
    /** @brief Mutex for the thread synchronization. */
    std::mutex threadSyncMutex_;
    /** @brief Signal for the thread synchronization. */
    utils::FastSemaphore threadSyncSignal_{0, false};
    /** @brief The client instance for proc registration. */
    proc_reg::Client client_;
};

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_RUNTIME_HPP
