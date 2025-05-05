/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================
#ifndef INC_HEART_BEAT_H
#define INC_HEART_BEAT_H

#include <mutex>
#include <atomic>
#include <memory>
#include <thread>

namespace platform {
namespace inc {

constexpr int32_t TIMEOUT_DURATION = 100; //unit 100ms

class IRouter;

class HeartbeatUnit {
public:
    explicit HeartbeatUnit();
    ~HeartbeatUnit() = default;

    inline void resetCounter()
    {
        _counter.store(0);
    }

    inline void incrCounter()
    {
        _counter.fetch_add(1);
    }

    inline void resetTimer()
    {
        const std::lock_guard<std::mutex> lck (_mtx_time_left);
        _time_left = TIMEOUT_DURATION;
    }

    inline int32_t decrTimeleft()
    {
        int32_t ret = 0;
        const std::lock_guard<std::mutex> lck (_mtx_time_left);

        -- _time_left;

        if(_time_left <= 0)
        {
            ret = -1;
        }

        return ret;
    }

    void setNodeId(const uint8_t node_id)
    {
        _node_id = node_id;
    }
    void start();
    void loopHeartbeat();
    void stop();

    void startSendHeartbeat();
    void stopSendHeartbeat();
    void startTimer();
    void stopTimer();
    void handleHeartbeatFrameData();
    void setRouter(std::shared_ptr<IRouter> router);

private:
    std::atomic<uint32_t> _counter;
    int32_t _time_left;
    std::mutex  _mtx_time_left{};
    std::atomic<bool> _send_hb_msg;
    std::atomic<bool> _timer_work;
    std::atomic<bool> _do_loop;
    std::shared_ptr<IRouter> _router;
    std::unique_ptr<std::thread> _thread;
    uint8_t _node_id;

    HeartbeatUnit(const HeartbeatUnit&);
    HeartbeatUnit& operator=(const HeartbeatUnit&)&;
};

}
}

#endif
