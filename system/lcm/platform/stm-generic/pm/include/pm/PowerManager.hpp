#ifndef POWER_MANAGER_SERVER_H
#define POWER_MANAGER_SERVER_H

#include "inc/IMessage.hpp"

#include "EventHelper.hpp"
#include "evt/message_power_manager.hpp"
#include "pm/IShutdownStateReceiver.hpp"
#include "pm/IPowerStateObserver.hpp"

#include "ecu_state/EcuState_Enum.hpp"
namespace stm
{
namespace pm
{
class IErrorReporter;
class PowerManager 
    : public IShutdownSignalReceiver
    , public IAppShutdownStateReceiver
    , public IBSWShutdownStateReceiver
    , public IMachineFgShutdownStateReceiver
{
public:
    PowerManager(IErrorReporter &error_reporter, msg_loop::EventHelper& f_event_helper);
    ~PowerManager() noexcept override
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }

    void Init();
    void Run() const;
    void Stop() const;
    void AddObserver(IPowerStateObserver *observer);

    /// @brief used to receive shutdown request, like from MCU / GPIO
    void ShutdownSignalReceived() override;

    /// @brief apps registered are all reported or timeout
    void AppShutdownPhaseFinished() override;

    /// @brief base software registered are all reported or timeout
    void BSWShutdownPhaseFinished() override;

    /// @brief ready to enter os shutdown phase, no response from here
    void MachineFgShutdownPhaseFinished() override;

    void P2ShutdownStart();

    void notifyPowerState(StateNotifyType state_notify_type);
    PowerManager(const PowerManager&) = delete;
    PowerManager(const PowerManager&&) = delete;
    PowerManager& operator=(const PowerManager&) = delete;
    PowerManager& operator=(PowerManager&&) = delete;

    void IPC_mcuResetRspMsgHander() const;
    void IPC_shutdownP2MsgHandler() const;

private:
    void doAppShutdownPhaseFinished();
    void doBSWShutdownPhaseFinished();
    void doMachineFgShutdownPhaseFinished();
    void doP2ShutdownStart();

    void postRunTimeout();
    void prepareShutdownTimeout();
    void machinefgShutdownTimeout();
    void p2StartTimeout();

    void handleAliveTokenReqMsg(Message &msg) const;
    void handleFgmExecutionErrorMsg(Message &msg) const;

private:
    IErrorReporter &_error_reporter;
    msg_loop::EventHelper& _event_helper;

    using OneshotTimer = msg_loop::OneshotTimer<PowerManager>;
    OneshotTimer::Ptr _state_timer{nullptr};

    std::vector<IPowerStateObserver*> _observers;
    ShutdownType _shutdown_type;
};

}  // namespace pm
}  // namespace stm

#endif
