/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef SKELETON_IMPLS_HPP
#define SKELETON_IMPLS_HPP

#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/ipc/testfields_skeleton.h"
#include "com/testing/bt/ipc/testmethods_skeleton.h"
#include "utils_new.h"

using namespace com::testing::bt::ipc::skeleton;
using namespace com::testing::bt::ipc;

class TestFieldsSkeletonImpl : public TestFieldsSkeleton
{
public:
    TestFieldsSkeletonImpl(const ara::com::InstanceIdentifier& f_instance) : TestFieldsSkeleton(f_instance)
    {
        FillContainer(fieldData.values);

        auto getterSample = [&]() {
            INFO_PRINTF("Field Getter function called \n");

            ara::core::Promise<TestFieldData> promise;
            promise.set_value(fieldData);

            INFO_PRINTF("Field Getter function finished \n");
            return promise.get_future();
        };

        auto setterSample = [&](const TestFieldData& dataToBeSet) {
            INFO_PRINTF("Field Setter function called \n");

            ara::core::Promise<TestFieldData> promise;
            for (uint32_t i = 0, end = sizeof(fieldData.values); i < end; i++)
            {
                fieldData.values[i] = dataToBeSet.values[i];
            }
            promise.set_value(fieldData);

            INFO_PRINTF("Field Setter function finished \n");
            return promise.get_future();
        };

        fieldTest.RegisterGetHandler(getterSample);
        fieldTest.RegisterSetHandler(setterSample);
        fieldNoSet.RegisterGetHandler(getterSample);
        fieldNoGet.RegisterSetHandler(setterSample);
        fieldGet.RegisterGetHandler(getterSample);
        fieldSet.RegisterSetHandler(setterSample);
        fieldGetSet.RegisterGetHandler(getterSample);
        fieldGetSet.RegisterSetHandler(setterSample);

        fieldTest.Update(fieldData);
        fieldNoSet.Update(fieldData);
        fieldNoGet.Update(fieldData);
        fieldGet.Update(fieldData);
        fieldGetSet.Update(fieldData);
    }

    TestFieldData fieldData;
};

class TestMethodsSkeletonImpl : public TestMethodsSkeleton
{
public:
    TestMethodsSkeletonImpl(const ara::com::InstanceIdentifier& f_instance) : TestMethodsSkeleton(f_instance)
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

    ara::core::Future<OutputonlyOut> onlyOut(void) override
    {
        INFO_PRINTF("Method onlyOut()\n");

        ara::core::Promise<OutputonlyOut> promise;
        struct OutputonlyOut result;
        FillContainer(result.outData.data, true);
        promise.set_value(result);

        return promise.get_future();
    }

    void onlyIn(const DataMessage input0) override
    {
        INFO_PRINTF("Method OnlyIn()\n");

        onlyInOk = CheckPayload(input0.data);
    }

    ara::core::Future<OutputinOutVector> inOutVector(const DataMessageLong input0) override
    {
        INFO_PRINTF("Method inOutVector()\n");

        ara::core::Promise<OutputinOutVector> promise;
        OutputinOutVector result;
        for (auto value : input0.data)
        {
            result.outDataVector.data.emplace_back(~value);
        }
        result.outDataVector.startValue = input0.endValue;
        result.outDataVector.endValue   = input0.startValue;
        promise.set_value(result);

        return promise.get_future();
    }

    bool onlyInOk{false};
};

#endif
