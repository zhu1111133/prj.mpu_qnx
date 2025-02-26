#ifndef BT_IPC_SKELETON_METHOD_IMPL_HPP
#define BT_IPC_SKELETON_METHOD_IMPL_HPP

#include "com/testing/bm/testbmmethod_skeleton.h"

using namespace com::testing::bm::skeleton;
using namespace com::testing::bm;

class SkeletonMethodImpl : public TestBMMethodSkeleton
{
public:
    using TestBMMethodSkeleton::TestBMMethodSkeleton;

    ara::core::Future<Outputmethod1Kb> method1Kb(const vectorData input0) override
    {
        ara::core::Promise<Outputmethod1Kb> promise;
        promise.set_value({input0});
        return promise.get_future();
    }

    ara::core::Future<Outputmethod10Kb> method10Kb(const vectorData input0) override
    {
        ara::core::Promise<Outputmethod10Kb> promise;
        promise.set_value({input0});
        return promise.get_future();
    }

    ara::core::Future<Outputmethod100Kb> method100Kb(const vectorData input0) override
    {
        ara::core::Promise<Outputmethod100Kb> promise;
        promise.set_value({input0});
        return promise.get_future();
    }

    ara::core::Future<Outputmethod1Mb> method1Mb(const vectorData input0) override
    {
        ara::core::Promise<Outputmethod1Mb> promise;
        promise.set_value({input0});
        return promise.get_future();
    }
};

#endif