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

#include "exm/psc/ProcessDataBaseClient.hpp"

#include <ara/core/core_error_domain.h>
#include <ara/core/vector.h>

#include "exm/psc/ProcessStateClientErrorCodes.hpp"

namespace exm
{
namespace psc
{
// default values for activation of supervision
/* RULECHECKER_comment(0, 9, check_inaccessible_external_object, "Only stub implementation", true_no_defect) */
bool s_flagInitSuccessDbClient{true};
bool s_errorInvalidFuncGroupIdDbClient{false};
bool s_errorUnrecoverableFuncGroupIdDbClient{false};
ProcessStateClientErrc s_errorCodeUnrecoverableFuncGroupIdDbClient{ProcessStateClientErrc::kGeneralError};
bool s_errorInvalidProcessIdDbClient{false};
bool s_errorUnrecoverableProcessIdDbClient{false};
ProcessStateClientErrc s_errorCodeUnrecoverableProcessIdDbClient{ProcessStateClientErrc::kGeneralError};

namespace
{
int16_t s_processIdDbClient{0};
}  // namespace

/* RULECHECKER_comment(0, 2, check_incomplete_data_member_construction, "Only stub implementation", true_no_defect) */
ProcessDataBaseClient::ProcessDataBaseClient() noexcept
{
}

ProcessDataBaseClient::~ProcessDataBaseClient() noexcept
{
}

/* RULECHECKER_comment(0, 3, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
ara::core::Result<void> ProcessDataBaseClient::Init() noexcept
{
    if (s_flagInitSuccessDbClient)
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

/* RULECHECKER_comment(0, 4, check_expensive_to_copy_in_parameter, "Only stub implementation", true_no_defect) */
/* RULECHECKER_comment(0, 3, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
ara::core::Result<ara::core::Vector<int16_t>> ProcessDataBaseClient::GetFunctionGroupStateIdsByNames(
    ara::core::Vector<ara::core::String>& f_listFgStateNames) noexcept
{
    if (s_errorInvalidFuncGroupIdDbClient)
    {
        ara::core::Vector<int16_t> funGroupIds(f_listFgStateNames.size(), -1);
        return ara::core::Result<ara::core::Vector<int16_t>>(funGroupIds);
    }
    else if (s_errorUnrecoverableFuncGroupIdDbClient)
    {
        return ara::core::Result<ara::core::Vector<int16_t>>(s_errorCodeUnrecoverableFuncGroupIdDbClient);
    }
    else
    {
        // assign 0 by default
        ara::core::Vector<int16_t> funGroupIds(f_listFgStateNames.size(), 0);
        return ara::core::Result<ara::core::Vector<int16_t>>(funGroupIds);
    }
    // Both invalidId and unrecoverable error do not occur simultaneously.
}

/* RULECHECKER_comment(0, 4, check_expensive_to_copy_in_parameter, "Only stub implementation", true_no_defect) */
/* RULECHECKER_comment(0, 3, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
ara::core::Result<ara::core::Vector<int16_t>> ProcessDataBaseClient::GetProcessIdsByNames(
    ara::core::Vector<ara::core::String>& f_listProcessNames) noexcept
{
    if (s_errorInvalidProcessIdDbClient)
    {
        ara::core::Vector<int16_t> processIds(f_listProcessNames.size(), -1);
        return ara::core::Result<ara::core::Vector<int16_t>>(processIds);
    }
    else if (s_errorUnrecoverableProcessIdDbClient)
    {
        return ara::core::Result<ara::core::Vector<int16_t>>(s_errorCodeUnrecoverableProcessIdDbClient);
    }
    else
    {
        ara::core::Vector<int16_t> processIds;
        // assign 0 by default
        for (auto& listProcessName : f_listProcessNames)
        {
            static_cast<void>(listProcessName);
            // Generate new process Id for each call in factory.
            // This avoids the issue of duplicate Ids in registration map.
            processIds.push_back(s_processIdDbClient++);
        }
        return ara::core::Result<ara::core::Vector<int16_t>>(processIds);
    }
    // Both invalidId and unrecoverable error do not occur simultaneously.
}

/* RULECHECKER_comment(0, 3, check_expensive_to_copy_in_parameter, "Only stub implementation", true_no_defect) */
/* RULECHECKER_comment(0, 3, check_member_function_missing_static, "Only stub implementation", true_no_defect) */
ara::core::Result<int16_t> ProcessDataBaseClient::GetIdByProcess(const ara::core::String& f_processPath) noexcept
{
    if (s_errorInvalidProcessIdDbClient)
    {
        return ara::core::Result<int16_t>(-1);
    }
    else if (s_errorUnrecoverableProcessIdDbClient)
    {
        return ara::core::Result<int16_t>(s_errorCodeUnrecoverableProcessIdDbClient);
    }
    else
    {
        static_cast<void>(f_processPath);
        // Generate new process Id for each call in factory.
        // This avoids the issue of duplicate Ids in registration map.
        return ara::core::Result<int16_t>(s_processIdDbClient++);
    }
    // Both invalidId and unrecoverable error do not occur simultaneously.
}

}  // namespace psc
}  // namespace exm
