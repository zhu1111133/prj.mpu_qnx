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

#ifndef TESTS_COMMON_MESSAGES_HPP
#define TESTS_COMMON_MESSAGES_HPP

#include "pipc/rpc/RequestMsg.hpp"
#include "pipc/loan/LoanId.hpp"
#include "pipc/transport/Message.hpp"

#include <gtest/gtest.h>

using namespace pipc;

/**
 * @brief Collection of helper functions for test messages.
 *
 * This collection provides helpers to create messages of the default
 * message format we use in pipc, meaning with the actually used session layers.
 * They can be used to provide messages for CTs easily, while for messages within
 * UTs and possibly reduced layers these helplets are not usable.
 *
 * @todo
 * These messages can be used to reduce some boilerplate in the CTs, but we don't have
 * a clear concept which types of messages (valid, invalid, related to endpoint, all infos given separately, etc...)
 * we want to support here. Also not how the API looks like, dstPort first seems a little weird..
 * Providing 'something' is still better than having all the repetitive code in the tests, though.
 */

/** @brief Get the loanId from a RequestMsg sent to a socket. */
inline loan::LoanId GetLoanIdFromRequestDatagram(const void* msg)
{
    using RequestDatagram = transport::Datagram<rpc::RequestMsg<loan::LoanId>>;
    auto* request         = reinterpret_cast<const RequestDatagram*>(msg);
    return request->payload().data;
}

#endif // TESTS_COMMON_MESSAGES_HPP
