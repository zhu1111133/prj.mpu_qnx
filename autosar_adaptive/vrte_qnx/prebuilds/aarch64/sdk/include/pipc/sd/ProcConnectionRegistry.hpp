//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SD_PROCCONNECTIONREGISTRY_HPP
#define PIPC_SD_PROCCONNECTIONREGISTRY_HPP

#include "ProcConnectionEntry.hpp"
#include "ProcSocketId.hpp"
#include "pipc/Config.hpp"
#include "pipc/network/NodeId.hpp"
#include "pipc/sd/ServerMsg.hpp"
#include "pipc/utils/ListenerThread.hpp"
#include "pipc/utils/Registry.hpp"
#include "pipc/utils/ThreadPool.hpp"

namespace pipc
{
namespace sd
{
/**
 * @brief Registry with all process connections.
 *
 * It is used by a process to communicate with other processes.
 */
class ProcConnectionRegistry : public utils::Registry<ProcSocketId, ProcConnectionEntry, PIPC_MAX_PROC_CONNECTIONS>
{
public:
    using ConnectionMode = pimp::ConnectionMode;
    using Listener       = network::ConnectionListener<transport::MsgDispatcher>;

    /**
     * @brief Adds a new connection to the registry.
     *
     */
    bool addConnection(sd::ServerMsgs::SocketOnlineNotification connectionInfo)
    {
        bool created         = false;
        auto connectionEntry = get(connectionInfo.socketId, created);

        if (connectionEntry == nullptr)
        {
            // Register full
            return false;
        }

        if (created)
        {
            char path[sizeof(PIPC_PREFIX_PROC_SOCKETS) + 5UL];
            static_cast<void>(strcpy(path, PIPC_PREFIX_PROC_SOCKETS));
            static_cast<void>(sprintf(&path[sizeof(PIPC_PREFIX_PROC_SOCKETS) - 1UL],
                                      "%u",
                                      static_cast<uint32_t>(connectionInfo.socketId)));

            if (connectionEntry->socket.connect(path, connectionInfo.connectionMode, connectionInfo.nodeId)
                == ReturnCode::kOk)
            {
                connectionEntry->socket.setPeerUID(connectionInfo.peerUID);
                return startEntryListener(*connectionEntry);
            }
            else
            {
                // Remove the last element because connect was not successful
                // coverity[autosar_cpp14_a4_7_1_violation:FALSE] The size_ is already incremented within get(), so it will never be 0.
                size_--;
            }
        }
        else
        {
            // Try reconnect
            if (connectionEntry->socket.getConnectionMode() == connectionInfo.connectionMode)
            {
                return startEntryListener(*connectionEntry);
            }
            else
            {
                // Stop the listener if we get wrong connectionMode ?
                connectionEntry->listener.stop();
            }
        }
        return false;
    }

    /**
     * @brief Decrease the number of running listener threads.
     *
     */
    void decreaseRunningThreadCnt()
    {
        // coverity[autosar_cpp14_a4_7_1_violation] The decrease will never happen when no threads are run. If there is one, then the decrement won't wrap.
        runningThreadCnt_--;
    }

    /**
     * @brief Getter for the number of running proc listener threads.
     *
     */
    size_t getRunningThreadCnt() const
    {
        return runningThreadCnt_;
    }

    /**
     * @brief Set the thread pool size and start the threads.
     *
     * Function will be called in case of static allocation of threads.
     */
    void setThreadPoolSize(const size_t threadPoolSize)
    {
        threadPool_.setPoolSize(threadPoolSize);
        threadPool_.startThreads();
    }

private:
    /**
     * @brief Initialize the proc listener and assign to thread pool.
     *
     */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used by addConnection().
    bool startEntryListener(ProcConnectionEntry& connectionEntry)
    {
        connectionEntry.listener.init();
        auto command = utils::ListenerThread::ListenerCommand::create<decltype(&Listener::Listen), &Listener::Listen>(
            connectionEntry.listener);
        bool res = threadPool_.assignThreadToExecute(command);
        if (res)
        {
            // coverity[autosar_cpp14_a4_7_1_violation] The increase will never happen when no threads are run. If there is one, then the increment won't wrap.
            runningThreadCnt_++;
        }
        return res;
    }

    /** @brief Listener threads pool. */
    utils::ThreadPool<PIPC_MAX_PROC_CONNECTIONS> threadPool_{};

    /**
     * @brief Counter for how many ListenerThreads are in running state from the registry.
     *
     * @remark
     * Not atomic since sd operations on registry are done on the same thread,
     * with the exception of threadSync() where a mutex is used.
     */
    size_t runningThreadCnt_{0U};
};

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_PROCCONNECTIONREGISTRY_HPP
