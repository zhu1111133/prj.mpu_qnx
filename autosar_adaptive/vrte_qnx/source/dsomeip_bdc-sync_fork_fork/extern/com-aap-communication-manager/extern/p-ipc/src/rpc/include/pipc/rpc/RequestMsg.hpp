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

#ifndef PIPC_RPC_REQUESTMSG_HPP
#define PIPC_RPC_REQUESTMSG_HPP

#include "RequestId.hpp"
#include "pipc/session/SessionId.hpp"

namespace pipc
{
namespace rpc
{
/** @brief A request message sent by the client to the server. */
template<typename T>
struct RequestMsg
{
    /** @brief Equal operator. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    constexpr bool operator==(const RequestMsg& other) const
    {
        return ((requestId == other.requestId) && (sessionId == other.sessionId) && (data == other.data));
    }

    /** @brief Request Id to map this reply to its request message. */
    RequestId requestId{};
    /** @brief Session Id required to identify the client within the server. */
    session::SessionId sessionId{};
    /** @brief The request data. */
    T data{};
};

/**
 * @brief A request message sent by the client to the server.
 *
 * Template specialization for a request without data.
 */
template<>
struct RequestMsg<void>
{
    /** @brief Equal operator. */
    constexpr bool operator==(RequestMsg other) const
    {
        return ((requestId == other.requestId) && (sessionId == other.sessionId));
    }

    /** @brief Request Id to map this reply to its request message. */
    RequestId requestId{};
    /** @brief Session Id required to identify the client within the server. */
    session::SessionId sessionId{};
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_REQUESTMSG_HPP
