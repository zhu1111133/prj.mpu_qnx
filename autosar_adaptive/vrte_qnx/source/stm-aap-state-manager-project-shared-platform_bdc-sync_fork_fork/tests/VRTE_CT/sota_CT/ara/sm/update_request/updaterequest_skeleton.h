//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/sota_CT/ara/sm/update_request/updaterequest_skeleton.h
/// @brief     Mockup file for Function block model for UpdateRequest
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef UPDATEREQUEST_SKELETON_H_INCLUDED
#define UPDATEREQUEST_SKELETON_H_INCLUDED

#include <gmock/gmock.h>

#include "ara/com/mock_instanceidentifier.hpp"
#include "ara/com/mock_types.hpp"

#include "bosch/vrte/stm/types.hpp"
#include <ara/core/result.h>

namespace ara
{
namespace sm
{

using stmStateManagementErrorType = uint8_t;
using string                      = bosch::vrte::stm::String;
using FGNameType                  = string;
using FunctionGroupList           = bosch::vrte::stm::Vector<ara::sm::FGNameType>;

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

bool operator==(const OutputRequestUpdateSession& l, const OutputRequestUpdateSession& r)
{
    return l.stmerror == r.stmerror;
}

bool operator==(const OutputPrepareUpdate& l, const OutputPrepareUpdate& r)
{
    return l.stmerror == r.stmerror;
}

bool operator==(const OutputPrepareRollback& l, const OutputPrepareRollback& r)
{
    return l.stmerror == r.stmerror;
}

bool operator==(const OutputVerifyUpdate& l, const OutputVerifyUpdate& r)
{
    return l.stmerror == r.stmerror;
}

bool operator==(const OutputStopUpdateSession& l, const OutputStopUpdateSession& r)
{
    return l.stmerror == r.stmerror;
}

bool operator==(const OutputResetMachine& l, const OutputResetMachine& r)
{
    return l.stmerror == r.stmerror;
}

namespace skeleton
{

class UpdateRequestSkeleton
{
public:
    explicit UpdateRequestSkeleton(const ara::com::InstanceIdentifier& /*f_instance*/,
                                   ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        static_cast<void>(mode);
        EXPECT_CALL(*this, OfferService).WillRepeatedly(::testing::Return(ara::core::Result<void>::FromValue()));
    };

    virtual ~UpdateRequestSkeleton() = default;

    //! empty methods functionalities are not tested
    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    MOCK_METHOD0(StopOfferService, void());

    virtual ara::core::Future<OutputResetMachine>         ResetMachine(void)                                       = 0;
    virtual ara::core::Future<OutputRequestUpdateSession> RequestUpdateSession(void)                               = 0;
    virtual ara::core::Future<OutputStopUpdateSession>    StopUpdateSession(void)                                  = 0;
    virtual ara::core::Future<OutputPrepareUpdate>        PrepareUpdate(const ara::sm::FunctionGroupList input0)   = 0;
    virtual ara::core::Future<OutputVerifyUpdate>         VerifyUpdate(const ara::sm::FunctionGroupList input0)    = 0;
    virtual ara::core::Future<OutputPrepareRollback>      PrepareRollback(const ara::sm::FunctionGroupList input0) = 0;
};

}  // namespace skeleton
}  // namespace update_request
}  // namespace sm
}  // namespace ara

#endif  // UPDATEREQUEST_SKELETON_H_INCLUDED
