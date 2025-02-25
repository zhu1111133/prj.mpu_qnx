#ifndef VM_STATE_EXT_IF_HPP_INCLUDED
#define VM_STATE_EXT_IF_HPP_INCLUDED

#include "ara/sm/triggerinout_vmstate_skeleton.h"
#include "FutureEventHelper.hpp"
#include "IVmStateBroadcaster.hpp"
#include "nvdvms_types.h"

namespace stm
{

namespace launch
{
class AppStateCollector;
}
namespace vm
{
class TriggerInOutVmState : public IVmStateBroadcaster, public ara::sm::skeleton::TriggerInOut_VmStateSkeleton
{
public:
    TriggerInOutVmState();
    ~TriggerInOutVmState() noexcept override
	{
		constexpr uint32_t unused = 0;
		std::ignore = unused;
	}
    TriggerInOutVmState(TriggerInOutVmState const &) = delete;
    TriggerInOutVmState &operator = (TriggerInOutVmState const &) = delete;
    TriggerInOutVmState(TriggerInOutVmState &&) = delete;
    TriggerInOutVmState &operator = (TriggerInOutVmState &&) = delete;

    void Broadcast(ara::sm::AppMStateType state) override;

#ifndef VRTE_R2408
    void reportVMClientState(const string client_name, const ara::sm::VMClientReportType vm_type) override;
#else
    ara::core::Future<void, ara::core::ErrorCode> reportVMClientState(const string client_name, const ara::sm::VMClientReportType vm_type) override;
#endif
    void registVMClient(const string client_name, const uint8_t type) override;
    //void reportVMClientState(const string client_name, const ara::sm::VMClientReportType vm_type) override;

    ara::core::Future<ara::sm::OutputgetVMState> getVMState() override;
    void handleGetVMState(msg_loop::SeqId seq_id);

    void Start(launch::AppStateCollector *server);
    void Stop();

    msg_loop::EventHelper& _getEventHelper()
    {
        return _event_helper; /*PRQA S 4024*/
    }
private:
    static ara::sm::VMStateType castNvStateTo(NvDvmsState nv_state);
private:
    using DoPromiseType = ara::core::Variant<
        ara::core::Promise<ara::sm::OutputgetVMState>>;

    msg_loop::SyncEventHelper<DoPromiseType> _event_helper;
    launch::AppStateCollector *_server{nullptr};
};

}  // namespace vm
}  // namespace stm

#endif
