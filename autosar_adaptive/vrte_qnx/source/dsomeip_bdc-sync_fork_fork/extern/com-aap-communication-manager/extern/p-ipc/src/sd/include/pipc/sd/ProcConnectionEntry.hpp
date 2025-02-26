//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SD_PROCCONNECTIONENTRY_HPP
#define PIPC_SD_PROCCONNECTIONENTRY_HPP

#include "ProcConnectionListener.hpp"
#include "ProcSocketId.hpp"
#include "pipc/transport/Runtime.hpp"

namespace pipc
{
namespace sd
{
/**
 * @brief Structure used as an entry in the ProcConnectionRegistry.
 *
 * This structure contains all information that allows a process to communicate with other processes.
 */
struct ProcConnectionEntry final
{
    /**
     * @brief Default contructor.
     */
    ProcConnectionEntry() : socketId(0xFFFFU), listener(socket, transport::Runtime::GetDispatcher())
    {
    }

    /** @brief Method to get the key for the registry. */
    const ProcSocketId& getKey() const
    {
        return socketId;
    }

    /** @brief Method to set the ykey for the registry. */
    void setKey(ProcSocketId key)
    {
        socketId = key;
    }

    /** @brief ID of the socket. */
    ProcSocketId socketId;
    /** @brief Socket that allows communication with other processes. */
    network::Socket socket{};
    /** @brief Listener on the socket. */
    ProcConnectionListener<transport::MsgDispatcher> listener;
};

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_PROCCONNECTIONENTRY_HPP
