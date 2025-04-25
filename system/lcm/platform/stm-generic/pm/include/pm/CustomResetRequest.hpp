#ifndef POWER_MANAGER_CUSTOM_RESET_REQUEST_IMPL_HPP_INCLUDED
#define POWER_MANAGER_CUSTOM_RESET_REQUEST_IMPL_HPP_INCLUDED

#include "ara/sm/triggerin_custom_reset_request_skeleton.h"
#include "FutureEventHelper.hpp"
#include "ecu_state/EcuState_Enum.hpp"
#include "esm/ISysModeObserver.hpp"
namespace stm
{
namespace mcu
{
class McuProxy;
}

namespace pm
{

class CustomResetRequest : public ISysModeObserver
{
public:
    CustomResetRequest();
    ~CustomResetRequest() = default;
    void Reset();
    void Start();
    void Stop();
    CustomResetRequest(const CustomResetRequest&) = delete;
    CustomResetRequest(const CustomResetRequest&&) = delete;
    CustomResetRequest& operator=(const CustomResetRequest&) = delete;
    CustomResetRequest& operator=(CustomResetRequest&&) = delete;
protected:
    void NotifySyncResult(bool result, stm::ecu::SysModeType f_sys_mode) override;
    void NotifySysModeChanged(stm::ecu::SysModeType f_sys_mode) override;
private:
    ara::core::Future<ara::sm::CustomResetRequestDataType> implCustomReset(const ara::sm::CustomResetRequestDataType &type);

private:
    ara::sm::skeleton::TriggerIn_Custom_Reset_RequestSkeleton _custom_reset_request_skeleton;
    using DoPromiseType = ara::core::Variant<
        ara::core::Promise<ara::sm::CustomResetRequestDataType>>;

    msg_loop::SyncEventHelper<DoPromiseType> _event_helper;
    ecu::SysModeType _sys_mode;
};

}  // namespace pm
}  // namespace stm
#endif  // ECURESETREQUESTIMPL_HPP_INCLUDED
