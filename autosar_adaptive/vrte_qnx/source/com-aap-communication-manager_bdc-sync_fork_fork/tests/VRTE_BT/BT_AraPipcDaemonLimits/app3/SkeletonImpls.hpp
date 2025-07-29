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
#include "com/testing/bt/arapipcdaemonlimits/imethodapp_skeleton.h"

using namespace com::testing::bt::arapipcdaemonlimits::skeleton;
using namespace com::testing::bt::arapipcdaemonlimits;

class IMethodAppSkeletonImpl : public IMethodAppSkeleton
{
public:
    IMethodAppSkeletonImpl(const ara::com::InstanceIdentifier& f_instance) : IMethodAppSkeleton(f_instance)
    {
    }

    IMethodAppSkeletonImpl(const ara::core::InstanceSpecifier f_instance) : IMethodAppSkeleton(f_instance)
    {
    }

    ara::core::Future<OutputinOut> inOut(const DataMessage input0) override
    {
        INFO_PRINTF("Method inOut()\n");

        ara::core::Promise<OutputinOut> promise;
        struct OutputinOut result;
        for (uint32_t i = 0; i < input0.data.size(); i++)
        {
            result.outData.data[i] = static_cast<uint8_t>(~input0.data[i]);
        }
        promise.set_value(result);

        return promise.get_future();
    }
};


#endif
