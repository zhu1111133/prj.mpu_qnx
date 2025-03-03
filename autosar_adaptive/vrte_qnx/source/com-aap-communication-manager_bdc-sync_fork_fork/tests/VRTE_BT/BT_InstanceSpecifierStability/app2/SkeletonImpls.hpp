/// © 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#ifndef SKELETON_IMPLS_HPP
#define SKELETON_IMPLS_HPP

#include "ara/core/instance_specifier.h"
#include "com/testing/bt/instance_specifier_stability/servicea_skeleton.h"

using namespace com::testing::bt::instance_specifier_stability::skeleton;
using namespace com::testing::bt::instance_specifier_stability;

class ServiceASkeletonImpl : public ServiceASkeleton
{
public:
    ServiceASkeletonImpl(const ara::core::InstanceSpecifier& instance) : ServiceASkeleton(instance)
    {
    }

    ara::core::Future<OutputmethodUint8> methodUint8(const TestData inData) override
    {
        ara::core::Promise<OutputmethodUint8> promise;
        struct OutputmethodUint8 result;
        result.outData = static_cast<TestData>(~inData);
        promise.set_value(result);
        return promise.get_future();
    }
};

#endif
