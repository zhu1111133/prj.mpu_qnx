//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"

#include <cstring>
#include <utility>

#include "ara/core/promise.h"
#include "ara/exec/IStateClient.hpp"
#include "bosch/vrte/saf/logging/Logging_ISafetyLogger.hpp"

namespace ara
{
namespace phm
{

RecoveryActionImpl::RecoveryActionImpl(RecoveryAction* f_recoveryActionInstance_p,
                                       const ara::core::InstanceSpecifier& f_instance_r) noexcept(true) :
    bosch::vrte::saf::recovery::supervision::skeleton::RecoveryActionSkeleton(
        // InstanceIdentifier copies the string that is passed to the constructor,
        // no need to explicitly store the result of getRecoveryHandlerPortName
        ara::com::InstanceIdentifier(f_instance_r.ToString())),
    recoveryActionInstance_p(f_recoveryActionInstance_p)
{
}

/* RULECHECKER_comment(0, 5, check_expensive_to_copy_in_parameter, "f_supervisionErrorInfo name is passed by value\
 as same as generated function", true_no_defect) */
ara::core::Future<bosch::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper>
RecoveryActionImpl::RecoveryHandlerWrapper(
    const bosch::vrte::saf::recovery::supervision::SupervisionErrorInfo f_supervisionErrorInfo) noexcept(false)
{
    struct bosch::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper resultOfRecoveryHandler = {};
    resultOfRecoveryHandler.isSuccess = false;

    ara::phm::TypeOfSupervision failedSupervisionType =
        static_cast<ara::phm::TypeOfSupervision>(f_supervisionErrorInfo.failedSupervisionType);

    currentGlobalSupervisionStatus = ara::phm::GlobalSupervisionStatus::kStopped;

    auto executionErrorEventPtr = createExecutionErrorEvent(f_supervisionErrorInfo);

    if (executionErrorEventPtr.get() != nullptr)
    {
        recoveryActionInstance_p->RecoveryHandler(*executionErrorEventPtr, failedSupervisionType);

        resultOfRecoveryHandler.isSuccess = true;
    }

    ara::core::Promise<bosch::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper>
        promisedResultOfRecoveryHandler;
    promisedResultOfRecoveryHandler.set_value(resultOfRecoveryHandler);

    return promisedResultOfRecoveryHandler.get_future();
}

ara::phm::GlobalSupervisionStatus RecoveryActionImpl::getGlobalSupervisionStatus(void) const noexcept(true)
{
    return currentGlobalSupervisionStatus;
}

ara::core::Result<void> RecoveryActionImpl::offerRecoveryHandlerService() noexcept(true)
{
    return this->OfferService();
}

void RecoveryActionImpl::stopOfferRecoveryHandlerService() noexcept(true)
{
    this->StopOfferService();
}

void RecoveryActionImpl::updateRecoveryActionInstance(RecoveryAction* f_newRecoveryActionInstance_p) noexcept(true)
{
    recoveryActionInstance_p = f_newRecoveryActionInstance_p;
}

/* RULECHECKER_comment(0, 35, check_pointer_qualifier_cast_const, "result.Value() is const reference and it is\
 type-cast into const_cast as class ara::exec::FunctionGroup does neither provide copy constructor\
 nor copy assignment ", true_low) */
std::unique_ptr<ara::exec::ExecutionErrorEvent> RecoveryActionImpl::createExecutionErrorEvent(
    const bosch::vrte::saf::recovery::supervision::SupervisionErrorInfo& f_supervisionErrorInfo_r) noexcept(false)
{
    std::unique_ptr<ara::exec::ExecutionErrorEvent> executionErrorEventPtr;

    auto result = ara::exec::FunctionGroup::Create(
        static_cast<ara::core::StringView>(f_supervisionErrorInfo_r.failedfunctionGroupInstanceSpecifier.c_str()));

    if (result.HasValue())
    {
        // result.Value() will return const reference and class ara::exec::FunctionGroup does neither provide
        // copy constructor nor copy assignment operator -> no changes to retrieve result value and "forward"
        // it into a ara::exec::ExecutionErrorEvent -> ugly const cast with pointer and std::move call necessary
        ara::exec::FunctionGroup* fg_p = const_cast<ara::exec::FunctionGroup*>(&result.Value());
        executionErrorEventPtr = std::make_unique<ara::exec::ExecutionErrorEvent>(
            ara::exec::ExecutionErrorEvent(f_supervisionErrorInfo_r.failedProcessExecutionError, std::move(*fg_p)));
    }
    else
    {
        const bosch::vrte::saf::logging::ISafetyLogger& logger_r{bosch::vrte::saf::logging::ISafetyLogger::getInstance(
            bosch::vrte::saf::logging::ELoggerName::errorManagement)};
        ara::core::String messageHeader{"Recovery Notification: Creation of FunctionGroup failed with reason "};
        ara::core::ErrorCode ec = result.Error();
        auto logMessage = messageHeader + static_cast<ara::core::String>(ec.Message());
        logger_r.logMessage(bosch::vrte::saf::logging::ELogType::warning, logMessage);
    }

    return executionErrorEventPtr;
}

}  // namespace phm
}  // namespace ara
