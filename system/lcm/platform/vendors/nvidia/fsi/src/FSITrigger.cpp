#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "FSITrigger.hpp"
#include <cstdint>

namespace stm
{
namespace pm
{
/// fsi msg had a fix format: msgID + payload lenth + payload
/// current ony support one padyload msg
/// so kPayloadLenth fixed one byte
void FSITrigger::NotifyProcessIntegrity(uint8_t state)
{
    LOG_DEBUG;

    uint8_t buffer[kBufferSize]{kMsgIdNotifyMissionMode, kPayloadLenth, state};
    std::ignore = _fsi_handler.sendFSIMsg(&buffer[0], kBufferSize);
}

void FSITrigger::PowerStateNotify(pm::StateNotifyType state_notify_type)
{
    if (state_notify_type == pm::StateNotifyType::MACHINE_FG_SHUTDOWN_START)
    {
        LOG_DEBUG;

        uint8_t buffer[kBufferSize]{kMsgIdSignalShutdown, kPayloadLenth,SHUTDOWN_USER};
        std::ignore = _fsi_handler.sendFSIMsg(&buffer[0], kBufferSize);
    }
    else
    {
        //do nothing
    }
}

}  // namespace pm
}  // namespace stm
