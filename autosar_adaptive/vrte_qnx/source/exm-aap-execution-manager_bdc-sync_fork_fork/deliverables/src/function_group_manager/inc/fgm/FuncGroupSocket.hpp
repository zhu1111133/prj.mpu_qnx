//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      FuncGroupSocket.hpp
/// @brief     Class that handles communication between FuncGroupManager and STM
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Alin Maris
//====================================================================================

#ifndef _FUNCGROUPSOCKET_HPP_INCLUDED
#define _FUNCGROUPSOCKET_HPP_INCLUDED

#include "ara/core/string.h"

#include "pipc_sa/pimp/Socket.hpp"
#include "utils/StdReturnType.hpp"
#include "ara_exec_state_client/CallbackStateClient.hpp"
#include "utils/DaemonMemoryPool.hpp"
namespace exm
{
namespace fgm
{

///  @class    FuncGroupSocket
///  @brief    Shared memory for all the Function Groups.

class FuncGroupSocket
{
public:
    /// @brief Default Constructor
    FuncGroupSocket()
    {
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
        createSocket();
    }

    /// @brief Destructor
    ~FuncGroupSocket()
    {
        if (m_socket_created)
        {
            (void)m_pipc_socket.close();
        }
    }

    /// @brief No copy constructor needed.
    FuncGroupSocket(const FuncGroupSocket&) = delete;

    /// @brief No copy assignment operator needed.
    FuncGroupSocket& operator=(const FuncGroupSocket&) = delete;

    // rule of five
    FuncGroupSocket(FuncGroupSocket&&) = delete;
    FuncGroupSocket& operator=(FuncGroupSocket&&) = delete;

    /// @brief Send error through PIPC
    /// @return  StdReturnType
    /// @retval  OK                      OK
    /// @retval  FATAL_ERROR             Socket creation failed.
    StdReturnType sendError(const ara::exec::fgStopped& error);

private:
    /// @brief Create socket to communicate with STM
    /// @return  void
    void createSocket(void);

    /// @brief pipc_sa::pimp::Socket through which we send ExecutionErrorEvent updates to EXM
    pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> m_pipc_socket{};
    /// @brief Path of the pipc_sa::pimp::Socket
    exm::utils::PmrString m_socket_name{"FGM_STM", exm::utils::DaemonMemoryPool::get().get_memory_resource()};

    /// @brief variable used to check if the socket is created with success
    bool m_socket_created{false};
};

} // namespace fgm
} // namespace exm

#endif
