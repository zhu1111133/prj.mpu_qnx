#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "ShutdownTrigger.hpp"
#include "pm/IShutdownStateReceiver.hpp"

#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"

namespace stm
{
namespace pm
{

ShutdownTrigger::ShutdownTrigger(IShutdownSignalReceiver &notifier)
: _notifier{notifier}
{
    LOG_DEBUG;
}

ShutdownTrigger::~ShutdownTrigger()
{
    constexpr uint32_t unused = 0;
    if (unused >= 0)
    {
    }
}

bool ShutdownTrigger::Init() const
{
    return false;
}

void ShutdownTrigger::Run() const
{
}

bool ShutdownTrigger::Deinit() const
{
    return false;
}

void ShutdownTrigger::IPC_shutdownMsgHandler()
{
    LOG_DEBUG;
    _notifier.ShutdownSignalReceived();

    ipc::ShutdownP1RspMsg msg;
    ipc::MessageRouter::getInstance()->SendMessage(msg);
}

}  // namespace pm
}  // namespace stm
