/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef SKELETON_IMPLS_HPP
#define SKELETON_IMPLS_HPP

#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "com/testing/bt/app_error/testmethodssomeip_skeleton.h"

using namespace com::testing::bt::app_error::skeleton;
using namespace com::testing::bt::app_error;
using namespace com::testing::bt::app_error2;

enum class PromiseType
{
    Promise_Value,
    Promise_ErrorBad,
    Promise_ErrorWorse,
};

class TestMethodsSomeipSkeletonImpl : public TestMethodsSomeipSkeleton
{
public:
    TestMethodsSomeipSkeletonImpl(const ara::com::InstanceIdentifier& f_instance)
        : TestMethodsSomeipSkeleton(f_instance, ara::com::MethodCallProcessingMode::kEventSingleThread)
    {
    }

    ara::core::Future<OutputSingleErrorDomainSomeip> SingleErrorDomainSomeip(const uint32_t) override
    {
        INFO_PRINTF("SingleErrorDomainSomeip method called\n");
        ara::core::Promise<OutputSingleErrorDomainSomeip> promise;
        if (behaviour == PromiseType::Promise_Value)
        {
            struct OutputSingleErrorDomainSomeip result;
            result.output = 0xCD;
            promise.set_value(result);
        }
        else if (behaviour == PromiseType::Promise_ErrorBad)
        {
            promise.SetError(AppErrc::kErrorBad);
        }
        else
        {
            promise.SetError(AppErrc::kErrorWorse);
        }

        return promise.get_future();
    }

    ara::core::Future<OutputMultiErrorDomainSomeip> MultiErrorDomainSomeip(const uint32_t) override
    {
        INFO_PRINTF("MultiErrorDomainSomeip method called\n");
        ara::core::Promise<OutputMultiErrorDomainSomeip> promise;
        if (behaviour == PromiseType::Promise_Value)
        {
            struct OutputMultiErrorDomainSomeip result;
            result.output = 0xCD;
            promise.set_value(result);
        }
        else if (behaviour == PromiseType::Promise_ErrorBad)
        {
            promise.SetError(AppErrc::kErrorBad);
        }
        else
        {
            promise.SetError(AppExtErrc::kErrorExtWorse);
        }

        return promise.get_future();
    }

    ara::core::Future<OutputMethodE2E> MethodE2E(const string StringInput) override
    {
        INFO_PRINTF("MethodE2E method called\n");
        ara::core::Promise<OutputMethodE2E> promise;
        if (behaviour == PromiseType::Promise_Value)
        {
            struct OutputMethodE2E result;
            result.StringSize = static_cast<uint32_t>(StringInput.size());
            promise.set_value(result);
        }
        else
        {
            promise.SetError(AppErrc::kErrorBad);
        }
        return promise.get_future();
    }

    PromiseType behaviour{PromiseType::Promise_Value};
};

#endif
