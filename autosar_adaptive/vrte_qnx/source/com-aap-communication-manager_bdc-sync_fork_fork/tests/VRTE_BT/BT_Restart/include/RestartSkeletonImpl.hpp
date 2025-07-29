//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef RESTART_SKELETON_IMPL_HPP
#define RESTART_SKELETON_IMPL_HPP

#include "com/testing/bt/test_restart/bt_restart_serviceinterface_skeleton.h"

using namespace com::testing::bt::test_restart;
using namespace com::testing::bt::test_restart::skeleton;

class RestartSkeleton : public BT_Restart_ServiceInterfaceSkeleton
{
public:
    using BT_Restart_ServiceInterfaceSkeleton::BT_Restart_ServiceInterfaceSkeleton;

    ara::core::Future<OutputIncrement> Increment(const uint8_t inData) override
    {
        OutputIncrement result;
        result.outData = static_cast<uint8_t>(inData + 1);

        ara::core::Promise<OutputIncrement> promise;
        promise.set_value(result);
        return promise.get_future();
    }
};

#endif // RESTART_SKELETON_IMPL_HPP
