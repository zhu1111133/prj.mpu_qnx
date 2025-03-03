#ifndef PM_INLUCDE_PM_START_SYNC_HPP
#define PM_INLUCDE_PM_START_SYNC_HPP

#include "einc/IEincStateObserver.hpp"
#include "EventLoop.hpp"

namespace stm
{

namespace pm
{

class StartSync : public ipc::IEincStateObserver
{
public:
    explicit StartSync();
    ~StartSync() noexcept override;

    /// @brief should be called before einc register to receive connection notification
    void Init();

    void Stop();

    void Online() override;
    StartSync(const StartSync&) = delete;
    StartSync(const StartSync&&) = delete;
    StartSync& operator=(const StartSync&) = delete;
    StartSync& operator=(StartSync&&) = delete;
    void IPC_StartSyncRspHandler() const;

private:
    void startSyncFailed();
private:
    msg_loop::EventLoop _event_loop;
    using OneshotTimer = msg_loop::OneshotTimer<StartSync>;
    OneshotTimer::Ptr _start_sync_timer{nullptr};
};

}  // namespace pm
}  // namespace stm
#endif  // PM_INLUCDE_PM_START_SYNC_HPP
