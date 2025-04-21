#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "pm/CustomResetRequest.hpp" /*PRQA S 1060*/
#include "inc/Messages.h" /*PRQA S 1060*/

namespace stm
{
namespace pm
{

static ara::core::StringView TRIGGERIN_CUSTOM_RESET_REQUEST_INSTANCE = "1";

CustomResetRequest::CustomResetRequest()
  : _custom_reset_request_skeleton{ara::com::InstanceIdentifier(TRIGGERIN_CUSTOM_RESET_REQUEST_INSTANCE)}
  , _event_helper{EventId::EventAnonymous}
  , _sys_mode{ecu::SysModeType::Reserved}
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

    _event_helper.Start();
}

void CustomResetRequest::Stop()
{
    _custom_reset_request_skeleton.StopOfferService();
    _event_helper.Stop();
}

void CustomResetRequest::NotifySyncResult(bool result, ecu::SysModeType f_sys_mode)
{
    LOG_DEBUG;
    // ignored
    std::ignore = result;
    std::ignore = f_sys_mode;
}

void CustomResetRequest::NotifySysModeChanged(ecu::SysModeType f_sys_mode)
{
    LOG_DEBUG;

    _event_helper.PostTask([this, f_sys_mode] () -> void
    {
        _sys_mode = f_sys_mode;
    });
}

void CustomResetRequest::Reset()
{
    LOG_DEBUG;

    _event_helper.PostTask([this] () -> void
    {
#ifdef HW_PLATFORM_NV
        if (_sys_mode == ecu::SysModeType::SWUpdate)
        {
            LOG_INFO << "Reset called: to BL";
            ipc::ReqToSwupdateMsg msg;
            ipc::MessageRouter::getInstance()->SendMessage(msg);
        }
        else
        {
            LOG_INFO << "Reset called: just reset";
            ipc::ResetReqMsg msg(SOFT_RESET);
            ipc::MessageRouter::getInstance()->SendMessage(msg);
        }
#else
        LOG_INFO << "Reset called";
        ipc::ResetReqMsg msg(SOFT_RESET);
        ipc::MessageRouter::getInstance()->SendMessage(msg);
#endif
    });
}

ara::core::Future<ara::sm::CustomResetRequestDataType>
CustomResetRequest::implCustomReset(const ara::sm::CustomResetRequestDataType &type)
{
    LOG_INFO << "[Custom Reset] reset type : " << static_cast<uint32_t>(type.reset_type)
        << " deley time : " << type.reset_deley_time;

    ara::core::Promise<ara::sm::CustomResetRequestDataType> promise;

    Reset();

    promise.set_value(type);
    return promise.get_future();
}

}  // namespace pm
}  // namespace stm
