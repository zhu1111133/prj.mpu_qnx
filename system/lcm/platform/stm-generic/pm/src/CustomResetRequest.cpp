#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "pm/CustomResetRequest.hpp" /*PRQA S 1060*/
#include "inc/Messages.h" /*PRQA S 1060*/

#include "McuProxy.hpp" /*PRQA S 1060*/

namespace stm
{
namespace pm
{

static ara::core::StringView TRIGGERIN_CUSTOM_RESET_REQUEST_INSTANCE = "1";

CustomResetRequest::CustomResetRequest(mcu::McuProxy &mcu_proxy)
: _mcu_proxy{mcu_proxy}
, _custom_reset_request_skeleton{ara::com::InstanceIdentifier(TRIGGERIN_CUSTOM_RESET_REQUEST_INSTANCE)}
{
    LOG_DEBUG;
}

void CustomResetRequest::Start()
{
    std::ignore = _custom_reset_request_skeleton.CustomResetRequest.RegisterSetHandler(
        [this] (ara::sm::CustomResetRequestDataType const type) -> ara::core::Future<ara::sm::CustomResetRequestDataType>
        { 
            return implCustomReset(type); 
        });

    const auto result = _custom_reset_request_skeleton.OfferService();
    if (!result.HasValue()) {
        const ara::core::ErrorCode error = result.Error();
        LOG_ERROR << "Custom Reset Request offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    } else {
        LOG_INFO << "Custom Reset Request offer service successfully";
    }
}

void CustomResetRequest::Stop()
{
    _custom_reset_request_skeleton.StopOfferService();
}

ara::core::Future<ara::sm::CustomResetRequestDataType>
CustomResetRequest::implCustomReset(const ara::sm::CustomResetRequestDataType &type)
{
    LOG_INFO << "[Custom Reset] reset type : " << static_cast<uint32_t>(type.reset_type)
        << " deley time : " << type.reset_deley_time;

    ara::core::Promise<ara::sm::CustomResetRequestDataType> promise;

    _mcu_proxy.Reset();

    promise.set_value(type);
    return promise.get_future();
}

}  // namespace pm
}  // namespace stm
