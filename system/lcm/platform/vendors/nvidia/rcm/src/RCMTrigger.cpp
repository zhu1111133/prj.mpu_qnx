#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "RCMTrigger.hpp"
#include "inc/msg_router/MessageRouter.h"
#include "inc/messages/RcmReqMsg.h"

namespace stm
{
namespace rcm
{

void RCMTrigger::sendRCMRequestToMCU()
{
    LOG_DEBUG;
    ipc::RcmReqMsg rcmMsg{};
    ipc::MessageRouter::getInstance()->SendMessage(rcmMsg);
}

void RCMTrigger::NotifySyncResult(bool result, stm::ecu::SysModeType sys_mode)
{
    LOG_DEBUG;
    static_cast<void>(result);
    static_cast<void>(sys_mode);
}

void RCMTrigger::NotifySysModeChanged(stm::ecu::SysModeType sys_mode)
{
    LOG_DEBUG;

    if (sys_mode == stm::ecu::SysModeType::RCM)
    {
        sendRCMRequestToMCU();
    }
}

}  // namespace pm
}  // namespace stm
