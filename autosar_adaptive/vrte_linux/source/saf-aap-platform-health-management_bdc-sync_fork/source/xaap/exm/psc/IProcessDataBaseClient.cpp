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
/// @file      IProcessDataBaseClient.cpp
/// @brief     EXM-PHM API interface IProcessDataBaseClient
/// @copyright DENSO Corporation 2022
/// @author    Salvador Ruiz Cabrera
//=============================================================================

// WARNING: This dummy source is to be removed from this repository after EXM package for these headers are available.

#include "IProcessDataBaseClient.hpp"

#include <ara/core/core_error_domain.h>
#include <ara/core/vector.h>

#include "ProcessStateClientErrorCodes.hpp"

namespace xaap
{
namespace exm
{
namespace psc
{

// default values for activation of supervision
/* RULECHECKER_comment(0, 8, check_inaccessible_external_object, "Only stub implementation", true_no_defect) */
bool s_flagInitSuccessDbClient{true};
int16_t s_processIdDbClient{0};

/* RULECHECKER_comment(0, 2, check_incomplete_data_member_construction, "Only stub implementation", true_no_defect) */
IProcessDataBaseClient::IProcessDataBaseClient() noexcept
{
}

/* RULECHECKER_comment(0, 3, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
ara::core::Result<void> IProcessDataBaseClient::Init() const noexcept
{
    if (s_flagInitSuccessDbClient)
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

/* RULECHECKER_comment(0, 4, check_expensive_to_copy_in_parameter, "Only stub implementation", true_no_defect) */
/* RULECHECKER_comment(0, 3, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
ara::core::Vector<int16_t> IProcessDataBaseClient::GetFunctionGroupStateIdsByNames(
    const ara::core::Vector<ara::core::String>& f_listFgStateNames) noexcept
{
    ara::core::Vector<int16_t> funGroupIds;

    // assign 0 by default
    for (auto& listFgStateName : f_listFgStateNames)
    {
        static_cast<void>(listFgStateName);
        funGroupIds.push_back(0);
    }
    return funGroupIds;
}

/* RULECHECKER_comment(0, 4, check_expensive_to_copy_in_parameter, "Only stub implementation", true_no_defect) */
/* RULECHECKER_comment(0, 3, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
ara::core::Vector<int16_t> IProcessDataBaseClient::GetProcessIdsByNames(
    const ara::core::Vector<ara::core::String>& f_listProcessNames) noexcept
{
    ara::core::Vector<int16_t> processIds;

    // assign 0 by default
    for (auto& listProcessName : f_listProcessNames)
    {
        static_cast<void>(listProcessName);
        processIds.push_back(0);
    }

    return processIds;
}

/* RULECHECKER_comment(0, 3, check_expensive_to_copy_in_parameter, "Only stub implementation", true_no_defect) */
/* RULECHECKER_comment(0, 3, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
int16_t IProcessDataBaseClient::GetIdByProcess(const ara::core::String& f_processPath) noexcept
{
    static_cast<void>(f_processPath);
    // Generate new process Id for each call in factory.
    // This avoids the issue of duplicate Ids in registration map.
    return s_processIdDbClient++;
}

}  // namespace psc
}  // namespace exm
}  // namespace xaap
