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

#include "pipc/proc_reg/linux/Client.hpp"

namespace pipc
{
namespace proc_reg
{
ReturnCode Client::sendRequest(const ClientMsg& reqMsg, ServerMsg& repMsg)
{
    if (udsConnection_.getFileDescriptor() == -1)
    {
        auto ret = udsConnection_.connect(PIPC_DAEMON_PATH);
        if (ret != ReturnCode::kOk)
        {
            return ret;
        }
    }

    auto ret = udsConnection_.send(reqMsg);
    if (ret != ReturnCode::kOk)
    {
        return ret;
    }

    bool success = udsConnection_.recv(repMsg);
    return success ? ReturnCode::kOk : ReturnCode::kGeneralError;
}

} // namespace proc_reg
} // namespace pipc
