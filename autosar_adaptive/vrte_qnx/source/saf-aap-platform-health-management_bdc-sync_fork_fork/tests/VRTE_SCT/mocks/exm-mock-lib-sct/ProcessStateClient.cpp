//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
// Copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#include "exm/psc/ProcessStateClient.hpp"

#include <ara/core/core_error_domain.h>

#include "ara/core/vector.h"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"

namespace exm
{
namespace psc
{

// These global variables are used in tests for simulating the required test scenarios.
/* RULECHECKER_comment(0, 5, check_inaccessible_external_object, "Only stub implementation", true_no_defect) */
bool s_flagInitSuccessStateClient{true};
uint16_t s_indexNextChangedPosixProcess{0U};
/* RULECHECKER_comment(0, 2, check_static_object_dynamic_initialization, "Accepted for stub implementation", true_no_defect) */
ara::core::Vector<ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>> s_resultsChangedProcess;

ProcessStateClient::ProcessStateClient() noexcept
{
}

ProcessStateClient::~ProcessStateClient() noexcept
{
}

/* RULECHECKER_comment(0, 13, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
ara::core::Result<void> ProcessStateClient::Init() noexcept
{
    if (s_flagInitSuccessStateClient)
    {
        ara::core::Result<void> result;
        return result;
    }
    else
    {
        ara::core::Result<void> result(exm::psc::ProcessStateClientErrc::kCommunicationError);
        return result;
    }
}

/* RULECHECKER_comment(0, 30, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> ProcessStateClient::GetNextChangedPosixProcess() noexcept
{
    uint16_t currentIndex{0U};

    // For each call of this method, one element of vector s_resultsChangedProcess is returned.
    if (s_indexNextChangedPosixProcess < s_resultsChangedProcess.size())
    {
        currentIndex = s_indexNextChangedPosixProcess;
        // Before return, increment index for next iteration.
        s_indexNextChangedPosixProcess++;

        if (s_resultsChangedProcess.at(static_cast<size_t>(currentIndex)).HasValue())
        {
            return s_resultsChangedProcess.at(static_cast<size_t>(currentIndex)).Value();
        }
        else
        {
            const auto resultError = s_resultsChangedProcess.at(static_cast<size_t>(currentIndex));
            return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>(
                static_cast<exm::psc::ProcessStateClientErrc>(resultError.Error().Value()));
        }
    }
    else
    {
        // This path shall not be reached/expected.
        s_indexNextChangedPosixProcess = 0U;
        return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>(
            exm::psc::ProcessStateClientErrc::kGeneralError);
    }
}

}  // namespace psc
}  // namespace exm
