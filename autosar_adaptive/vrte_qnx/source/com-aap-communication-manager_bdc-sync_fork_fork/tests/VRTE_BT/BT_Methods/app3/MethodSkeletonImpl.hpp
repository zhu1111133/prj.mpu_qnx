// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

#ifndef BT_METHODS_APP3_SKELETON_IMPL
#define BT_METHODS_APP3_SKELETON_IMPL

#include "ac3log/simplelogger.hpp"
#include "com/bosch/vrte/com/it/method/imethodapp3_skeleton.h"
#include "com/bosch/vrte/com/it/method/imethodmaxslots_skeleton.h"
#include "com/bosch/vrte/com/it/method/imethodprocessingmode_skeleton.h"

static std::atomic<MethodKind> tmpResult;
static bool methodMaxSlotsCalled = false;
static bool isResponseDelay      = false;
pipc::utils::Semaphore responseDelaySem{0, false};
namespace it_method = com::bosch::vrte::com::it::method;

// Method's definition
it_method::OutputInOut MyApp3InOut(const DataMessage idataMtd)
{
    INFO_PRINTF(" Method Call InOut \n");

    // The method is called first from App2
    struct it_method::OutputInOut Output;
    uint32_t i   = 0;
    uint32_t end = sizeof(idataMtd.Data);
    for (i = 0; i < end; i++)
    {
        Output.odataMtd.Data[i] = static_cast<uint8_t>(~idataMtd.Data[i]);
    }
    tmpResult.store(MethodKind::kInOut);
    return (Output);
}

class IMethodApp3SkeletonImpl : public it_method::skeleton::IMethodApp3Skeleton
{
public:
    ~IMethodApp3SkeletonImpl()
    {
        if (isResponseDelay)
        {
            responseDelaySem.post();
            isResponseDelay = false;
        }
    }

    IMethodApp3SkeletonImpl(const ara::com::InstanceIdentifier& f_instance)
        : it_method::skeleton::IMethodApp3Skeleton(f_instance)
    {
    }

    // deployed someip method
    ara::core::Future<it_method::OutputInOut> InOut(const DataMessage idataMtd) override
    {
        INFO_PRINTF("---------------------------------------\n");
        INFO_PRINTF("Method InOut()\n");
        INFO_PRINTF("---------------------------------------\n");
        ara::core::Promise<it_method::OutputInOut> promise;

        struct it_method::OutputInOut result = MyApp3InOut(idataMtd);

        promise.set_value(result);

        INFO_PRINTF("---------------------------------------\n");

        return promise.get_future();
    }

    // different type input and output
    ara::core::Future<it_method::OutputInOutU8> InOutU8(const MethodKind idataMtd) override
    {
        INFO_PRINTF("---------------------------------------\n");
        INFO_PRINTF("Method InOutU8()\n");
        INFO_PRINTF("---------------------------------------\n");
        ara::core::Promise<it_method::OutputInOutU8> promise;

        it_method::OutputInOutU8 result;
        result.odataMtd = idataMtd;
        tmpResult.store(MethodKind::kInOutU8);

        if (isResponseDelay)
        {
            responseDelaySem.waitFor(std::chrono::seconds(100));
        }
        promise.set_value(result);
        INFO_PRINTF("---------------------------------------\n");

        return promise.get_future();
    }

    ara::core::Future<it_method::OutputInOutStruct> InOutStruct(const EmptyStruct idataMtd) override
    {
        INFO_PRINTF("---------------------------------------\n");
        INFO_PRINTF("Method InOutStruct()\n");
        INFO_PRINTF("---------------------------------------\n");
        ara::core::Promise<it_method::OutputInOutStruct> promise;

        it_method::OutputInOutStruct result;
        result.odataMtd = idataMtd;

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

    void OnlyIn(const DataMessage idataMtd)
    {
        INFO_PRINTF("Function OnlyIn called\n");
        // check if the received input is valid
        bool failed  = false;
        uint32_t i   = 0;
        uint32_t end = sizeof(idataMtd.Data);
        for (i = 0; i < end; i++)
        {
            if (idataMtd.Data[i] != static_cast<uint8_t>(i % 255))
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
    void OnlyInU8(const MethodKind idataMtd)
    {
        INFO_PRINTF("Function OnlyInU8 called\n");
        tmpResult.store(idataMtd);
        INFO_PRINTF("Result: %d\n", tmpResult.load());
    }

    // Void Return
    ara::core::Future<void> VoidMethod()
    {
        INFO_PRINTF("Function VoidMethod called\n");
        ara::core::Promise<void> promise;
        promise.set_value();
        return promise.get_future();
    }

    ara::core::Future<it_method::OutputInOutStructTlv> InOutStructTlv(const StructTlv inStructTlv)
    {
        INFO_PRINTF("Method InOutStructTlv called\n");
        ara::core::Promise<it_method::OutputInOutStructTlv> promise;
        it_method::OutputInOutStructTlv result;
        result.outStructTlv = inStructTlv;
        promise.set_value(result);
        return promise.get_future();
    }
};

class IMethodMaxSlotsSkeletonImpl : public it_method::skeleton::IMethodMaxSlotsSkeleton
{
    using BaseClass = it_method::skeleton::IMethodMaxSlotsSkeleton;

public:
    using BaseClass::BaseClass;

    ara::core::Future<BaseClass::isEven_19slotsOutput> isEven_19slots(const uint8_t input) override
    {
        methodMaxSlotsCalled = true;
        ara::core::Promise<BaseClass::isEven_19slotsOutput> promise;
        BaseClass::isEven_19slotsOutput returnValue;
        returnValue.even = !(input & 1);
        promise.set_value(returnValue);
        return promise.get_future();
    }

    ara::core::Future<BaseClass::isEven_20slotsOutput> isEven_20slots(const uint8_t input) override
    {
        methodMaxSlotsCalled = true;
        ara::core::Promise<BaseClass::isEven_20slotsOutput> promise;
        BaseClass::isEven_20slotsOutput returnValue;
        returnValue.even = !(input & 1);
        promise.set_value(returnValue);
        return promise.get_future();
    }

    ara::core::Future<BaseClass::isEven_21slotsOutput> isEven_21slots(const uint8_t input) override
    {
        methodMaxSlotsCalled = true;
        ara::core::Promise<BaseClass::isEven_21slotsOutput> promise;
        BaseClass::isEven_21slotsOutput returnValue;
        returnValue.even = !(input & 1);
        promise.set_value(returnValue);
        return promise.get_future();
    }
};

class IMethodProcessingModeSkeletonImpl : public it_method::skeleton::IMethodProcessingModeSkeleton
{
    using BaseClass = it_method::skeleton::IMethodProcessingModeSkeleton;

public:
    using BaseClass::BaseClass;

    ara::core::Future<it_method::OutputinOutUint8> inOutUint8(const uint8_t inData) override
    {
        if (isResponseDelay && (inData == 1))
        {
            bool ret = responseDelaySem.waitFor(std::chrono::seconds(100));
            if (!ret)
            {
                isResponseDelay = false;
            }
        }

        ara::core::Promise<it_method::OutputinOutUint8> promise;
        it_method::OutputinOutUint8 result;
        result.outData = inData;
        promise.set_value(result);
        return promise.get_future();
    }
};

#endif // BT_METHODS_APP3_SKELETON_IMPL
