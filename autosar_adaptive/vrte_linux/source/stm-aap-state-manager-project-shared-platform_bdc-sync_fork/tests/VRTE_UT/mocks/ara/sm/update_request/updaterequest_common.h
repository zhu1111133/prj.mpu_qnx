//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/sm/update_request/updaterequest_common.h
/// @brief     Mockup file for Function block model for common parts of UpdateRequest
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef UPDATEREQUEST_COMMON_H_INCLUDED
#define UPDATEREQUEST_COMMON_H_INCLUDED

#include "ara/sm/impl_type_functiongrouplist.h"
#include "ara/sm/impl_type_stmstatemanagementerrortype.h"

namespace ara
{
namespace sm
{
namespace update_request
{

/**
 * Definition of output structures for methods
 */
/** Output structure for ResetMachine **/
using OutputResetMachine = struct OutputResetMachine
{
    ara::sm::stmStateManagementErrorType stmerror;
};

/** Output structure for RequestUpdateSession **/
using OutputRequestUpdateSession = struct OutputRequestUpdateSession
{
    ara::sm::stmStateManagementErrorType stmerror;
};
/* Output structure for StopUpdateSession */
using OutputStopUpdateSession = struct OutputStopUpdateSession
{
    ara::sm::stmStateManagementErrorType stmerror;
};

/** Output structure for PrepareUpdate **/
using OutputPrepareUpdate = struct OutputPrepareUpdate
{
    ara::sm::stmStateManagementErrorType stmerror;
};

/** Output structure for VerifyUpdate **/
using OutputVerifyUpdate = struct OutputVerifyUpdate
{
    ara::sm::stmStateManagementErrorType stmerror;
};

/** Output structure for PrepareRollback **/
using OutputPrepareRollback = struct OutputPrepareRollback
{
    ara::sm::stmStateManagementErrorType stmerror;
};

}  // namespace update_request
}  // namespace sm
}  // namespace ara

#endif  // UPDATEREQUEST_COMMON_H_INCLUDED
