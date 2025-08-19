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

#ifndef PIPC_RPC_REPLYMSG_HPP
#define PIPC_RPC_REPLYMSG_HPP

#include "RequestId.hpp"
#include "pipc/loan/LoanId.hpp"
#include "pipc/utils/Optional.hpp"

namespace pipc
{
namespace rpc
{
/** @brief A reply message sent by the server to the client. */
template<typename T>
struct ReplyMsg
{
    /** @brief Request Id to map this reply to its request message. */
    RequestId requestId{};
    /** @brief The reply data. */
    utils::Optional<T> data{};
};

/**
 * @brief A reply message sent by the server to the client.
 *
 * Specialization for loans.
 */
template<>
struct ReplyMsg<loan::LoanId>
{
    /** @brief The reply data. */
    loan::LoanId data{};
    /** @brief Request Id to map this reply to its request message. */
    RequestId requestId{};
    /** @brief Info whether the loan contains a valid reply. */
    bool hasValidReply{true};
    /** @brief Info whether the loan contains an application error. */
    bool isApplicationError{false};
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_REPLYMSG_HPP
