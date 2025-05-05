#ifndef LAUNCH_INCLUDE_TRIGGER_OUT_APPM_IF_HPP
#define LAUNCH_INCLUDE_TRIGGER_OUT_APPM_IF_HPP

#include "ara/sm/triggerout_appmstate_skeleton.h"
#include "FutureEventHelper.hpp"
#include "launch/IAppMStateBroadcaster.hpp"

namespace stm
{

namespace launch
{
class AppStateCollector;

class TriggerOutAppMIf : public IAppMStateBroadcaster, public ara::sm::skeleton::TriggerOut_AppMStateSkeleton
{
public:
    TriggerOutAppMIf();
    ~TriggerOutAppMIf() noexcept override
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }
    TriggerOutAppMIf(TriggerOutAppMIf const &) = delete;
    TriggerOutAppMIf &operator = (TriggerOutAppMIf const &) = delete;
    TriggerOutAppMIf(TriggerOutAppMIf &&) = delete;
    TriggerOutAppMIf &operator = (TriggerOutAppMIf &&) = delete;

    void SetAppStateCollector(launch::AppStateCollector &collector)
    {
        _collector = &collector;
    }

    msg_loop::EventHelper& _getEventHelper() &
    {
        return _event_helper;
    }
#ifndef VRTE_R2408
    void reportClientState(const string client_name, const ara::sm::ClientReportType app_type) override;
#else
    ara::core::Future<void, ara::core::ErrorCode> reportClientState(const string client_name, const ara::sm::ClientReportType app_type) override;
#endif
    ara::core::Future<ara::sm::OutputgetAppMState> getAppMState() override;

    void Broadcast(ara::sm::AppMStateType state) override;

    void Start();
    void Stop();

private:
    void handleGetAppMState(msg_loop::SeqId seq_id);

private:
    using DoPromiseType = ara::core::Variant<
        ara::core::Promise<ara::sm::OutputgetAppMState>>;

    msg_loop::SyncEventHelper<DoPromiseType> _event_helper;
    launch::AppStateCollector *_collector{nullptr};
};

}  // namespace launch
}  // namespace stm

#endif // LAUNCH_INCLUDE_TRIGGER_OUT_APPM_IF_HPP
