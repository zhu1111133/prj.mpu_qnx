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

/// @file      IChannelP.hpp
/// @brief     IChannel PIPC Interface
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis

#ifndef ICHANNEL_P_HPP_INCLUDED
#define ICHANNEL_P_HPP_INCLUDED

#include "PipcMessage.hpp"
#include "StdReturnType.hpp"

namespace exm
{

/// @brief Class for the communication channel
class IChannelP
{
public:
    /// @brief Destructor.
    virtual ~IChannelP() = default;

    // rule of five
    IChannelP() = default;
    IChannelP(const IChannelP&) = delete;
    IChannelP(IChannelP&&) = delete;
    IChannelP& operator=(const IChannelP&) = delete;
    IChannelP& operator=(IChannelP&&) = delete;

    /// @brief Initialize PipcChannel class.
    /// @param[in]   name_server    Name for server socket
    /// @param[in]   name_client    Name for client socket
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType Init(const char* name_server, const char* name_client) = 0;

    /// @brief Write data to the pipe
    /// @param[in]   message    Message to be transferred
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  INSUFFICIENT_RESOURCES   Error occurred
    virtual StdReturnType SendMessage(const PipcMessage& message) = 0;

    /// @brief Read data from the pipe.
    /// Use WaitForNewData to check for new data beforehand.
    /// @param[in]   message    Message to be read
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType ReadNextMessage(PipcMessage& message) = 0;

    /// @brief Waits until data to read becomes available.
    /// @param[in] timeInMs     Time to wait in ms.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    /// @retval  TIMEOUT         Wait timed out, no new data.
    virtual StdReturnType WaitForNewData(const uint32_t timeInMs) = 0;
};

} // namespace exm

#endif // ICHANNEL_P_HPP_INCLUDED
