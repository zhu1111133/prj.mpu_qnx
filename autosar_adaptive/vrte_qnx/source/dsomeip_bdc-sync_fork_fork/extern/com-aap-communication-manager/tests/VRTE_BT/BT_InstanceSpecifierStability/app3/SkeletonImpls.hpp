/// © 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#ifndef SKELETON_IMPLS_HPP
#define SKELETON_IMPLS_HPP

#include "ara/core/instance_specifier.h"
#include "com/testing/bt/instance_specifier_stability/serviceb_skeleton.h"

using namespace com::testing::bt::instance_specifier_stability::skeleton;
using namespace com::testing::bt::instance_specifier_stability;

class ServiceBSkeletonImpl : public ServiceBSkeleton
{
public:
    ServiceBSkeletonImpl(const ara::core::InstanceSpecifier& instance) : ServiceBSkeleton(instance)
    {
    }

    ara::core::Future<OutputtestMethod> testMethod(const TestData inData) override
    {
        ara::core::Promise<OutputtestMethod> promise;
        struct OutputtestMethod result;
        result.outData = static_cast<TestData>(~inData);
        promise.set_value(result);
        return promise.get_future();
    }
};

#endif
