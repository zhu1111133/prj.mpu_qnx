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
#include "com/testing/bt/field/notification/ifieldtestemptystruct_skeleton.h"
#include "utils_new.h"

using namespace com::testing::bt::field::notification::skeleton;
using namespace com::testing::bt::field::notification;

class IFieldTestEmptyStructSkeletonImpl : public IFieldTestEmptyStructSkeleton
{
public:
    IFieldTestEmptyStructSkeletonImpl(const ara::com::InstanceIdentifier& f_instance)
        : IFieldTestEmptyStructSkeleton(f_instance)
    {
        auto getterSampleStruct = [&]() {
            INFO_PRINTF("FieldTestStruct Getter function called \n");

            ara::core::Promise<EmptyStruct> promise;
            promise.set_value(fieldDataStruct);

            INFO_PRINTF("FieldTestStruct Getter function finished \n");
            return promise.get_future();
        };

        auto setterSampleStruct = [&](const EmptyStruct& dataToBeSet) {
            INFO_PRINTF("FieldTestStruct Setter function called \n");
            ara::core::Promise<EmptyStruct> promise;
            promise.set_value(dataToBeSet);
            INFO_PRINTF("FieldTestStruct Setter function finished \n");
            return promise.get_future();
        };

        FieldTestStruct.RegisterGetHandler(getterSampleStruct);
        FieldTestStruct.RegisterSetHandler(setterSampleStruct);

        FieldTestStruct.Update(fieldDataStruct);
    }

    EmptyStruct fieldDataStruct;
};

#endif
