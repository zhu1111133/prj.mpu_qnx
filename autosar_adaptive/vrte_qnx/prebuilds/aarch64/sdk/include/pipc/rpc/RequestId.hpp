//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RPC_REQUESTID_HPP
#define PIPC_RPC_REQUESTID_HPP

#include <cstdint>

namespace pipc
{
namespace rpc
{
/**
 * @brief Definition of a Request Id.
 *
 * The Request Id is a sequence counter incremented sent with & increment for sending requests from the client to the
 * server. It is stated in both request and reply messages and is used to create a mapping between those messages.
 */
using RequestId = uint16_t;

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_REQUESTID_HPP
