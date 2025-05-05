#ifndef PM_INLUCDE_PM_START_SYNC_HPP
#define PM_INLUCDE_PM_START_SYNC_HPP

#include "einc/IEincStateObserver.hpp"
#include "EventLoop.hpp"
#include "RetriedRequester.hpp"
#include "EventHelper.hpp"
namespace stm
{

namespace pm
{

class HeartBeat : public ipc::IEincStateObserver
{
public:
    explicit HeartBeat(int32_t f_heartbeat_interval_ms,msg_loop::EventHelper &f_event_helper);
    ~HeartBeat() noexcept override;

    /// @brief should be called before einc register to receive connection notification
    void Init();

    void Stop();

    void Online() override;
    HeartBeat(const HeartBeat&) = delete;
    HeartBeat(const HeartBeat&&) = delete;
    HeartBeat& operator=(const HeartBeat&) = delete;
    HeartBeat& operator=(HeartBeat&&) = delete;
    void IPC_McuHeartBeatMsgHandler();

private:
    void startSyncFailed();
    void triggerHeartbeat();
    void handlePrepareShutdown(Message &msg) const;
private:
    msg_loop::EventHelper &_event_helper;
    using RepeatedTimer = msg_loop::RepeatedTimer<HeartBeat>;
    RepeatedTimer::Ptr _heartbeat_timer{nullptr};
    int32_t _heartbeat_interval_ms;
};

}  // namespace pm
}  // namespace stm
#endif  // PM_INLUCDE_PM_START_SYNC_HPP
