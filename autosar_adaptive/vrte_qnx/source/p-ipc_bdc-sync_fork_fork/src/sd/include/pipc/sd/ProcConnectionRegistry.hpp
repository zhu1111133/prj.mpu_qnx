//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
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
#include "pipc/utils/Registry.hpp"
#include "SdThreadPool.hpp"
#include "ListenerThread.hpp"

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
    using Listener = ProcConnectionListener<transport::MsgDispatcher>;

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
                connectionEntry->listener.init();
                auto command = ListenerThread::Command::create<decltype(&Listener::Listen), &Listener::Listen>(connectionEntry->listener);
                return threadPool_.assignThreadToExecute(command);
            }
            else
            {
                // Remove the last element because connect was not successful
                // clang-format off
                // coverity[autosar_cpp14_a4_7_1_violation:FALSE] The size_ is already incremented within get(), so it will never be 0.
                size_--;
                // clang-format on
            }
        }
        else
        {
            if (connectionEntry->socket.getConnectionMode() == connectionInfo.connectionMode)
            {
                return true;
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
    /** @brief Listener threads pool. */
    SdThreadPool<PIPC_MAX_PROC_CONNECTIONS> threadPool_{};
};

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_PROCCONNECTIONREGISTRY_HPP
