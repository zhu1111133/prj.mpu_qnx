#ifndef COMMON_PM_IPOWER_STATE_OBSERVER_HPP
#define COMMON_PM_IPOWER_STATE_OBSERVER_HPP

namespace stm
{
namespace pm
{

enum class StateNotifyType : uint8_t
{
    APP_SHUTDOWN_START = 0,
    APP_SHUTDOWN_TIMEOUT,
    MACHINE_FG_SHUTDOWN_START,
};

class IPowerStateObserver
{
public:
    virtual void PowerStateNotify(StateNotifyType state_notify_type) = 0;
    virtual ~IPowerStateObserver() noexcept = default;
};

}  // namespace pm
}  // namespace stm
#endif /* COMMON_PM_IPOWER_STATE_OBSERVER_HPP */
