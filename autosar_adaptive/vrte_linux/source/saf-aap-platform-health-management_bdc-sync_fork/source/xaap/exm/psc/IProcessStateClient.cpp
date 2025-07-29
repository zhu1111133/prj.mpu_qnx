//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      IProcessStateClient.hpp
/// @brief     EXM-PHM API interface IProcessStateClient
/// @copyright DENSO Corporation 2022
/// @author    Salvador Ruiz Cabrera
//=============================================================================

// WARNING: This dummy source is to be removed from this repository after EXM package for these headers are available.

#include "IProcessStateClient.hpp"

#include <ara/core/core_error_domain.h>

#include "ProcessStateClientErrorCodes.hpp"
#include "ara/core/vector.h"

namespace xaap
{
namespace exm
{
namespace psc
{

// These global variables are used in tests for simulating the required test scenarios.
/* RULECHECKER_comment(0, 7, check_inaccessible_external_object, "Only stub implementation", true_no_defect) */
bool s_flagInitSuccessStateClient{true};
bool s_flagAnyProcessStateChanged{false};
bool s_flagQueuedPosixProcessesOverflow{false};
uint16_t s_indexNextChangedPosixProcess{0U};
/* RULECHECKER_comment(0, 2, check_static_object_dynamic_initialization, "Accepted for stub implementation", true_no_defect) */
ara::core::Vector<ara::core::Result<xaap::exm::psc::PosixProcess>> s_resultsChangedProcess;

IProcessStateClient::IProcessStateClient() noexcept
{
}

/* RULECHECKER_comment(0, 13, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
ara::core::Result<void> IProcessStateClient::Init() const noexcept
{
    if (s_flagInitSuccessStateClient)
    {
        ara::core::Result<void> result;
        return result;
    }
    else
    {
        ara::core::Result<void> result(xaap::exm::psc::ProcessStateClientErrc::kCommunicationError);
        return result;
    }
}

/* RULECHECKER_comment(0, 4, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
bool IProcessStateClient::AnyProcessStateChanged() noexcept
{
    return s_flagAnyProcessStateChanged;
}

/* RULECHECKER_comment(0, 4, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
bool IProcessStateClient::QueuedPosixProcessesOverflow() noexcept
{
    return s_flagQueuedPosixProcessesOverflow;
}

/* RULECHECKER_comment(0, 27, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
ara::core::Result<xaap::exm::psc::PosixProcess> IProcessStateClient::GetNextChangedPosixProcess() noexcept
{
    uint16_t oldIndex{0U};

    // For each call of this method, one element of vector s_resultsChangedProcess is returned.  When there is no more
    // process to return, reset the global index.
    if (s_indexNextChangedPosixProcess < s_resultsChangedProcess.size())
    {
        if (s_resultsChangedProcess.at(static_cast<size_t>(s_indexNextChangedPosixProcess)).HasValue())
        {
            oldIndex = s_indexNextChangedPosixProcess;
            s_indexNextChangedPosixProcess++;
        }
        else
        {
            oldIndex = s_indexNextChangedPosixProcess;
            s_indexNextChangedPosixProcess = 0U;
        }
    }
    else
    {
        oldIndex = 0U;
        s_indexNextChangedPosixProcess = 0U;
    }

    return s_resultsChangedProcess.at(static_cast<size_t>(oldIndex));
}

}  // namespace psc
}  // namespace exm
}  // namespace xaap
