#ifndef LAUNCH_INCLUDE_APP_STATE_COLLECTOR_HPP
#define LAUNCH_INCLUDE_APP_STATE_COLLECTOR_HPP

#include <vector>

#include "EventLoop.hpp"
#include "launch/app_list.hpp"
#include "pm/IPowerStateObserver.hpp"
#include "esm/ISysModeObserver.hpp"
#include "launch/IAswLaunchResultObserver.hpp"
#include "launch/IAppMStateBroadcaster.hpp"
#include "ConditionMetHelper.hpp"
namespace stm
{
namespace pm
{
class IPowerStateObserver;
class IAppInitDoneNotifier;
class IAppShutdownStateReceiver;
}

namespace launch
{

enum class AppStateCollectionCondition : uint8_t
{
    ASW_LAUNCH_DECISION_MADE,
    SYS_MODE_IS_ON
};

enum class AppReportType : uint8_t
{
    INIT_DONE = 1U,
    DEINIT_DONE = 8U,
    INVALID
};

class AppStateCollector
    : public pm::IPowerStateObserver
    , public ISysModeObserver
    , public IAswLaunchResultObserver
{
public:
    using ConditionMetHelper = stm::ConditionMetHelper<AppStateCollector, AppStateCollectionCondition>;

    AppStateCollector(
        pm::IAppInitDoneNotifier &init_done_notifier,
        pm::IAppShutdownStateReceiver &app_shutdown_state_receiver,
        launch::IAppMStateBroadcaster &broadcaster);
    ~AppStateCollector() noexcept override
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }

    AppStateCollector(AppStateCollector const &) = delete;
    AppStateCollector &operator = (AppStateCollector const &) = delete;
    AppStateCollector(AppStateCollector &&) = delete;
    AppStateCollector &operator = (AppStateCollector &&) = delete;

    void Init();
    void Run();
    void Stop();

    /// @brief received report info from app
    /// @param client_name 
    /// @param type 
    void AppStateReported(const std::string &client_name, AppReportType type);

    void NotifySyncResult(bool result, stm::ecu::SysModeType sys_mode) override;
    void NotifySysModeChanged(stm::ecu::SysModeType sys_mode) override;

    /// @brief receive shutdown notification to start denit phase, if timeout, 
    ///        will also receive denit failed notification
    /// @param state_notify_type 
    void PowerStateNotify(pm::StateNotifyType state_notify_type) override;

    /// @brief if asw decided(launch or not), then start the reporter collect process
    void AswLaunchResult(bool is_ready_launch) override;

    void ConditionSatifiedNotify() const;

    void SetConditionMetHelper(ConditionMetHelper &condition_met_helper)
    {
        _condition_met_helper = &condition_met_helper; /*PRQA S 2516*/
    }

private:
    /// @brief build report list in 2 phase: startup and shutdown notifify received
    void buildReportList();
    void printNonReportClient();

    void initDoneCollectTimeout();

    void removeReportersNotIn(ecu::SysModeType sys_mode);

private:
    ecu::SysModeType _sys_mode;
    pm::IAppInitDoneNotifier &_init_done_notifier;
    std::vector<launch::AppName> _app_not_report_list{};
    launch::CollectionState _collection_state;
    msg_loop::EventLoop _event_loop;

    using OneshotTimer = msg_loop::OneshotTimer<AppStateCollector>;
    OneshotTimer::Ptr _init_done_collect_timer{};

    ConditionMetHelper *_condition_met_helper{nullptr};

    pm::IAppShutdownStateReceiver& _app_shutdown_state_receiver;
    launch::IAppMStateBroadcaster &_broadcaster;
};

}  // namespace launch

template<>
template<>
inline void launch::AppStateCollector::ConditionMetHelper::AddCondition<launch::AppStateCollectionCondition::SYS_MODE_IS_ON>() /*PRQA S 1730*/
{
    if (_startup_state != CheckState::CHECKING) {
        return;
    }
    _conditions.push_back(launch::AppStateCollectionCondition::SYS_MODE_IS_ON);
}

}  // namespace stm

#endif // LAUNCH_INCLUDE_APP_STATE_COLLECTOR_HPP
