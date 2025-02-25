

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_ara_com_server.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks
#include "ara/runtime.h"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"

#include <iostream>
#include "test/demotest_common.h"
#include "test/demotest_skeleton.h"

using namespace std;
using namespace test;

class DemoServer : public skeleton::DemoTestSkeleton
{
public:
    DemoServer(const ara::com::InstanceIdentifier& f_instance)
        : skeleton::DemoTestSkeleton(f_instance)
    {
    }

    int32_t Init()
    {
        this->OfferService();
        return 0;
    };
    int32_t Shutdown()
    {
        this->StopOfferService();
        return 0;
    }

    void TransferData(const uint64_t input0, const ByteVectorType input1, const uint64_t input2) override
    {
    }

    ara::core::Future<OutputAdd> Add(const uint16_t input0, const uint16_t input1) override
    {
        cout << "Add invoke a=" << input0 << " b=" << input1 << endl;
        ara::core::Promise<OutputAdd> promise;
        OutputAdd res;
        res.sum = input0 + input1;
        promise.set_value(res);
        return promise.get_future();
    }
};

int main()
{
    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false) {
        cout << "Initialize failed" << endl;
        return -1;
    }

    ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance("test_ara_com_server"));  // This function initialises COM-Runtime
    ara::com::InstanceIdentifier l_instance("1");
    DemoServer* demo = new DemoServer(l_instance);
    demo->Init();

    for (;;) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    demo->Shutdown();
    delete demo;
    ara::core::Deinitialize();
    return 0;
}
