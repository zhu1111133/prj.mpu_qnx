//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef SKELETON_IMPLS_HPP
#define SKELETON_IMPLS_HPP

#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "com/testing/bt/app_error/testmethodssomeip_skeleton.h"

using namespace com::testing::bt::app_error::skeleton;
using namespace com::testing::bt::app_error;
using namespace com::testing::bt::app_error2;

class TestMethodsSomeipSkeletonImpl : public TestMethodsSomeipSkeleton
{
public:
    TestMethodsSomeipSkeletonImpl(const ara::com::InstanceIdentifier& f_instance)
        : TestMethodsSomeipSkeleton(f_instance, ara::com::MethodCallProcessingMode::kEventSingleThread)
    {
    }

    ara::core::Future<OutputSingleErrorDomainSomeip> SingleErrorDomainSomeip(const DataMessage input0,
                                                                             const uint8_t input1) override
    {
        INFO_PRINTF("RiskyDataTransfer method called\n");
        ara::core::Promise<OutputSingleErrorDomainSomeip> promise;
        // In general how the ErrorCode creation works: Implicitly an ErrorCode gets constructed at promise.SetError call.
        // This constructor calls the corresponding MakeErrorCode overload via ADL.
        // This in turn calls the second constructor for ErrorCode with actual data.
        // SetError creates a Result and wraps the ErrorCode via Result::FromError.
        if (input1 == 0U)
        {
            struct OutputSingleErrorDomainSomeip result;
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
    }

    ara::core::Future<void> SingleErrorDomainSomeipVoidRet(const uint8_t input1) override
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
    }

    ara::core::Future<OutputMultiErrorDomainSomeip> MultiErrorDomainSomeip(const DataMessage input0,
                                                                           const uint8_t input1) override
    {
        INFO_PRINTF("ErrorPruneFunc method called\n");
        ara::core::Promise<OutputMultiErrorDomainSomeip> promise;
        // In general how the ErrorCode creation works: Implicitly an ErrorCode gets constructed at promise.SetError call.
        // This constructor calls the corresponding MakeErrorCode overload via ADL.
        // This in turn calls the second constructor for ErrorCode with actual data.
        // SetError creates a Result and wraps the ErrorCode via Result::FromError.
        if (input1 == 0U)
        {
            struct OutputMultiErrorDomainSomeip result;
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
    }

    ara::core::Future<OutputMethodE2ESomeip> MethodE2ESomeip(const string StringInput) override
    {
        INFO_PRINTF("MethodE2ESomeip method called\n");
        ara::core::Promise<OutputMethodE2ESomeip> promise;

        if (StringInput.compare("A") == 0)
        {
            struct OutputMethodE2ESomeip result;
            result.StringSize = static_cast<uint32_t>(StringInput.size());
            promise.set_value(result);
        }
        else
        {
            promise.SetError(AppErrc::kErrorBad);
        }

        return promise.get_future();
    }
};

#endif
