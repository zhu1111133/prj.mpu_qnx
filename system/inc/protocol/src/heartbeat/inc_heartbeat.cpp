#include <mutex>
#include "log/logger.h"
#include "error/error_code.h"
#include "frame/inc_frame.h"
#include "monitor/inc_monitor.h"
#include "heartbeat/inc_heartbeat.h"
#include "inc_protocol/inc_router.h"


// class IncRouter;

namespace platform {
namespace inc {

/**
 * @brief Definition of HeartbeatUnit
 * 
 */
HeartbeatUnit::HeartbeatUnit()
    : _counter(0)
    , _time_left(TIMEOUT_DURATION)
    , _send_hb_msg(false)
    , _timer_work(false)
    , _do_loop(false)
    , _router(nullptr)
    , _thread(nullptr)
    , _node_id(0)
{
}

void HeartbeatUnit::setRouter(std::shared_ptr<IRouter> router)
{
    _router = router;
}

void HeartbeatUnit::start()
{
    INC_LOGI << "HeartbeatUnit::start";
    _do_loop = true;
    _thread = std::make_unique<std::thread>(&HeartbeatUnit::loopHeartbeat, this);
}

void HeartbeatUnit::stop()
{
    INC_LOGI << "HeartbeatUnit::stop";
    _do_loop = false;
    if ((_thread != nullptr) && (_thread->joinable())) {
        _thread->join();
    }
}

/* PRQA S 4741 EOF #RB_DEVIATION_PJ-W3_qacpp_4741 */
void HeartbeatUnit::loopHeartbeat()
{
    const std::string th_name = "loopHeartbeat" + std::to_string(_node_id);
    static_cast<void>(pthread_setname_np(pthread_self(), th_name.c_str()));

    INC_LOGI << "ENTER loopHeartbeat";
    int32_t hb_5s_count = 0;
    /*PRQA S 3145 EOF #The is false positive.*/
    /*PRQA S 4079 EOF #The is false positive.*/
    while(_do_loop)
    {
        if(_send_hb_msg)
        {
            if(hb_5s_count % 50 == 0) //every 5 seconds, send heartbeat once
            {
                const int32_t handle_ret = _router->sendHeartbeat(_node_id, _counter);

                if(handle_ret != ERR_NONE)
                {
                    INC_LOGE << "Failed to sendHeartbeat in loopHeartbeat, " << "counter : " << _counter;
                    IncMonitor::getInstance()->raiseError(_node_id, 0x00, CHAN_ID_INC_INTERNAL, handle_ret);
                }

                incrCounter();
            }
            ++ hb_5s_count;
        }
        else
        {
            hb_5s_count = 0;
        }

        if(_timer_work)
        {
            if(decrTimeleft() < 0)
            {
                //Timeout of hearbeat monitor timer
                INC_LOGE << "Timeout of waiting Heartbeat frame, consider INC link break.  Node : " << static_cast<int32_t>(_node_id);

                //raise INC error and safety error
                IncMonitor::getInstance()->raiseError(_node_id, 0x00, CHAN_ID_INC_INTERNAL, ERR_LINK_LOST);
                const std::lock_guard<std::mutex> lock(DataPassage::_mtx);
                DataPassage::_receiver->onReceive(_node_id, CHAN_ID_INC_INTERNAL, ERR_LINK_LOST, nullptr, 0);

                //reset heartbeat timer and start
                resetTimer();
                startTimer();
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    INC_LOGI << "EXIT loopHeartbeat";
}

void HeartbeatUnit::startSendHeartbeat()
{
    //INC_LOGI << "HeartbeatUnit::startSendHeartbeat, _send_hb_msg = " << (int32_t)_send_hb_msg;
    /*PRQA S 3145 1 #The is false positive.*/
    if(!_send_hb_msg)
    {
        _send_hb_msg = true;
    }
}

void HeartbeatUnit::stopSendHeartbeat()
{
    INC_LOGI << "HeartbeatUnit::stopSendHeartbeat, _send_hb_msg = " << static_cast<int32_t>(_send_hb_msg);
    _send_hb_msg = false;
}

void HeartbeatUnit::startTimer()
{
    //INC_LOGI << "HeartbeatUnit::startTimer, _timer_work = " << _timer_work;
    /*PRQA S 3145 1 #The is false positive.*/
    if(!_timer_work)
    {
        _timer_work = true;
    }
}

void HeartbeatUnit::stopTimer()
{
    INC_LOGI << "HeartbeatUnit::stopTimer, _timer_work = " << _timer_work;
    _timer_work = false;
}

void HeartbeatUnit::handleHeartbeatFrameData()
{
    resetTimer();
    startTimer();
    startSendHeartbeat();
}

}
}
