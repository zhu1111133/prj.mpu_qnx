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

#include "bosch/vrte/stm/mock_base.hpp"

#include "ara/com/mock_instanceidentifier.hpp"
#include "ara/com/mock_types.hpp"
#include "ara/core/core_error_domain.h"
#include "ara/core/future.h"
#include "ara/core/promise.h"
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

class MockUpdateRequestSkeleton
{
public:
    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    MOCK_METHOD0(StopOfferService, void());
};

MockUpdateRequestSkeleton* g_mockUpdateRequestSkeletonPtr = nullptr;

CREATE_MOCK_INSTANCE(MockUpdateRequestSkeleton, g_mockUpdateRequestSkeletonPtr);

class UpdateRequestSkeleton
{
public:
    explicit UpdateRequestSkeleton(const ara::com::InstanceIdentifier& /*f_instance*/,
                                   ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        static_cast<void>(mode);
    };

    ~UpdateRequestSkeleton()
    {
        offerServiceReturn.clearError();
    };

    ara::core::Result<void> OfferService()
    {
        return g_mockUpdateRequestSkeletonPtr->OfferService();
    }

    void StopOfferService() {}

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

UpdateRequestSkeleton::OfferServiceReturn UpdateRequestSkeleton::offerServiceReturn;

}  // namespace skeleton
}  // namespace update_request
}  // namespace sm
}  // namespace ara

#endif  // UPDATEREQUEST_SKELETON_H_INCLUDED
