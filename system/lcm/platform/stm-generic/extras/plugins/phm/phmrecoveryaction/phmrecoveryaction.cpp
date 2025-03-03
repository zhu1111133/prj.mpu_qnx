#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "phmrecoveryaction.hpp"


namespace stm
{
namespace eh
{

static constexpr const uint32_t INVALID_SUPERVISION_TYPE = 0xFFFFFFFFULL;

CPhmRecoveryAction::CPhmRecoveryAction(const ara::core::InstanceSpecifier& instance,
                                       const ecucfg::CIConfigManager&            f_ecucfg)
    : ara::phm::RecoveryAction(instance)
    , _event_helper(msg_loop::EventId::EventAnonymous)
{
    LOG_DEBUG;
    std::ignore = f_ecucfg;

    _event_helper.Start();
    const auto res = Offer();
    if (res.HasValue() == false)
    {
        const ara::core::ErrorCode error{res.Error()};
        LOG_ERROR << "Offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
    else
    {
        LOG_INFO << "Phm Recovery Action offer service successfully";
    }
}

void CPhmRecoveryAction::Stop()
{
    StopOffer();
    _event_helper.Stop();
}

#ifndef VRTE_R2408
void CPhmRecoveryAction::RecoveryHandler(const ara::exec::ExecutionErrorEvent& f_executionError,
                                         ara::phm::TypeOfSupervision           f_supervision)
{
    using SupervisionType = evt::SupervisionType;
    const auto fgName = std::string(f_executionError.functionGroup.short_name.data());
    LOG_INFO << "CPhmRecoveryAction::RecoveryHandler: function group \"" << fgName << "\" error event \""
               << f_executionError.executionError << "\"";

    auto supervision = SupervisionType::NO_TYPE;
    if (f_supervision == ara::phm::TypeOfSupervision::AliveSupervision) {
        supervision = SupervisionType::ALIVE;
    } else if (f_supervision == ara::phm::TypeOfSupervision::DeadlineSupervision) {
        supervision = SupervisionType::DEADLINE;
    } else if (f_supervision == ara::phm::TypeOfSupervision::LogicalSupervision) {
        supervision = SupervisionType::LOGICAL;
    } else {
    }
    _event_helper.SendEventTo<EventId::EventPowerManager>(
        std::make_unique<evt::FgmExecutionErrorMsg>(supervision));  /*PRQA S 4126*/
}
#else
void CPhmRecoveryAction::RecoveryHandler(const ara::exec::ExecutionErrorEvent& f_executionError,
                                         ara::phm::TypeOfSupervision           f_supervision)
{
    std::ignore = f_executionError;
    std::ignore = f_supervision;
    LOG_INFO << "This API obsoule in r2408";
}

ara::phm::PmrFuture<bool> CPhmRecoveryAction::RecoveryHandlerAsync(const ara::exec::ExecutionErrorEvent& executionError,
                                                                   ara::phm::TypeOfSupervision           f_supervision)
{
    using SupervisionType = evt::SupervisionType;
    const auto fgName = std::string(executionError.functionGroup.GetFunctionGroupNamePath().data());
    LOG_INFO << "CPhmRecoveryAction::RecoveryHandler: function group \"" << fgName << "\" error event \""
               << executionError.executionError << "\"";

    auto supervision = SupervisionType::NO_TYPE;
    if (f_supervision == ara::phm::TypeOfSupervision::AliveSupervision) {
        supervision = SupervisionType::ALIVE;
    } else if (f_supervision == ara::phm::TypeOfSupervision::DeadlineSupervision) {
        supervision = SupervisionType::DEADLINE;
    } else if (f_supervision == ara::phm::TypeOfSupervision::LogicalSupervision) {
        supervision = SupervisionType::LOGICAL;
    } else {
    }

    std::ignore = supervision;
    //_event_helper.SendEventTo<EventId::EventPowerManager>(
    //    std::make_unique<evt::FgmExecutionErrorMsg>(supervision));  /*PRQA S 4126*/

    LOG_INFO << "CPhmRecoveryAction::RecoveryHandler: still waiting in another thread  \"" << "\"";

    // In this case, the same error is reported consecutively for the same FG.
    // Such error reports are evaluated as a failure in FGM, hence negative response is returned
    ara::phm::PmrPromise<bool> promise{std::allocator_arg, allocator};
    promise.set_value(true);
    return promise.get_future();
}
#endif

}  // namespace eh
}  // namespace stm

