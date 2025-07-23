/// @copyright : 2023 ETAS GmbH. All rights reserved.

#ifndef SKELETON_IMPLS_HPP
#define SKELETON_IMPLS_HPP

#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "com/testing/bt/app_error/testmethodsipc_skeleton.h"

using namespace com::testing::bt::app_error::skeleton;
using namespace com::testing::bt::app_error;
using namespace com::testing::bt::app_error2;

class TestMethodsIpcSkeletonImpl : public TestMethodsIpcSkeleton
{
public:
    TestMethodsIpcSkeletonImpl(const ara::com::InstanceIdentifier& f_instance) : TestMethodsIpcSkeleton(f_instance)
    {
    }

    ara::core::Future<OutputSingleErrorDomainIpc> SingleErrorDomainIpc(const DataMessage input0,
                                                                       const uint8_t input1) override
    {
        INFO_PRINTF("RiskyDataTransfer method called\n");
        ara::core::Promise<OutputSingleErrorDomainIpc> promise;
        // In general how the ErrorCode creation works: Implicitly an ErrorCode gets constructed at promise.SetError call.
        // This constructor calls the corresponding MakeErrorCode overload via ADL.
        // This in turn calls the second constructor for ErrorCode with actual data.
        // SetError creates a Result and wraps the ErrorCode via Result::FromError.
        if (input1 == 0U)
        {
            struct OutputSingleErrorDomainIpc result;
            result.output = input0;
            promise.set_value(result);
        }
        else if (input1 <= 100U)
        {
            promise.SetError(AppErrc::kErrorBad);
        }
        else
        {
            promise.SetError(AppErrc::kErrorWorse);
        }

        return promise.get_future();
    };

    ara::core::Future<void> SingleErrorDomainIpcVoidRet(const uint8_t input1) override
    {
        INFO_PRINTF("RiskyDataTransfer method called\n");
        ara::core::Promise<void> promise;
        // In general how the ErrorCode creation works: Implicitly an ErrorCode gets constructed at promise.SetError call.
        // This constructor calls the corresponding MakeErrorCode overload via ADL.
        // This in turn calls the second constructor for ErrorCode with actual data.
        // SetError creates a Result and wraps the ErrorCode via Result::FromError.
        if (input1 == 0U)
        {
            promise.set_value();
        }
        else if (input1 <= 100U)
        {
            promise.SetError(AppErrc::kErrorBad);
        }
        else
        {
            promise.SetError(AppErrc::kErrorWorse);
        }

        return promise.get_future();
    };

    ara::core::Future<OutputMultiErrorDomainIpc> MultiErrorDomainIpc(const DataMessage input0,
                                                                     const uint8_t input1) override
    {
        INFO_PRINTF("ErrorPruneFunc method called\n");
        ara::core::Promise<OutputMultiErrorDomainIpc> promise;
        // In general how the ErrorCode creation works: Implicitly an ErrorCode gets constructed at promise.SetError call.
        // This constructor calls the corresponding MakeErrorCode overload via ADL.
        // This in turn calls the second constructor for ErrorCode with actual data.
        // SetError creates a Result and wraps the ErrorCode via Result::FromError.
        if (input1 == 0U)
        {
            struct OutputMultiErrorDomainIpc result;
            result.output = input0;
            promise.set_value(result);
        }
        else if (input1 <= 100)
        {
            promise.SetError(AppErrc::kErrorBad);
        }
        else
        {
            promise.SetError(AppExtErrc::kErrorExtBad);
        }

        return promise.get_future();
    };
};

#endif
