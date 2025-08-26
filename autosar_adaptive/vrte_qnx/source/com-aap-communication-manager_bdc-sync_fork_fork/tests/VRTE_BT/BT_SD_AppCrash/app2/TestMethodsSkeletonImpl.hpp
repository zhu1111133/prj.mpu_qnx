//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef TEST_METHODS_SKELETON_IMPL_HPP
#define TEST_METHODS_SKELETON_IMPL_HPP

#include "com/testing/bt/ipc/testmethods_common.h"
#include "com/testing/bt/ipc/testmethods_skeleton.h"

using namespace com::testing::bt::ipc;
using namespace com::testing::bt::ipc::skeleton;

class TestMethodsSkeletonImpl : public TestMethodsSkeleton
{
public:
    using TestMethodsSkeleton::TestMethodsSkeleton;

    ara::core::Future<Outputinc> inc(const uint8_t inData) override
    {
        Outputinc result;
        result.outData = static_cast<uint8_t>(inData + 1);

        ara::core::Promise<Outputinc> promise;
        promise.set_value(result);
        return promise.get_future();
    }
};

#endif // TEST_METHODS_SKELETON_IMPL_HPP
