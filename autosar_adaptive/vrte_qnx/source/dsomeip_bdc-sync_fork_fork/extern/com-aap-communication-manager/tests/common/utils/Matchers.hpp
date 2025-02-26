//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_COMMON_UTILS_MATCHERS_HPP
#define COM_COMMON_UTILS_MATCHERS_HPP

#include "pipc/transport/Message.hpp"
#include "sd/ServerMsg.hpp"

#include <gtest/gtest.h>

/**
 * @brief Custom matchers for google test.
 *
 * These matchers can be used to more comfortably check input arguments
 * of called mocks.
 */

/** @brief Matcher for the type of a pipc::transport::Datagram<com::sd::ServerMsg>. */
MATCHER_P(DatagramServerMsgHasType, expectedType, "")
{
    auto& datagram      = *reinterpret_cast<pipc::transport::Datagram<com::sd::ServerMsg>*>(const_cast<void*>(arg));
    auto& serverMessage = datagram.payload();
    com::sd::ServerMsgs::Type type{static_cast<com::sd::ServerMsgs::Type>(serverMessage.index())};

    return (type == expectedType);
}

/** @brief Matcher for the port of a pipc::transport::Datagram<com::sd::ServerMsg>. */
MATCHER_P(DatagramHasPort, expectedPort, "")
{
    auto& datagram = *reinterpret_cast<pipc::transport::Datagram<com::sd::ServerMsg>*>(const_cast<void*>(arg));
    return (datagram.header().dstPort == expectedPort);
}

#endif // COM_COMMON_UTILS_MATCHERS_HPP
