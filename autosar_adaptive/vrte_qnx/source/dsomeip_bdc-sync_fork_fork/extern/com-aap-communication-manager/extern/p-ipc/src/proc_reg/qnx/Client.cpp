//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "pipc/proc_reg/qnx/Client.hpp"

#include "pipc/qnx/Message.hpp"

namespace pipc
{
namespace proc_reg
{
ReturnCode Client::sendRequest(const ClientMsg& reqMsg, ServerMsg& repMsg)
{
    /* RULECHECKER_comment(1, 1, check_union_object, "SCA warning triggered by struct _pulse in qnx::Message.", true) */
    qnx::Message<ClientMsg> qnxReqMsg;
    qnxReqMsg.payload = reqMsg;
    auto success      = connection_.connect();
    if (success)
    {
        success = connection_.send(qnxReqMsg, repMsg);
    }
    return success ? ReturnCode::kOk : ReturnCode::kGeneralError;
}

} // namespace proc_reg
} // namespace pipc
