//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2025, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SD_RUNTIME_HPP
#define PIPC_SD_RUNTIME_HPP

#include "AppContainer.hpp"
#include "ClientMsg.hpp"
#include "ProcConnectionRegistry.hpp"
#include "SdPort.hpp"
#include "SdSocket.hpp"
#include "ServerMsg.hpp"
#include "pipc/network/Listener.hpp"
#include "pipc/proc_reg/Client.hpp"
#include "pipc/queue/SpScQueue.hpp"
#include "pipc/rte/IRuntime.hpp"
#include "pipc/utils/ErrorHandler.hpp"
#include "pipc/utils/FastSemaphore.hpp"

#include <cstring>
#include <mutex>

namespace pipc
{
namespace sd
{
/**
 * @brief Runtime with Service Discovery.
 */
class Runtime final : public rte::IRuntime
{
public:
    /**
     * @brief Returns the runtime instance.
     *
     * The first call of this function should provide a unique name (by this name the process is identified).
     * On the next consecutive calls, the name can be omitted.
     */
    static Runtime& GetInstance(const char* name = nullptr);

    /** @brief Copy constructor not allowed. */
    Runtime(const Runtime&) = delete;

    /** @brief Move constructor not allowed. */
    Runtime(Runtime&&) = delete;

    /**
     * @brief Destructor.
     */
    ~Runtime();

    /** @brief Copy assignment operator not allowed. */
    Runtime& operator=(const Runtime&) = delete;

    /** @brief Move assignment operator not allowed. */
    Runtime& operator=(Runtime&&) = delete;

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
     * Only the threads handled by process sockets are synced. The sd socket is not, and operations that
     * might interfere with the sync (SocketOnlineNotification/ProviderOnlineNotification...) shall be done
     * under the same mutex which is used in threadSync.
     */
    void threadSync();

    /**
     * @brief Synchronize with a SD synchronization.
     *
     * The SD synchronization sets up a synchronization point with the server
     * and waits for it to acknowledge the synchronization.
     * This mechanism can be used to reduce backpressure on the SD socket.
     */
    void sdSync(bool ignoreFillLevel = false);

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

    /** @brief Set the connection thread pool size. */
    void setConnectionThreadPoolSize(const uint8_t threadPoolSize);

protected:
    /** @brief Private constructor with RAII initialization. */
    Runtime(const char* name);

private:
    /** @brief Constructor used for testing. */
    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Constructor initialization will not work as the attributes of the class are dependent one of another, so attributes initialization is preferred in this case.", true_no_defect)
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used for testing.
    Runtime() : rte::IRuntime()
    {
    }

    /** @brief Initialization function. */
    void init(const char* name);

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
    static void ReceiveSdMessage(Runtime& obj, network::Socket& socket, transport::Datagram<ServerMsgs::Container>& msg);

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
    void receiveSocketOnlineNotification(sd::ServerMsgs::SocketOnlineNotification msg);

    /** @brief Method that will be called in case of Socket Offline Notification. */
    void receiveSocketOfflineNotification(sd::ServerMsgs::SocketOfflineNotification msg);

    /** @brief Method that will be called in case of Sync Acknowledge. */
    void receiveSyncAcknowledge();

    /** @brief Method that will be called in case of Connection Refused. */
    void receiveConnectionRefusedNotification();

    /** @brief Function that will process notification msgs. */
    void notificationWorker();

    /**
     * @brief Wrapper to send a message to the daemon.
     *
     * Failing to send a message to the daemon is considered critical,
     * as the condition is not handled and we enter an undefined state.
     */
    template<typename T>
    void send(T& msg);

    /** @brief Process ID String. */
    char processId_[PIPC_MAX_PROCID_STRING_LENGTH]{};
    /** @brief Client's socket used for Service Discovery. */
    SdSocket sdSocket_{};
    /** @brief Listener for the SD Socket. */
    network::Listener<transport::MsgDispatcher> sdListener_{sdSocket_, transport::Runtime::GetDispatcher()};
    /** @brief Id of this node. */
    network::NodeId nodeId_{0U};
    /** @brief Process connection registry (contains connections to other processes). */
    ProcConnectionRegistry procConnectionsRegistry_{};
    /** @brief Container with all Apps managed by the runtime. */
    AppContainer apps_{};

    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "std::mutex cannot be initialized with the default initializer in C++14.", true_no_defect)
    /** @brief Mutex protecting the app registry. */
    std::mutex appsMutex_;

    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "std::mutex cannot be initialized with the default initializer in C++14.", true_no_defect)
    /** @brief Mutex for doing an atomic transaction over multiple threads. */
    std::mutex transactionMutex_;
    /** @brief Signal for doing an atomic transaction over multiple threads. */
    utils::FastSemaphore transactionSignal_{0, false};
    /** @brief Buffer for reply to the last registration request. */
    ReturnCode lastRegisterResponse_{};
    /** @brief Counter for the thread synchronization. */
    std::atomic<size_t> threadSyncCnt_{};

    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "std::mutex cannot be initialized with the default initializer in C++14.", true_no_defect)
    /** @brief Mutex for the thread synchronization. */
    std::mutex threadSyncMutex_;
    /** @brief Signal for the thread synchronization. */
    utils::FastSemaphore threadSyncSignal_{0, false};
    /** @brief The client instance for proc registration. */
    proc_reg::Client client_{};
    /** @brief Semaphore used for processing notification msgs. */
    utils::FastSemaphore notificationSemaphore_{0, false};
    /** @brief Queue containing the server notifications. */
    pipc::queue::SpScQueue<ServerMsgs::Container, 255U> notificationMsgs_{};
    /** @brief Thread executing notificationWorker(). */
    std::thread notificationWorkerThread_{};
};

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_RUNTIME_HPP
