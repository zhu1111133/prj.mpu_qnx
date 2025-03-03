#define STM_LOG_CONTEXT LCH
#include "logging.hpp"

#include "ParameterUpdateResult.hpp"
#include "AswLauncher.hpp"

namespace stm
{
namespace launch
{

ParameterUpdateResult::ParameterUpdateResult(AswLauncher &asw_launcher)
: TriggerIn_Parameter_Update_ResultSkeleton{ara::com::InstanceIdentifier{ara::core::StringView("1")}}
, _asw_launcher{asw_launcher}
{
    LOG_DEBUG;

    const auto res = OfferService();
    if (res)
    {
        LOG_INFO << "Parameter Update Result offer service successfully";
    }
    else
    {
        const ara::core::ErrorCode error = res.Error();
        LOG_ERROR << "Parameter Update Result offer service failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}

void ParameterUpdateResult::Stop()
{
    static_cast<void>(this->StopOfferService());
}

#ifndef VRTE_R2408
void ParameterUpdateResult::notifyParameterUpdateResult(const ara::sm::PARAMETER_UPDATE_RESULT f_result)
{
    LOG_DEBUG;
    std::ignore = f_result;
    _asw_launcher.ParameterUpdated();
    /// don't care about parameterUpdateResult, use this method to notify parameter update done
}
#else
ara::core::Future<ara::sm::OutputnotifyParameterUpdateResult> ParameterUpdateResult::notifyParameterUpdateResult(const ara::sm::PARAMETER_UPDATE_RESULT f_result)
{
    LOG_DEBUG;
    static_cast<void>(f_result);
    _asw_launcher.ParameterUpdated();
    /// don't care about parameterUpdateResult, use this method to notify parameter update done

    ara::core::Promise<void> promise;
    promise.set_value();
    return promise.get_future();
}
#endif


}  // namespace launch
}  // namespace stm
