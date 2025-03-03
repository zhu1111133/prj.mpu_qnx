/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef BT_TYPES_TEST_CONTROLLER_SKELETON_IMPL_HPP
#define BT_TYPES_TEST_CONTROLLER_SKELETON_IMPL_HPP

#include "Definitions.hpp"
#include "Payloads.hpp"
#include "com/testing/bt/types/iapparray_skeleton.h"
#include "com/testing/bt/types/iappcomplex_skeleton.h"
#include "com/testing/bt/types/iappmap_skeleton.h"
#include "com/testing/bt/types/iappsingle_skeleton.h"
#include "com/testing/bt/types/iappstructenum_skeleton.h"
#include "com/testing/bt/types/iappvariant_skeleton.h"
#include "com/testing/bt/types/iappvector_skeleton.h"
#include "com/testing/testcontroller_skeleton.h"

#include <iostream>

using namespace com::testing::bt::types::skeleton;

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass = com::testing::skeleton::TestControllerSkeleton;
    using BaseClass::TestControllerSkeleton;

    ara::core::Future<com::testing::OutputcallCommand> callCommand(TestControllerMsgContainer myMsg) override
    {
        std::cout << "Received message" << std::endl;
        TestControllerMsg* requestMsg = reinterpret_cast<TestControllerMsg*>(&myMsg);
        switch (requestMsg->index())
        {
        case TestControllerMsgs::VariantType::kOfferService:
            offerService(requestMsg->get<TestControllerMsgs::OfferService>().type);
            break;
        case TestControllerMsgs::VariantType::kSendEvents:
            sendEvents(requestMsg->get<TestControllerMsgs::SendEvents>().type);
            break;
        default:;
        }

        ara::core::Promise<com::testing::OutputcallCommand> promise;
        promise.set_value({});
        return promise.get_future();
    }

    void offerService(ServiceType type)
    {
        switch (type)
        {
        case ServiceType::kSingle:
            std::cout << "Offering single" << std::endl;
            singleSkeleton.OfferService();
            break;
        case ServiceType::kVector:
            vectorSkeleton.OfferService();
            break;
        case ServiceType::kStructEnum:
            structEnumSkeleton.OfferService();
            break;
        case ServiceType::kComplex:
            complexSkeleton.OfferService();
            break;
        case ServiceType::kVariant:
            variantSkeleton.OfferService();
            break;
        case ServiceType::kMap:
            mapSkeleton.OfferService();
            break;
        case ServiceType::kArray:
            arraySkeleton.OfferService();
            break;
        default:;
        }
    }

    void sendEvents(ServiceType type)
    {
        switch (type)
        {
        case ServiceType::kSingle:
            sendSingleEvents();
            break;
        case ServiceType::kVector:
            sendVectorEvents();
            break;
        case ServiceType::kStructEnum:
            sendStructEnumEvents();
            break;
        case ServiceType::kComplex:
            sendComplexEvents();
            break;
        case ServiceType::kVariant:
            sendVariantEvents();
            break;
        case ServiceType::kMap:
            sendMapEvents();
            break;
        case ServiceType::kArray:
            sendArrayEvents();
            break;
        default:;
        }
    }

    void sendSingleEvents()
    {
        singleSkeleton.DataApp_BoolSingle.Send(payloadBool);
        singleSkeleton.DataApp_Uint8Single.Send(payloadUint8);
        singleSkeleton.DataApp_Uint16Single.Send(payloadUint16);
        singleSkeleton.DataApp_Uint32Single.Send(payloadUint32);
        singleSkeleton.DataApp_Uint64Single.Send(payloadUint64);
        singleSkeleton.DataApp_Int8Single.Send(payloadInt8);
        singleSkeleton.DataApp_Int16Single.Send(payloadInt16);
        singleSkeleton.DataApp_Int32Single.Send(payloadInt32);
        singleSkeleton.DataApp_Int64Single.Send(payloadInt64);
        singleSkeleton.DataApp_FloatSingle.Send(payloadFloat);
        singleSkeleton.DataApp_DoubleSingle.Send(payloadDouble);
        singleSkeleton.DataApp_EmptyStruct.Send(payloadEmptyStruct);
    }

    void sendVectorEvents()
    {
        vectorSkeleton.DataApp_Int16Vector.Send(payloadVectorOfInts);
        vectorSkeleton.DataApp_String.Send(payloadVectorOfStrings);
    }

    void sendStructEnumEvents()
    {
        structEnumSkeleton.DataApp_Struct.Send(payloadStruct);
    }

    void sendComplexEvents()
    {
        complexSkeleton.DataApp_ArrayU8Vector.Send(payloadComplexArrayU8Vector);
        complexSkeleton.DataApp_ArrayStringVector.Send(payloadComplexArrayStringVector);
        complexSkeleton.DataApp_EnumVector.Send(payloadComplexEnumVector);
        complexSkeleton.DataApp_StringVector.Send(payloadComplexStringVector);
    }

    void sendVariantEvents()
    {
        variantSkeleton.DataApp_Variant.Send(payloadVariantUint8);
        variantSkeleton.DataApp_Variant.Send(payloadVariantUint32);
        variantSkeleton.DataApp_Variant.Send(payloadVariantStringVector);
    }

    void sendMapEvents()
    {
        mapSkeleton.DataApp_Uint8Map.Send(payloadMapOfInts);
        mapSkeleton.DataApp_StringMap.Send(payloadMapOfStrings);
        mapSkeleton.DataApp_StructMap.Send(payloadMapOfStructs);
    }

    void sendArrayEvents()
    {
        arraySkeleton.DataApp_Uint8Array.Send(payloadArrayOfUint8);
        arraySkeleton.DataApp_Uint16Array.Send(payloadArrayOfUint16);
        arraySkeleton.DataApp_Uint32Array.Send(payloadArrayOfUint32);
        arraySkeleton.DataApp_Uint64Array.Send(payloadArrayOfUint64);
        arraySkeleton.DataApp_Int8Array.Send(payloadArrayOfInt8);
        arraySkeleton.DataApp_Int16Array.Send(payloadArrayOfInt16);
        arraySkeleton.DataApp_Int32Array.Send(payloadArrayOfInt32);
        arraySkeleton.DataApp_Int64Array.Send(payloadArrayOfInt64);
        arraySkeleton.DataApp_FloatArray.Send(payloadArrayOfFloat);
        arraySkeleton.DataApp_DoubleArray.Send(payloadArrayOfDouble);
    }

    /** @brief Skeletons required for the test. */
    IAppSingleSkeleton singleSkeleton{singleInstance};
    IAppComplexSkeleton complexSkeleton{complexInstance};
    IAppMapSkeleton mapSkeleton{mapInstance};
    IAppArraySkeleton arraySkeleton{arrayInstance};
    IAppStructEnumSkeleton structEnumSkeleton{structEnumInstance};
    IAppVariantSkeleton variantSkeleton{variantInstance};
    IAppVectorSkeleton vectorSkeleton{vectorInstance};
};

#endif // BT_TYPES_TEST_CONTROLLER_SKELETON_IMPL_HPP
