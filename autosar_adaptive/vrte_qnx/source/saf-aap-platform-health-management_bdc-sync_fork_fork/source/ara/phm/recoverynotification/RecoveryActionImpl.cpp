//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"

#include <cstring>
#include <utility>

#include "ara/core/promise.h"
#include "ara/exec/IStateClient.hpp"
#include "ara/phm/phm_error_domain.h"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"

namespace
{

/// @brief Convert uint8_t array to a char array, by casting each value
/// @details Each value is casted individually to avoid reinterpret_cast, due to SCA violations
/// @tparam S The size of the array
/// @param[in] f_array_r The uint8 array to convert
/// @return The converted array
template <std::size_t S>
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] anonymous namespace makes sure the scope is limited to current translation unit
ara::core::Array<char, S> toCharArray(const ara::core::Array<uint8_t, S>& f_array_r)
{
    ara::core::Array<char, S> castedArray{};
    for (std::size_t i{0U}; i < f_array_r.size(); i++)
    {
        assert(f_array_r[i] <= std::numeric_limits<char>::max());
        castedArray[i] = static_cast<char>(f_array_r[i]);
    }
    return castedArray;
}

/// @brief Convert a char array to StringView type
/// @details The conversion considers the actual length of the string, disregarding appended zero entries.
/// @note The returned StringView does not have a null terminator
/// @tparam S The size of the array
/// @param[in] f_array_r The char array with unused entries filled with 0
/// @return The StringView with the size of the actual string
template <std::size_t S>
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] anonymous namespace makes sure the scope is limited to current translation unit
ara::core::StringView toStringView(const ara::core::Array<char, S>& f_array_r)
{
    // find the true length of the string, not counting the '0's filling the remaining space in the array
    std::size_t arrSize{f_array_r.size()};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] type auto shall not be initialized with {} AUTOSAR.8.5.3A
    const auto it = std::find(f_array_r.begin(), f_array_r.end(), 0U);
    if (it != f_array_r.end())
    {
        assert(f_array_r.begin() <= it);
        arrSize = static_cast<std::size_t>(std::distance(f_array_r.begin(), it));
    }

    return ara::core::StringView(f_array_r.data(), arrSize);
}

ara::core::InstanceSpecifier getComInstanceSpecifier(const ara::core::InstanceSpecifier& f_phm_instanceSpecifier)
{
    ara::core::String comInstanceSpecifier{f_phm_instanceSpecifier.ToString()};
    comInstanceSpecifier += "_COM";
    // This should always succeed since the input is a valid instance specifier, the format will stay valid when adding
    // a suffix to the port name
    const auto result = ara::core::InstanceSpecifier::Create(comInstanceSpecifier);
    bosch::vrte::saf::logging::PhmLogger& logger_r{
        bosch::vrte::saf::logging::PhmLogger::getLogger(bosch::vrte::saf::logging::PhmLogger::EContext::recovery)};
    logger_r.LogDebug() << "RecoveryActionImpl: Instantiating Skeleton with specifier" << result->ToString();
    return result.ValueOrThrow();
}

}  // namespace

namespace ara
{
namespace phm
{

RecoveryActionImpl::RecoveryActionImpl(
    RecoveryAction* f_recoveryActionInstance_p, const ara::core::InstanceSpecifier& f_instance_r,
    const ara::core::pmr::polymorphic_allocator<bool>& f_allocator_r) noexcept(false) :
    xaap::vrte::saf::recovery::supervision::skeleton::RecoveryActionSkeleton(getComInstanceSpecifier(f_instance_r)),
    recoveryActionInstance_p(f_recoveryActionInstance_p),
    allocatorImpl(f_allocator_r)
{
}

/* RULECHECKER_comment(0, 5, check_expensive_to_copy_in_parameter, "f_supervisionErrorInfo name is passed by value\
 as same as generated function", true_no_defect) */
ara::core::Future<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper>
RecoveryActionImpl::RecoveryHandlerWrapper(
    const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo f_supervisionErrorInfo) noexcept(false)
{
    ara::phm::TypeOfSupervision failedSupervisionType{
        static_cast<ara::phm::TypeOfSupervision>(f_supervisionErrorInfo.failedSupervisionType)};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] type auto shall not be initialized with {} AUTOSAR.8.5.3A
    const auto fgCharArray = toCharArray(f_supervisionErrorInfo.failedfunctionGroupMetaModelIdentifier);
    ara::core::StringView metaModelIdentifier{toStringView(fgCharArray)};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto result = ara::exec::FunctionGroup::Create(metaModelIdentifier);

    if (!result)
    {
        ara::core::ErrorCode ec{result.Error()};
        bosch::vrte::saf::logging::PhmLogger& logger_r{
            bosch::vrte::saf::logging::PhmLogger::getLogger(bosch::vrte::saf::logging::PhmLogger::EContext::recovery)};
        logger_r.LogWarn() << "Recovery Notification: Creation of FunctionGroup failed with reason" << ec.Message();
        ara::core::Promise<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper>
            promisedResultOfRecoveryHandler(std::allocator_arg, allocatorImpl);
        promisedResultOfRecoveryHandler.set_value(
            xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper{false});
        return promisedResultOfRecoveryHandler.get_future();
    }

    // casting `result` to rvalue makes sure we are calling the right overload of Value() that moves the value out
    // of result, instead of returning a const reference
    ara::exec::FunctionGroup&& fg{std::move(result).Value()};
    const ara::exec::ExecutionErrorEvent executionErrorEvent{f_supervisionErrorInfo.failedProcessExecutionError,
                                                             std::move(fg)};

    return callRecoveryHandlerAsync(executionErrorEvent, failedSupervisionType);
}

ara::core::Future<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper>
RecoveryActionImpl::callRecoveryHandlerAsync(const ara::exec::ExecutionErrorEvent& f_executionErrorEvent_r,
                                             ara::phm::TypeOfSupervision f_failedSupervisionType) noexcept(false)
{
    ara::core::Promise<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper> araComPromise(
        std::allocator_arg, allocatorImpl);
    PmrFuture<bool> internalFuture{
        recoveryActionInstance_p->RecoveryHandlerAsync(f_executionErrorEvent_r, f_failedSupervisionType)};
    ara::core::Future<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper> araComFuture{
        araComPromise.get_future()};

    (void)internalFuture.then(allocatorImpl,
                              [f_araComPromise = std::move(araComPromise)](auto f_internalFuture) mutable
                              {
                                  // coverity[autosar_cpp14_a8_5_2_violation:FALSE] type auto shall not be initialized with {} AUTOSAR.8.5.3A
                                  const auto result = f_internalFuture.GetResult();
                                  xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper value{};
                                  if (!result.HasValue())
                                  {
                                      value.isSuccess = false;
                                  }
                                  else
                                  {
                                      value.isSuccess = *result;
                                  }
                                  f_araComPromise.set_value(value);
                              });

    return araComFuture;
}

ara::core::Result<void> RecoveryActionImpl::offerRecoveryHandlerService() noexcept(true)
{
    const auto result = this->OfferService();
    // Convert from COM error code to PHM error code
    if (result.HasValue())
    {
        return ara::core::Result<void>::FromValue();
    }
    else
    {
        return ara::core::Result<void>::FromError(ara::phm::PhmErrc::kOfferFailed);
    }
}

void RecoveryActionImpl::stopOfferRecoveryHandlerService() noexcept(true)
{
    this->StopOfferService();
}

void RecoveryActionImpl::updateRecoveryActionInstance(RecoveryAction* f_newRecoveryActionInstance_p) noexcept(true)
{
    recoveryActionInstance_p = f_newRecoveryActionInstance_p;
}

}  // namespace phm
}  // namespace ara
