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

/// @file      PipcChannel.hpp
/// @brief     PIPC Channel Header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis

#ifndef UTILS_PIPCCHANNEL_HPP_INCLUDED
#define UTILS_PIPCCHANNEL_HPP_INCLUDED

#include "IChannelMessage.hpp"
#include "pipc_sa/pimp/Socket.hpp"
#include "utils/IChannelP.hpp"
#include <utils/StdReturnType.hpp>

namespace exm
{
namespace utils
{
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
constexpr unsigned long PIPC_MAXPAYLOAD = 48UL; // pipc_sa::Socket max payload size
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
constexpr unsigned long PIPC_QUEUE_SIZE = 128UL; // pipc_sa::Socket queue size

/// @class    PipcChannel
/// @brief    PIPC Channel class based on sockets

class PipcChannel : public IChannelP
{
public:
    /// @brief Default Constructor
    PipcChannel();

    /// @brief Destructor
    ~PipcChannel() = default;

    /// @brief copy constructor not needed
    PipcChannel(const PipcChannel&) = delete;

    /// @brief move constructor not needed
    PipcChannel(PipcChannel&&) = delete;

    /// @brief Copy assignment operator
    PipcChannel& operator=(const PipcChannel& other) = delete;

    /// @brief  constructor not needed
    PipcChannel& operator=(PipcChannel&&) = delete;

    /// @brief Initialize PipcChannel class.
    /// @param[in]   name_server    Name for server socket
    /// @param[in]   name_client    Name for client socket
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType Init(const char* name_server, const char* name_client) override;

    /// @brief Write data to the pipe
    /// @param[in]   message    Message to be transferred
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  INSUFFICIENT_RESOURCES   Error occurred
    StdReturnType SendMessage(const PipcMessage& message) override;

    /// @brief This call shall give an overview, if an overflow happened. After each polling, this flag is set to false.
    /// @retval true    if there has been an overflow since the last time information was retrieved from the queue
    /// @retval false   no overflow
    bool QueuedMessagesOverflow();

    /// @brief Read data from the pipe.
    /// Use WaitForNewData to check for new data beforehand.
    /// @param[out]   message    Message to be read
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ReadNextMessage(PipcMessage& message) override;

    /// @brief Waits until data to read becomes available.
    /// @param[in] timeInMs     Time to wait in ms.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    /// @retval  TIMEOUT         Wait timed out, no new data.
    StdReturnType WaitForNewData(const uint32_t timeInMs) override;

    /// @brief close the sockets
    void close();

private:
    /// @brief socket for communication
    pipc_sa::pimp::Socket<PIPC_MAXPAYLOAD, PIPC_QUEUE_SIZE> socket;
};

} /* namespace utils */
} /* namespace exm */

#endif
