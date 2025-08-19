/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/proc_reg/qnx/Client.hpp"

#include "pipc/qnx/Message.hpp"

namespace pipc
{
namespace proc_reg
{
ReturnCode Client::sendRequest(const ClientMsg& reqMsg, ServerMsg& repMsg)
{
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
