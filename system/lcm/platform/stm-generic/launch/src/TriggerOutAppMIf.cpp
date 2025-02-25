#define STM_LOG_CONTEXT LCH
#include "logging.hpp"

#include "TriggerOutAppMIf.hpp"

#include "AppStateCollector.hpp"

namespace stm 
{
namespace launch 
{
static ara::core::StringView ARACOM_INSTANCEID_TRIGGEROUT_APPM_STATE = "1";

TriggerOutAppMIf::TriggerOutAppMIf()
: IAppMStateBroadcaster()
, ara::sm::skeleton::TriggerOut_AppMStateSkeleton(ara::com::InstanceIdentifier(ARACOM_INSTANCEID_TRIGGEROUT_APPM_STATE))
, _event_helper{EventId::EventAnonymous}
{
    LOG_DEBUG;
}

void TriggerOutAppMIf::Start()
{
    _event_helper.Start();

    const auto result = OfferService();
    if (!result.HasValue()) {
        const ara::core::ErrorCode error = result.Error();
        LOG_ERROR << "TriggerOutAppMIf offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    } else {
        LOG_INFO << "TriggerOutAppMIf offer service successfully";
    }
}

void TriggerOutAppMIf::Stop()
{
    StopOfferService();
    _event_helper.Stop();
}

#ifndef VRTE_R2408
void TriggerOutAppMIf::reportClientState(const string client_name, const ara::sm::ClientReportType app_type) /*PRQA S 2009*/
{
    LOG_DEBUG << "[" << client_name << "] report type:" << static_cast<int32_t>(app_type);

    launch::AppReportType type{launch::AppReportType::INVALID};
    if (app_type == ara::sm::ClientReportType::APP_INIT_DONE) {
        type = launch::AppReportType::INIT_DONE;
    } else if (app_type == ara::sm::ClientReportType::APP_DEINIT_DONE) {
        type = launch::AppReportType::DEINIT_DONE;
    } else {

    }
    _collector->AppStateReported(client_name.c_str(), type);
}
#else
ara::core::Future<void, ara::core::ErrorCode> TriggerOutAppMIf::reportClientState(const string client_name, const ara::sm::ClientReportType app_type) /*PRQA S 2009*/
{
    LOG_DEBUG << "[" << client_name << "] report type:" << static_cast<int32_t>(app_type);

    launch::AppReportType type{launch::AppReportType::INVALID};
    if (app_type == ara::sm::ClientReportType::APP_INIT_DONE) {
        type = launch::AppReportType::INIT_DONE;
    } else if (app_type == ara::sm::ClientReportType::APP_DEINIT_DONE) {
        type = launch::AppReportType::DEINIT_DONE;
    } else {

    }
    _collector->AppStateReported(client_name.c_str(), type);

    ara::core::Promise<void> promise;
    promise.set_value();
    return promise.get_future();
}
#endif

#if 0
void TriggerOutAppMIf::handleGetAppMState(msg_loop::SeqId seq_id)
{
    LOG_DEBUG;

    auto holder = _event_helper.Pop<ara::sm::OutputgetAppMState>(seq_id);
    auto* promise = holder.GetPromise();
    if (promise == nullptr) {
        LOG_WARN << "handleGetVMState promise nullptr, pls check";
        return;
    }

    promise->set_value(vm_state);
}
#endif

ara::core::Future<ara::sm::OutputgetAppMState> TriggerOutAppMIf::getAppMState()
{
    LOG_INFO << "getAppMState current not support";

    ara::core::Future<ara::sm::OutputgetAppMState> future;

    //_event_helper.HandleFutureTask(std::bind(&TriggerOutAppMIf::handleGetAppMState, this, std::placeholders::_1), future);  /*PRQA S  4126*/

    return future;
}

void TriggerOutAppMIf::Broadcast(ara::sm::AppMStateType state)
{
    LOG_DEBUG;

    auto allocate_result = Ev_NotifyAppMState.Allocate();
    // get non-const Ptr<ara::sm::VMServerNotifyData> version through std::move()
    auto appm_data = std::move(allocate_result).Value();

    appm_data->notify_appm_state = state; /*PRQA S 2976*/
    std::ignore = Ev_NotifyAppMState.Send(std::move(appm_data));
}

}  // namespace launch
}  // namespace stm
