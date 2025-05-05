#define STM_LOG_CONTEXT ALL
#include "logging.hpp"
#include "inc/messages/StartUpSyncReqMsg.h"

#include "pm/HeartBeat.hpp"
#include "pm/PowerManager.hpp"
#include "inc/Messages.h"

namespace stm
{
namespace pm
{

HeartBeat::HeartBeat(int32_t f_heartbeat_interval_ms, msg_loop::EventHelper &f_event_helper)
: ipc::IEincStateObserver()
, _event_helper{f_event_helper}
, _heartbeat_interval_ms{f_heartbeat_interval_ms}
{
    LOG_DEBUG;
    _event_helper.RegisterEventCallback(
        MsgId::kPmShutdownPrepare,
        std::bind(&HeartBeat::handlePrepareShutdown, this, std::placeholders::_1));
}

void HeartBeat::Init()
{
    LOG_DEBUG;

    _heartbeat_timer = std::make_unique<RepeatedTimer>(_heartbeat_interval_ms, *this, &HeartBeat::triggerHeartbeat);
    _event_helper.AttachTimer(*_heartbeat_timer);
}

void HeartBeat::Stop()
{
    _event_helper.DeattachTimer(*_heartbeat_timer);
}

HeartBeat::~HeartBeat()
{
    constexpr uint32_t unused = 0;
    if (unused >= 0)
    {
    }
}

void HeartBeat::handlePrepareShutdown(Message &msg) const
{
    LOG_DEBUG;
    std::ignore = static_cast<evt::PrepareShutdownMsg&>(msg);    /*PRQA S  3076*/

    // prepare_shutdown received means that mcu is ready to shutdown,
    // heartbeat will not work
    std::ignore = _heartbeat_timer->Disable();
}


void HeartBeat::triggerHeartbeat()
{
    //LOG_DEBUG;
    ipc::SocHeartMsg msg;
    ipc::MessageRouter::getInstance()->SendMessage(msg);
}

void HeartBeat::Online()
{
    //LOG_DEBUG;
    std::ignore = _heartbeat_timer->Enable();
    //ipc::StartUpSyncReqMsg msg;
    //ipc::MessageRouter::getInstance()->SendMessage(msg);
}

void HeartBeat::IPC_McuHeartBeatMsgHandler()
{
    //LOG_DEBUG;
    //_start_sync_timer->Disable();
}

}  // namespace pm
}  // namespace stm
