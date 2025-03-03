#ifndef LAUNCH_INCLUDE_ASW_LAUNCHER_HPP
#define LAUNCH_INCLUDE_ASW_LAUNCHER_HPP

#include <unordered_map>
#include <functional>
#include <vector>
#include <memory>
#include <type_traits>

#include "ecu_state/EcuState_Enum.hpp"
#include "launch/Launch_Enum.hpp"
#include "IStartupPhaseNotifier.hpp"
#include "pm/IPowerStateObserver.hpp"
#include "EventHelper.hpp"
#include "ConditionMetHelper.hpp"
#include "esm/IEcuModeEventNotifier.hpp"
#include "launch/IAswLaunchResultObserver.hpp"
namespace stm
{

namespace launch
{

class AswLauncher
    : public IStartupPhaseNotifier
    , public pm::IPowerStateObserver
{
public:
    using ConditionMetHelper = stm::ConditionMetHelper<AswLauncher, AswLaunchCondition>;

    AswLauncher(
        msg_loop::EventHelper &event_helper,
        bool in_clone_state,
        const std::vector<ecu::SysModeType> &allowed_sys_modes);
    ~AswLauncher() noexcept override
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }
    AswLauncher(const AswLauncher&) = delete;
    AswLauncher(AswLauncher&& that) = delete;
    AswLauncher& operator=(const AswLauncher& that) = delete;
    AswLauncher& operator=(AswLauncher&&) = delete;

    /// @brief receive notification from other module
    void ParameterUpdated();

    void Init();
    void Run();

    void SetConditionMetHelper(ConditionMetHelper &condition_met_helper)
    {
        _condition_met_helper = &condition_met_helper; /*PRQA S 2516*/
    }

    /// @brief receiving ecu mode sync result
    /// @param result 
    void HandleSocModeSyncResult(bool result);
    /// @brief asw rely on sysmode result
    void sysModeStartResult(bool result);
    /// @brief asw function group could be OFF
    void HandleTerminate();

    /// @brief take action according to startup_state, like from CF to ON
    /// @param sys_mode 
    void HandleSettingNewState(ecu::SysModeType sys_mode);

    void AddObserver(IAswLaunchResultObserver *observer)
    {
        _observers.push_back(observer);
    }

    void CreateEcuModeSyncTimer()
    {
        _ecu_mode_sync_timer = std::make_unique<OneshotTimer>(60 * 1000, *this, &AswLauncher::ecuModeSyncResultTimeout);
    }

    void CreateUpdateParameterTimer()
    {
        _parameter_timer = std::make_unique<OneshotTimer>(15 * 1000, *this, &AswLauncher::updateParameterTimeout);
    }

    void ConditionSatifiedNotify() const;

private:
    void InitDone() override;
    void PowerStateNotify(pm::StateNotifyType state_notify_type) override;

    void updateParameterTimeout();
    void ecuModeSyncResultTimeout();


    void conditionSatisfied(AswLaunchCondition condition);
    /// @brief if condition not meet, do not care what it is
    void conditionFailed();

    void startAswIf() const;
    void stopAsw() const;
    void setFGState(const std::string &name, const std::string &state) const;

private:
    msg_loop::EventHelper &_event_helper;
    ecu::SysModeType _sys_mode;
    const bool _in_clone_state;
    ConditionMetHelper *_condition_met_helper{nullptr};
    using OneshotTimer = msg_loop::OneshotTimer<AswLauncher>;
    OneshotTimer::Ptr _parameter_timer;
    OneshotTimer::Ptr _ecu_mode_sync_timer;
    const std::vector<ecu::SysModeType> _allowed_sys_modes;
    mutable bool _is_asw_fg_launched{false};

    std::vector<IAswLaunchResultObserver*> _observers{};
};

}  // namespace launch

template<>
template<>
inline void launch::AswLauncher::ConditionMetHelper::AddCondition<launch::AswLaunchCondition::ECU_MODE_MODE_CHECK_PASS>() /*PRQA S 1730*/
{
    if (_startup_state != CheckState::CHECKING) {
        return;
    }
    _conditions.push_back(launch::AswLaunchCondition::ECU_MODE_MODE_CHECK_PASS);
    _owner.CreateEcuModeSyncTimer();
}

template<>
template<>
inline void launch::AswLauncher::ConditionMetHelper::AddCondition<launch::AswLaunchCondition::PARAMETER_UPDATE_OK>() /*PRQA S 1730*/
{
    if (_startup_state != CheckState::CHECKING) {
        return;
    }
    _conditions.push_back(launch::AswLaunchCondition::PARAMETER_UPDATE_OK);
    _owner.CreateUpdateParameterTimer();
}

}  // namespace stm

#endif /* LAUNCH_INCLUDE_ASW_LAUNCHER_HPP */
