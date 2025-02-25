#ifndef POWER_MANAGER_CUSTOM_RESET_REQUEST_IMPL_HPP_INCLUDED
#define POWER_MANAGER_CUSTOM_RESET_REQUEST_IMPL_HPP_INCLUDED

#include "ara/sm/triggerin_custom_reset_request_skeleton.h"

namespace stm
{
namespace mcu
{
class McuProxy;
}

namespace pm
{

class CustomResetRequest
{
public:
    explicit CustomResetRequest(mcu::McuProxy &mcu_proxy);
    ~CustomResetRequest() = default;

    void Start();
    void Stop();
    CustomResetRequest(const CustomResetRequest&) = delete;
    CustomResetRequest(const CustomResetRequest&&) = delete;
    CustomResetRequest& operator=(const CustomResetRequest&) = delete;
    CustomResetRequest& operator=(CustomResetRequest&&) = delete;

private:
    ara::core::Future<ara::sm::CustomResetRequestDataType> implCustomReset(const ara::sm::CustomResetRequestDataType &type);

private:
    mcu::McuProxy &_mcu_proxy;
    ara::sm::skeleton::TriggerIn_Custom_Reset_RequestSkeleton _custom_reset_request_skeleton;
};

}  // namespace pm
}  // namespace stm
#endif  // ECURESETREQUESTIMPL_HPP_INCLUDED
