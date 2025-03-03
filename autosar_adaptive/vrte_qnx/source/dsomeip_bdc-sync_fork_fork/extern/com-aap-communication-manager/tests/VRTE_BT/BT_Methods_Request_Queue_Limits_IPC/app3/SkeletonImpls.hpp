//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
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
#include "com/testing/bt/methodsrequestqueuelimitsipc/imethodapp_skeleton.h"

#include <cstdint>

using namespace com::testing::bt::methodsrequestqueuelimitsipc::skeleton;
using namespace com::testing::bt::methodsrequestqueuelimitsipc;

static uint8_t realMethodCalls = 0U;

class IMethodAppSkeletonImpl : public IMethodAppSkeleton
{
public:
    IMethodAppSkeletonImpl(const ara::com::InstanceIdentifier& f_instance, ara::com::MethodCallProcessingMode mode)
        : IMethodAppSkeleton(f_instance, mode)
    {
    }

    IMethodAppSkeletonImpl(const ara::core::InstanceSpecifier f_instance, ara::com::MethodCallProcessingMode mode)
        : IMethodAppSkeleton(f_instance, mode)
    {
    }

    ara::core::Future<OutputinOut> inOut(const uint8_t input0) override
    {
        // std::cout << "Method inOut()"<< +input0 << std::endl;
        realMethodCalls++;
        ara::core::Promise<OutputinOut> promise;
        struct OutputinOut result;
        result.outData = input0;
        promise.set_value(result);

        return promise.get_future();
    }

    void onlyInFF(const uint8_t input0) override
    {
        // Note that it's ok to use this variable for both functions since the normal and FF methods are tested in 2
        // separate test cases
        realMethodCalls++;
        INFO_PRINTF("Function onlyInFF called: %d\n", input0);
        onlyInFF_Counter = input0;
    }

    uint8_t onlyInFF_Counter = 0;
};

#endif
