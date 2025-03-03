//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024 ETAS GmbH. All rights reserved.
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
#include "com/testing/bt/iam_disabled/testfieldsmixed_skeleton.h"
#include "com/testing/bt/iam_disabled/testmethodsmixed_skeleton.h"
#include "utils_new.h"

using namespace com::testing::bt::iam_disabled::skeleton;
using namespace com::testing::bt::iam_disabled;

class TestMethodsMixedSkeletonImpl : public TestMethodsMixedSkeleton
{
public:
    TestMethodsMixedSkeletonImpl(const ara::com::InstanceIdentifier& f_instance) : TestMethodsMixedSkeleton(f_instance)
    {
    }

    ara::core::Future<OutputinOutGranted> inOutGranted(const DataMessage inData) override
    {
        INFO_PRINTF("Method inOutGranted()\n");

        ara::core::Promise<OutputinOutGranted> promise;
        struct OutputinOutGranted result;
        for (uint32_t i = 0; i < inData.data.size(); i++)
        {
            result.outData.data[i] = static_cast<uint8_t>(~inData.data[i]);
        }
        promise.set_value(result);

        return promise.get_future();
    }

    ara::core::Future<OutputinOutNotGranted> inOutNotGranted(const DataMessage inData) override
    {
        INFO_PRINTF("Method inOutNotGranted()\n");

        ara::core::Promise<OutputinOutNotGranted> promise;
        struct OutputinOutNotGranted result;
        for (uint32_t i = 0; i < inData.data.size(); i++)
        {
            result.outData.data[i] = static_cast<uint8_t>(~inData.data[i]);
        }
        promise.set_value(result);

        return promise.get_future();
    }
};

class TestFieldsMixedSkeletonImpl : public TestFieldsMixedSkeleton
{
public:
    TestFieldsMixedSkeletonImpl(const ara::com::InstanceIdentifier& f_instance) : TestFieldsMixedSkeleton(f_instance)
    {
        FillContainer(fieldData.data);

        auto getterSample = [&]() {
            INFO_PRINTF("Field Getter function called \n");

            ara::core::Promise<DataMessage> promise;
            promise.set_value(fieldData);

            INFO_PRINTF("Field Getter function finished \n");
            return promise.get_future();
        };

        auto setterSample = [&](const DataMessage& dataToBeSet) {
            INFO_PRINTF("Field Setter function called \n");

            ara::core::Promise<DataMessage> promise;
            for (uint32_t i = 0, end = sizeof(fieldData.data); i < end; i++)
            {
                fieldData.data[i] = dataToBeSet.data[i];
            }
            promise.set_value(fieldData);

            INFO_PRINTF("Field Setter function finished \n");
            return promise.get_future();
        };

        fieldGranted.RegisterGetHandler(getterSample);
        fieldGranted.RegisterSetHandler(setterSample);
        fieldNotGranted.RegisterGetHandler(getterSample);
        fieldNotGranted.RegisterSetHandler(setterSample);

        fieldGranted.Update(fieldData);
        fieldNotGranted.Update(fieldData);
    }

    DataMessage fieldData;
};

#endif