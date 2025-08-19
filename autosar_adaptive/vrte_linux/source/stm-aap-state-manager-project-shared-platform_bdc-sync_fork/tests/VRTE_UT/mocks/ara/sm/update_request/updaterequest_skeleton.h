//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/sm/update_request/updaterequest_skeleton.h
/// @brief     Mockup file for Function block model for UpdateRequest
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef UPDATEREQUEST_SKELETON_H_INCLUDED
#define UPDATEREQUEST_SKELETON_H_INCLUDED

#include "gmock/gmock.h"

#include "ara/com/mock_instanceidentifier.h"
#include "ara/com/mocktypes.h"
#include "ara/core/future.hpp"
#include "ara/core/promise.hpp"
#include "ara/core/result.h"
#include "ara/sm/update_request/updaterequest_common.h"
#include <chrono>
#include <thread>

using ::testing::Return;

namespace ara
{
namespace sm
{
namespace update_request
{
namespace skeleton
{

class UpdateRequestSkeleton
{
public:
    explicit UpdateRequestSkeleton(const ara::com::InstanceIdentifier& /*f_instance*/,
                                   ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        static_cast<void>(mode);
        EXPECT_CALL(*this, OfferService)
            .WillRepeatedly(Return(offerServiceReturn.isError
                                       ? ara::core::Result<void>::FromError(
                                             ara::core::MakeErrorCode(static_cast<ara::core::optional_errc>(1U), 0))
                                       : ara::core::Result<void>::FromValue()));
    };

    ~UpdateRequestSkeleton()
    {
        offerServiceReturn.clearError();
    };

    //! empty methods functionalities are not tested
    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    MOCK_METHOD0(StopOfferService, void());

    virtual ara::core::Future<OutputResetMachine>         ResetMachine(void)                                       = 0;
    virtual ara::core::Future<OutputRequestUpdateSession> RequestUpdateSession(void)                               = 0;
    virtual ara::core::Future<OutputStopUpdateSession>    StopUpdateSession(void)                                  = 0;
    virtual ara::core::Future<OutputPrepareUpdate>        PrepareUpdate(const ara::sm::FunctionGroupList input0)   = 0;
    virtual ara::core::Future<OutputVerifyUpdate>         VerifyUpdate(const ara::sm::FunctionGroupList input0)    = 0;
    virtual ara::core::Future<OutputPrepareRollback>      PrepareRollback(const ara::sm::FunctionGroupList input0) = 0;

    static struct OfferServiceReturn
    {
        void clearError()
        {
            isError = false;
        }

        void setError()
        {
            isError = true;
        }

        bool isError{false};
    } offerServiceReturn;
};
}  // namespace skeleton
}  // namespace update_request
}  // namespace sm
}  // namespace ara

#endif  // UPDATEREQUEST_SKELETON_H_INCLUDED
