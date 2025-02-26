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

#ifndef PIPC_QNX_TYPES_HPP
#define PIPC_QNX_TYPES_HPP

#include <sys/iomsg.h>

namespace pipc
{
namespace qnx
{
/** @brief Type-alias for the _msg_info struct from QNX. */
using MsgInfo = struct _msg_info;
/** @brief Type-alias for the _client_info struct from QNX. */
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a local using declaration, should be kept here for better readability and maintenance.
using ClientInfo = struct _client_info;
// clang-format on
/** @brief Type-alias for the OS-specific channel ID. */
using ChannelId = _Int32t;
/** @brief Type-alias for the OS-specific connection ID. */
using ConnectionId = int;
/** @brief Type-alias for the OS-specific receive ID. */
using ReceiveId = int;

} // namespace qnx
} // namespace pipc

#endif // PIPC_QNX_TYPES_HPP
