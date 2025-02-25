#ifndef EXT_IF_PARAMETER_UPDATE_RESULT_HPP_INCLUDED
#define EXT_IF_PARAMETER_UPDATE_RESULT_HPP_INCLUDED

#include "ara/sm/triggerin_parameter_update_result_skeleton.h"

namespace stm
{
namespace launch
{

class AswLauncher;
class ParameterUpdateResult : public ::ara::sm::skeleton::TriggerIn_Parameter_Update_ResultSkeleton
{
public:
    explicit ParameterUpdateResult(AswLauncher &asw_launcher);
    void Stop();
    ~ParameterUpdateResult() override = default;
    ParameterUpdateResult(ParameterUpdateResult const &) = delete;
    ParameterUpdateResult& operator=(ParameterUpdateResult const &) = delete;
    ParameterUpdateResult(ParameterUpdateResult &&) = delete;
    ParameterUpdateResult& operator=(ParameterUpdateResult &&) = delete;
#ifndef VRTE_R2408
    void notifyParameterUpdateResult(const ara::sm::PARAMETER_UPDATE_RESULT f_result) override;
#else
    ara::core::Future<ara::sm::OutputnotifyParameterUpdateResult> notifyParameterUpdateResult(const ara::sm::PARAMETER_UPDATE_RESULT f_result) override;
#endif
private:
    AswLauncher &_asw_launcher;
};

}  // namespace launch
}  // namespace stm

#endif  // EXT_IF_PARAMETER_UPDATE_RESULT_HPP_INCLUDED
