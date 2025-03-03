#define STM_LOG_CONTEXT ALL
#include "logging.hpp"
#include "inc/messages/StartUpSyncReqMsg.h"

#include "pm/StartSync.hpp"
#include "pm/PowerManager.hpp"

namespace stm
{
namespace pm
{

StartSync::StartSync()
: ipc::IEincStateObserver()
, _event_loop{"start_sync"}
{
    LOG_DEBUG;
}

void StartSync::Init()
{
    _event_loop.Start();
    _start_sync_timer = std::make_unique<OneshotTimer>(5*1000, *this, &StartSync::startSyncFailed);
    _event_loop.AttachTimer(*_start_sync_timer);
    std::ignore = _start_sync_timer->Enable();
}

void StartSync::Stop()
{
    _event_loop.DeattachTimer(*_start_sync_timer);
    _event_loop.Stop();
}

StartSync::~StartSync()
{
    constexpr uint32_t unused = 0;
    if (unused >= 0)
    {
    }
}

void StartSync::Online()
{
    LOG_DEBUG;

    ipc::StartUpSyncReqMsg msg;
    ipc::MessageRouter::getInstance()->SendMessage(msg);
}

void StartSync::startSyncFailed()
{
    LOG_ERROR << "start sync msg failed, need check";
}

void StartSync::IPC_StartSyncRspHandler() const
{
    LOG_DEBUG;
    _start_sync_timer->Disable();
}

}  // namespace pm
}  // namespace stm
