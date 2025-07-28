/// @copyright : 2022 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#ifndef SKELETON_IMPLS_HPP
#define SKELETON_IMPLS_HPP

#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/api/setgethandlertest_skeleton.h"
#include "utils_new.h"

using namespace com::testing::bt::api::skeleton;
using namespace com::testing::bt::api;

class SetGetHandlerTestSkeletonImpl : public SetGetHandlerTestSkeleton
{
public:
    SetGetHandlerTestSkeletonImpl(const ara::com::InstanceIdentifier& f_instance)
        : SetGetHandlerTestSkeleton(f_instance)
    {
        FillContainer(fieldData.m_value);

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
            for (uint32_t i = 0, end = sizeof(fieldData.m_value); i < end; i++)
            {
                fieldData.m_value[i] = dataToBeSet.m_value[i];
            }
            promise.set_value(fieldData);

            INFO_PRINTF("Field Setter function finished \n");
            return promise.get_future();
        };

        FieldSetGet.RegisterGetHandler(getterSample);
        FieldSetGet.RegisterSetHandler(setterSample);

        FieldSetGet.Update(fieldData);
    }

    TestFieldData fieldData;
};

#endif
