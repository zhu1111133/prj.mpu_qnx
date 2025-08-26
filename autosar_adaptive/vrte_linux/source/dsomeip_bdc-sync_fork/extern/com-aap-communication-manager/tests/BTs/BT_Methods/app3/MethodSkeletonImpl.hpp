/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef BT_METHODS_APP3_SKELETON_IMPL
#define BT_METHODS_APP3_SKELETON_IMPL

#include "ac3log/simplelogger.hpp"
#include "com/bosch/vrte/com/it/method/imethodapp3_skeleton.h"

static std::atomic<MethodKind> tmpResult;
namespace it_method = com::bosch::vrte::com::it::method;

// Method's definition
it_method::OutputInOut MyApp3InOut(const DataMessage input0)
{
    INFO_PRINTF(" Method Call InOut \n");

    // The method is called first from App2
    struct it_method::OutputInOut Output;
    uint32_t i   = 0;
    uint32_t end = sizeof(input0.Data);
    for (i = 0; i < end; i++)
    {
        Output.odataMtd.Data[i] = static_cast<uint8_t>(~input0.Data[i]);
    }
    tmpResult.store(MethodKind::kInOut);
    return (Output);
}

class IMethodApp3SkeletonImpl : public it_method::skeleton::IMethodApp3Skeleton
{
public:
    ~IMethodApp3SkeletonImpl()
    {
    }

    IMethodApp3SkeletonImpl(const ara::com::InstanceIdentifier& f_instance)
        : it_method::skeleton::IMethodApp3Skeleton(f_instance)
    {
    }

    // deployed someip method
    ara::core::Future<it_method::OutputInOut> InOut(const DataMessage input0) override
    {
        INFO_PRINTF("---------------------------------------\n");
        INFO_PRINTF("Method InOut()\n");
        INFO_PRINTF("---------------------------------------\n");
        ara::core::Promise<it_method::OutputInOut> promise;

        struct it_method::OutputInOut result = MyApp3InOut(input0);

        promise.set_value(result);

        INFO_PRINTF("---------------------------------------\n");

        return promise.get_future();
    }

    // different type input and output
    ara::core::Future<it_method::OutputInOutU8> InOutU8(const MethodKind input0) override
    {
        INFO_PRINTF("---------------------------------------\n");
        INFO_PRINTF("Method InOutU8()\n");
        INFO_PRINTF("---------------------------------------\n");
        ara::core::Promise<it_method::OutputInOutU8> promise;

        it_method::OutputInOutU8 result;
        result.odataMtd = input0;
        tmpResult.store(MethodKind::kInOutU8);

        promise.set_value(result);
        INFO_PRINTF("---------------------------------------\n");

        return promise.get_future();
    }

    ara::core::Future<it_method::OutputOnlyOut> OnlyOut(void) override
    {
        INFO_PRINTF("---------------------------------------\n");
        INFO_PRINTF("Method OnlyOut()\n");
        INFO_PRINTF("---------------------------------------\n");
        ara::core::Promise<it_method::OutputOnlyOut> promise;

        struct it_method::OutputOnlyOut result;
        uint32_t i   = 0;
        uint32_t end = sizeof(result.odataMtd.Data);
        for (i = 0; i < end; i++)
        {
            result.odataMtd.Data[i] = static_cast<uint8_t>(~(i % 255));
        }
        promise.set_value(result);

        INFO_PRINTF("---------------------------------------\n");

        return promise.get_future();
    }

    // different type output
    ara::core::Future<it_method::OutputOnlyOutU8> OnlyOutU8(void) override
    {
        INFO_PRINTF("---------------------------------------\n");
        INFO_PRINTF("Method OnlyOutU8()\n");
        INFO_PRINTF("---------------------------------------\n");
        ara::core::Promise<it_method::OutputOnlyOutU8> promise;

        it_method::OutputOnlyOutU8 result;
        result.odataMtd = MethodKind::kOutU8;
        promise.set_value(result);

        INFO_PRINTF("---------------------------------------\n");

        return promise.get_future();
    }

    void OnlyIn(const DataMessage input0)
    {
        INFO_PRINTF("Function OnlyIn called\n");
        // check if the received input is valid
        bool failed  = false;
        uint32_t i   = 0;
        uint32_t end = sizeof(input0.Data);
        for (i = 0; i < end; i++)
        {
            if (input0.Data[i] != static_cast<uint8_t>(i % 255))
                failed = true;
        }

        if (failed)
        {
            tmpResult.store(MethodKind::kDefault);
        }
        else
        {
            tmpResult.store(MethodKind::kIn);
        }
        INFO_PRINTF("Result: %d\n", tmpResult.load());
    }

    // different type intput
    void OnlyInU8(const MethodKind input0)
    {
        INFO_PRINTF("Function OnlyInU8 called\n");
        tmpResult.store(input0);
        INFO_PRINTF("Result: %d\n", tmpResult.load());
    }
};

#endif // BT_METHODS_APP3_SKELETON_IMPL
