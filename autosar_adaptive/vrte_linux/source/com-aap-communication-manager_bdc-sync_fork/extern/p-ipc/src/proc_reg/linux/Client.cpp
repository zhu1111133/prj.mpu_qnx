/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/proc_reg/linux/Client.hpp"

namespace pipc
{
namespace proc_reg
{
ReturnCode Client::sendRequest(const ClientMsg& reqMsg, ServerMsg& repMsg)
{
    udsConnection_.close();
    ReturnCode ret = udsConnection_.connect(PIPC_DAEMON_PATH);
    if (ret != ReturnCode::kOk)
    {
        return ret;
    }

    ret = udsConnection_.send(reqMsg);
    if (ret != ReturnCode::kOk)
    {
        return ret;
    }

    bool success = udsConnection_.recv(repMsg);
    udsConnection_.close();
    return success? ReturnCode::kOk : ReturnCode::kGeneralError;
}

} // namespace proc_reg
} // namespace pipc
