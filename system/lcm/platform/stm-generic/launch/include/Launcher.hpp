#ifndef FG_STATE_CONTROL_HPP_INCLUDED
#define FG_STATE_CONTROL_HPP_INCLUDED

#include "esm/ISysModeObserver.hpp"
#include "FgStateCollector.hpp"
#include "AswLauncher.hpp"

#include "EventHelper.hpp"
#include "ConditionMetHelper.hpp"

namespace stm
{
namespace pm
{
class IProcessIntegrityNotifier;
}
namespace launch
{
enum class BswLaunchCondition : uint8_t
{
    MACHINE_FG_STARTUP,
};
class Launcher : public ISysModeObserver
{
public:
    using ConditionMetHelper = stm::ConditionMetHelper<Launcher, BswLaunchCondition>;

    Launcher(
        msg_loop::EventHelper &event_helper,
        FgStateCollector &fg_state_collector,
        AswLauncher &asw_launcher);

    Launcher(const Launcher&) = delete;
    Launcher(Launcher&& that) = delete;
    Launcher& operator=(const Launcher& that) = delete;
    Launcher& operator=(Launcher&&) = delete;

    ~Launcher() noexcept override
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }

    void Init() const;

    void Stop() const;

    void SetConditionMetHelper(ConditionMetHelper &condition_met_helper)
    {
        _condition_met_helper = &condition_met_helper; /*PRQA S 2516*/
    }
    void ConditionSatifiedNotify();

private:
    void NotifySyncResult(bool result, stm::ecu::SysModeType sys_mode) override;
    void NotifySysModeChanged(stm::ecu::SysModeType sys_mode) override;

    void handleInitialMachineStsMsg(Message &msg) const;
    void handlePrepareShutdownMsg(Message &msg);

    void startBSWIf() const;
    void stopBSW() const;
    void setFGState(const std::string &name, const std::string &state) const;
    void handleAliveTokenReqMsg(Message &msg) const;
    void handleFGStateSetResultMsg(Message &msg);

    void handleSettingNewState();

private:
    msg_loop::EventHelper &_event_helper;
    ecu::SysModeType _sys_mode;
    FgStateCollector &_fg_state_collector;
    AswLauncher &_asw_launcher;
    ConditionMetHelper *_condition_met_helper{nullptr};
};

}  // namespace launch
}  // namespace stm


#endif /*FG_STATE_CONTROL_HPP_INCLUDED */
