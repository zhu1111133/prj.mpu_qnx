//==================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------
/// \copyright (c) 2017-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==================================================================================

#include "recovery_action_example.hpp"

#include <cstdint>
#include <iostream>

#include "ara/core/promise.h"

namespace example
{

RecoveryActionExample::RecoveryActionExample(const ara::core::InstanceSpecifier& instance) : RecoveryAction(instance)
{
    Offer();
}

RecoveryActionExample::RecoveryActionExample(const ara::core::InstanceSpecifier& instance,
                                             std::size_t memory_resource_size) :
    RecoveryAction(instance, memory_resource_size)
{
    Offer();
}

RecoveryActionExample::~RecoveryActionExample()
{
    StopOffer();
}

#ifndef __ASYNC_BEHAVIOR__
void RecoveryActionExample::RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                                            ara::phm::TypeOfSupervision supervision)
{
    std::cout << "Function Group: " << executionError.functionGroup.GetFunctionGroupNamePath()
              << "Error: " << executionError.executionError
              << "Supervision failed enum value: " << static_cast<uint32_t>(supervision) << std::endl;
}

#else
void RecoveryActionExample::RecoveryHandler(const ara::exec::ExecutionErrorEvent& /* executionError */,
                                            ara::phm::TypeOfSupervision /* supervision */)
{
}

ara::phm::PmrFuture<bool> RecoveryActionExample::RecoveryHandlerAsync(
    const ara::exec::ExecutionErrorEvent& executionError, ara::phm::TypeOfSupervision supervision)
{
    std::cout << "Function Group: " << executionError.functionGroup.GetFunctionGroupNamePath()
              << "Error: " << executionError.executionError
              << "Supervision failed enum value: " << static_cast<uint32_t>(supervision) << std::endl;

    // in real world implementation execute RecoveryAction asynchronously and do not set the promise in this thread
    ara::phm::PmrPromise<bool> promise{std::allocator_arg, allocator};
    promise.set_value(true);
    return promise.get_future();
}
#endif

}  // namespace example
