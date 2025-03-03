//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "recovery_action_example.hpp"

namespace example
{

RecoveryActionExample::RecoveryActionExample(const ara::core::InstanceSpecifier& instance) : RecoveryAction(instance)
{
    Offer();
}

RecoveryActionExample::~RecoveryActionExample()
{
    StopOffer();
}

void RecoveryActionExample::RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                                            ara::phm::TypeOfSupervision supervision)
{
    std::cout << "Function Group: " << executionError.functionGroup.short_name
              << "Error: " << executionError.executionError
              << "Supervision failed enum value: " << static_cast<uint32_t>(supervision) << std::endl;
}

void RecoveryActionExample::printGlobalSupervisionStatus(void)
{
    auto result{GetGlobalSupervisionStatus()};
    if (result.HasValue())
    {
        std::cout << "GlobalSupervisionStatus: " << static_cast<uint32_t>(result.Value()) << std::endl;
    }
}

}  // namespace example
