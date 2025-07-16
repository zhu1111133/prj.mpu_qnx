//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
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
#include "com/testing/bt/listenerthread_pool/bt_threadpool_serviceinterface_skeleton.h"

using namespace com::testing::bt::listenerthread_pool::skeleton;
using namespace com::testing::bt::listenerthread_pool;

class TestThreadPoolSkeletonImpl : public BT_ThreadPool_ServiceInterfaceSkeleton
{
public:
    TestThreadPoolSkeletonImpl(const ara::com::InstanceIdentifier& f_instance)
        : BT_ThreadPool_ServiceInterfaceSkeleton(f_instance)
    {
    }

    ara::core::Future<OutputtestConnection> testConnection(const uint8_t inData) override
    {
        ara::core::Promise<OutputtestConnection> promise;
        struct OutputtestConnection result;
        result.outData = inData;
        promise.set_value(result);
        return promise.get_future();
    }
};

#endif