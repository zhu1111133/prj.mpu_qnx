#include "ShutdownPrepareListener.hpp"
#include "log/Log.hpp"

namespace prd
{
namespace lcm
{

ShutdownPrepareListener::~ShutdownPrepareListener()
{

}

void ShutdownPrepareListener::receiveNotifyOsmState(IShutdownPrepareNotifier &notifier) const 
{
    const auto result = osm_state_proxy_->Notifier.GetNewSamples(
        [&notifier] (const ara::com::SamplePtr<const ara::sm::OsmStateType> &osm_state) /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        {
            switch (*osm_state) /*PRQA S 4018 ++ #RB_DEVIATION_PJ-W3_qacpp_4018*/
            {
            case ara::sm::OsmStateType::kOsmPrepareShutdownEntered:
            {
                PRD_Log(Severity::WARN, "kOsmPrepareShutdownEntered");
                notifier.shutdownPrepare();
                break;
            }
            default:
            {
                break;
            }
            }
        });
    
    if (!result.HasValue()) {
        PRD_Log(Severity::ERROR, "no data samples received");
    }
}

void ShutdownPrepareListener::Register(IShutdownPrepareNotifier &notifier)
{
    auto handler = [this, &notifier] (ara::com::ServiceHandleContainer<ara::sm::proxy::TriggerOut_OsmStateProxy::HandleType> container, ara::com::FindServiceHandle handle) -> void
    {
        const auto ignored = subscribe(container, notifier);
        static_cast<void>(ignored);
    };

    const ara::com::InstanceIdentifier inst_id("1");
    const auto handle_result = ara::sm::proxy::TriggerOut_OsmStateProxy::StartFindService(handler, inst_id);
    if (handle_result.HasValue()) {
        _handle = handle_result.Value();
    }
    else
    {
        PRD_Log(Severity::ERROR, "check why handle_result value is null");
    }
}

bool ShutdownPrepareListener::subscribe(ara::com::ServiceHandleContainer<ara::sm::proxy::TriggerOut_OsmStateProxy::HandleType> container, IShutdownPrepareNotifier &notifier)
{
    PRD_Log(Severity::INFO, "enter subscribe");
    bool ret{true};

    if (0 == container.size()) {
        PRD_Log(Severity::ERROR, "container size is empty, check why");
        ret = false;
        return ret;
    }

    PRD_Log(Severity::INFO, "subscribe OK");
    osm_state_proxy_ = std::make_unique<ara::sm::proxy::TriggerOut_OsmStateProxy>(container[0U]);
    auto ignored = osm_state_proxy_->Notifier.Subscribe(1U);
    static_cast<void>(ignored);
    ignored = osm_state_proxy_->Notifier.SetReceiveHandler(
        [&notifier, this] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        {
            receiveNotifyOsmState(notifier);
        });
    static_cast<void>(ignored);

    PRD_Log(Severity::INFO, "exit subscribe");
    return ret;
}

void ShutdownPrepareListener::UnRegister()
{
    ara::sm::proxy::TriggerOut_OsmStateProxy::StopFindService(_handle);
    if (osm_state_proxy_ != nullptr) {
        osm_state_proxy_->Notifier.Unsubscribe();
    }
}

}  // namespace lcm
}  // namespace prd
