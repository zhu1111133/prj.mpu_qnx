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

#ifndef PIPC_TESTS_COMMON_MATHCERS_HPP
#define PIPC_TESTS_COMMON_MATHCERS_HPP

#include "pipc/pub_sub/PublisherMsg.hpp"
//#include "pipc/sd/ClientMsg.hpp"
//#include "pipc/sd/ServerMsg.hpp"
#include "pipc/transport/Message.hpp"

#include <gtest/gtest.h>

/**
 * @brief Custom matchers for google test.
 *
 * These matchers can be used to more comfortably check input arguments
 * of called mocks.
 */

/**
 * @brief Check whether a transport layer message contains the given SDU.
 *
 * @remark
 * This comparison is not 100% safe, as it builds upon a reinterpret cast.
 */
MATCHER_P(ContainsSdu, msg, "")
{
    auto& tmp = *reinterpret_cast<const pipc::transport::Message<decltype(msg)>*>(arg);
    return ((tmp.sdu == msg));
}

/** @brief Contains-matcher for templated function arguments. */
MATCHER_P(Contains, msg, "")
{
    auto& tmp = *reinterpret_cast<const decltype(msg)*>(arg);
    // TODO: Try to find a nice way to print both messages,
    // if they are not the same
    return (tmp == msg);
}

/** @brief Contains-matcher for templated function arguments. */
MATCHER_P(ContainsMsg, msg, "")
{
    auto& tmp = *reinterpret_cast<const decltype(msg)*>(arg);
    // TODO: Try to find a nice way to print both messages,
    // if they are not the same
    return (tmp == msg);
}

/** 
 * @brief Check for a PublisherMsg with given port and id sent to the socket.
 *
 * @todo
 * Replace usage with ContainsSdu or a more generic IsMsg to also consider the port 
 */
// MATCHER_P2(isPublisherMsg, port, id, "")
// {
//     auto& tmp = *reinterpret_cast<const transport::Message<PublisherMsg>*>(arg);
//     return ((tmp.port == port) && (tmp.sdu.id == id));
// }

#endif // PIPC_TESTS_COMMON_MATHCERS_HPP
