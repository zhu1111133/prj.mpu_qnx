#define STM_LOG_CONTEXT VM
#include "logging.hpp"

#include "TriggerInOutVmState.hpp"
#include "nvdvms_client.h"

#include "AppStateCollector.hpp"

namespace stm 
{
namespace vm 
{
const ara::core::StringView ARACOM_INSTANCEID_TRIGGEROUT_VMSTATE = "1";

TriggerInOutVmState::TriggerInOutVmState()
: IVmStateBroadcaster()
, ara::sm::skeleton::TriggerInOut_VmStateSkeleton(ara::com::InstanceIdentifier(ARACOM_INSTANCEID_TRIGGEROUT_VMSTATE))
, _event_helper{EventId::EventAnonymous}
{
    LOG_DEBUG;
}

void TriggerInOutVmState::Start(launch::AppStateCollector *server)
{
    _event_helper.Start();
    _server = server;

    auto result = OfferService();
    if (!result.HasValue()) {
        ara::core::ErrorCode error = result.Error();
        LOG_ERROR << "TriggerInOutVmState offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    } else {
        LOG_INFO << "TriggerInOutVmState offer service successfully";
    }
}

void TriggerInOutVmState::Stop()
{
    StopOfferService();
    _event_helper.Stop();
    _server = nullptr;

}

void TriggerInOutVmState::registVMClient(const string client_name, const uint8_t type) /*PRQA S 2009*/
{
    static_cast<void>(client_name);
    static_cast<void>(type);

    // LOG_ERROR << "interface abandoned, pls check";
}

void TriggerInOutVmState::reportVMClientState(const string client_name, const ara::sm::VMClientReportType vm_type) /*PRQA S 2009*/
{
    LOG_DEBUG << "[" << client_name << "] report type:" << static_cast<int32_t>(vm_type);

    launch::AppReportType type{launch::AppReportType::INVALID};
    if (vm_type == ara::sm::VMClientReportType::NVDVMS_INIT_DONE) {
        type = launch::AppReportType::INIT_DONE;
    } else if (vm_type == ara::sm::VMClientReportType::NVDVMS_DEINIT_DONE) {
        type = launch::AppReportType::DEINIT_DONE;
    } else {

    }
    _server->AppStateReported(client_name.c_str(), type);
}

void TriggerInOutVmState::handleGetVMState(msg_loop::SeqId seq_id)
{
    LOG_DEBUG;

    auto holder = _event_helper.Pop<ara::sm::OutputgetVMState>(seq_id);
    auto* promise = holder.GetPromise();
    if (promise == nullptr) {
        LOG_WARN << "handleGetVMState promise nullptr, pls check";
        return;
    }

    NvDvmsState nv_state = NVDVMS_MAX;

    ara::sm::OutputgetVMState vm_state;

    NvDvmsStatus result = nvdvms_get_vm_state(&nv_state);
    if (result != NvDvmsSuccess) {
        LOG_ERROR << "nvdvms_get_vm_state call failed with error:" << result;
    } else {
        LOG_DEBUG << "Get current nv state : " << std::to_string(static_cast<uint8_t>(nv_state));
    }

    vm_state.cur_vm_state = castNvStateTo(nv_state); /*PRQA S 2976*/

    promise->set_value(vm_state);
}

ara::core::Future<ara::sm::OutputgetVMState> TriggerInOutVmState::getVMState()
{
    LOG_INFO;

    ara::core::Future<ara::sm::OutputgetVMState> future;
    _event_helper.HandleFutureTask(std::bind(&TriggerInOutVmState::handleGetVMState, this, std::placeholders::_1), future);  /*PRQA S  4126*/

    return future;
}

void TriggerInOutVmState::Broadcast(ara::sm::VMStateType state)
{
    LOG_DEBUG;

    auto allocate_result = Ev_NotifyVMStates.Allocate();
    // get non-const Ptr<ara::sm::VMServerNotifyData> version through std::move()
    auto vm_data = std::move(allocate_result).Value();

    vm_data->notify_vm_state = state; /*PRQA S 2976*/
    std::ignore = Ev_NotifyVMStates.Send(std::move(vm_data));
}

ara::sm::VMStateType TriggerInOutVmState::castNvStateTo(NvDvmsState nv_state)
{
    ara::sm::VMStateType native_state = ara::sm::VMStateType::NVDVMS_MAX;
    switch (nv_state)
    {
        case NvDvmsState::NVDVMS_INIT:
        {
            native_state = ara::sm::VMStateType::NVDVMS_INIT;
        }
        break;
        case NvDvmsState::NVDVMS_INIT_DONE:
        {
            native_state = ara::sm::VMStateType::NVDVMS_INIT_DONE;
        }
        break;
        case NvDvmsState::NVDVMS_OPERATIONAL_START:
        {
            native_state = ara::sm::VMStateType::NVDVMS_OPERATIONAL_START;
        }
        break;
        case NvDvmsState::NVDVMS_OPERATIONAL:
        {
            native_state = ara::sm::VMStateType::NVDVMS_OPERATIONAL;
        }
        break;
        case NvDvmsState::NVDVMS_SUSPEND_START:
        {
            native_state = ara::sm::VMStateType::NVDVMS_SUSPEND_START;
        }
        break;
        case NvDvmsState::NVDVMS_SUSPEND:
        {
            native_state = ara::sm::VMStateType::NVDVMS_SUSPEND;
        }
        break;
        case NvDvmsState::NVDVMS_RESUME_START:
        {
            native_state = ara::sm::VMStateType::NVDVMS_RESUME_START;
        }
        break;
        case NvDvmsState::NVDVMS_RESUME:
        {
            native_state = ara::sm::VMStateType::NVDVMS_RESUME;
        }
        break;
        case NvDvmsState::NVDVMS_RESUME_DONE:
        {
            native_state = ara::sm::VMStateType::NVDVMS_RESUME_DONE;
        }
        break;
        case NvDvmsState::NVDVMS_DEINIT_PREPARE:
        {
            native_state = ara::sm::VMStateType::NVDVMS_DEINIT_PREPARE;
        }
        break;
        case NvDvmsState::NVDVMS_DEINIT_START:
        {
            native_state = ara::sm::VMStateType::NVDVMS_DEINIT_START;
        }
        break;
        case NvDvmsState::NVDVMS_DEINIT:
        {
            native_state = ara::sm::VMStateType::NVDVMS_DEINIT;
        }
        break;
        case NvDvmsState::NVDVMS_DEINIT_REBOOT:
        {
            native_state = ara::sm::VMStateType::NVDVMS_DEINIT_REBOOT;
        }
        break;
        default:
        {
            native_state = ara::sm::VMStateType::NVDVMS_MAX;
        }
        break;
    }

    return native_state;
}

}  // namespace vm
}  // namespace stm
