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

#include "pipc/qnx/Connection.hpp"

#include "pipc/logger/Logger.hpp"

#include <iostream>
#include <sys/dispatch.h>

namespace pipc
{
namespace qnx
{
Connection::~Connection()
{
    disconnect();
}

bool Connection::connect()
{
    if (nodeId_)
    {
        coId_ = name_open(nodeId_, 0);
    }
    else
    {
        coId_ = ConnectAttach_r(0U, pId_, chId_, static_cast<unsigned>(_NTO_SIDE_CHANNEL), 0);
    }
    if (coId_ == -1)
    {
        return false;
    }
    return true;
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_const, "qnx system is called", true_no_defect) */
void Connection::disconnect()
{
    if (coId_ != -1)
    {
        static_cast<void>(name_close(coId_));
    }
}
// clang-format off
// RULECHECKER_comment(3, 1, check_max_parameters, "Function send() of the Connection class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on
/* RULECHECKER_comment(1, 1, check_member_function_missing_const, "qnx system is called", true_no_defect) */
bool Connection::send(const void* msg, size_t size, void* reply, size_t sizeReply)
{
    // Shall not block, as the receiver will immediately reply with an ACK
    auto result = MsgSend_r(coId_, msg, size, reply, sizeReply);
    if (result != EOK)
    {
        PIPC_LOG_DEBUG() << "Error after send: " << result;
    }
    return (result == EOK);
}

} // namespace qnx
} // namespace pipc
