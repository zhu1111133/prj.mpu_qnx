//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "client_sock_utils.h"
#include "com/testing/bt/serializer/testarraydata_skeleton.h"
#include "com/testing/bt/serializer/testenumdata_skeleton.h"
#include "com/testing/bt/serializer/testprimitivedata_skeleton.h"
#include "com/testing/bt/serializer/teststringdata_skeleton.h"
#include "com/testing/bt/serializer/teststructdata_skeleton.h"
#include "com/testing/bt/serializer/testvariantdata_skeleton.h"
#include "com/testing/bt/serializer/testvectordata_skeleton.h"

static constexpr const char* MQ_APP_NAME = "/app2"; // unique identifier
static constexpr const char* APP_N       = "app2";

using namespace com::testing::bt::serializer::skeleton;

void sendPrimitiveEvents(TestPrimitiveDataSkeleton& skeleton);
void sendStringEvents(TestStringDataSkeleton& skeleton);
void sendVectorEvents(TestVectorDataSkeleton& skeleton);
void sendStructEvents(TestStructDataSkeleton& skeleton);
void sendEnumEvents(TestEnumDataSkeleton& skeleton);
void sendVariantUintEvent(TestVariantDataSkeleton& skeleton);
void sendVariantStringEvent(TestVariantDataSkeleton& skeleton);
void sendArrayEvents(TestArrayDataSkeleton& skeleton);

void loop()
{
    TestPrimitiveDataSkeleton primitiveDataSkeleton(primitiveInstance);
    TestStringDataSkeleton stringDataSkeleton(stringInstance);
    TestArrayDataSkeleton arrayDataSkeleton(arrayInstance);
    TestVectorDataSkeleton vectorDataSkeleton(vectorInstance);
    TestStructDataSkeleton structDataSkeleton(structInstance);
    TestEnumDataSkeleton enumDataSkeleton(enumInstance);
    TestVariantDataSkeleton variantDataSkeleton(variantInstance);

    sock_utils::ClientSock controlSocket("192.168.111.10", 5200);

    while (true)
    {
        RequestType request;
        if (controlSocket.get_message(request) != 1)
        {
            break;
        }

        switch (request)
        {
        case OFFER_PRIMITIVE:
            primitiveDataSkeleton.OfferService();
            break;
        case OFFER_STRING:
            stringDataSkeleton.OfferService();
            break;
        case OFFER_VECTOR:
            vectorDataSkeleton.OfferService();
            break;
        case OFFER_STRUCT:
            structDataSkeleton.OfferService();
            break;
        case OFFER_EMUN:
            enumDataSkeleton.OfferService();
            break;
        case OFFER_VARIANT:
            variantDataSkeleton.OfferService();
            break;
        case OFFER_ARRAY:
            arrayDataSkeleton.OfferService();
            break;
        case SEND_PRIMITIVE_EVENTS:
            sendPrimitiveEvents(primitiveDataSkeleton);
            break;
        case SEND_STRING_EVENT:
            sendStringEvents(stringDataSkeleton);
            break;
        case SEND_VECTOR_EVENT:
            sendVectorEvents(vectorDataSkeleton);
            break;
        case SEND_STRUCT_EVENT:
            sendStructEvents(structDataSkeleton);
            break;
        case SEND_ENUM_EVENT:
            sendEnumEvents(enumDataSkeleton);
            break;
        case SEND_VARIANT_UINT_EVENT:
            sendVariantUintEvent(variantDataSkeleton);
            break;
        case SEND_VARIANT_STRING_EVENT:
            sendVariantStringEvent(variantDataSkeleton);
            break;
        case SEND_ARRAY_EVENTS:
            sendArrayEvents(arrayDataSkeleton);
            break;
        case PRIMITIVE_EVENT_SUBSCRIBE:
        case STRING_EVENT_SUBSCRIBE:
        case VECTOR_EVENT_SUBSCRIBE:
        case STRUCT_EVENT_SUBSCRIBE:
        case ENUM_EVENT_SUBSCRIBE:
        case VARIANT_EVENT_SUBSCRIBE:
        case ARRAY_EVENT_SUBSCRIBE:
        default:
            ERR_PRINTF("Request not supported!");
            break;
        }
    }
}

void sendPrimitiveEvents(TestPrimitiveDataSkeleton& skeleton)
{
    // Send Event (Bool)
    auto allocate_Bool     = skeleton.testBool.Allocate();
    *allocate_Bool.Value() = (static_cast<bool>(true));
    INFO_PRINTF("%s: skeleton - Sending Data testBool", APP_N);
    skeleton.testBool.Send(std::move(allocate_Bool).Value());

    // Send Event (int8_t)
    auto allocate_Int8     = skeleton.testInt8.Allocate();
    *allocate_Int8.Value() = (static_cast<int8_t>(0x12));
    INFO_PRINTF("%s: skeleton - Sending Data testInt8", APP_N);
    skeleton.testInt8.Send(std::move(allocate_Int8).Value());

    // Send Event (int16_t)
    auto allocate_Int16     = skeleton.testInt16.Allocate();
    *allocate_Int16.Value() = (static_cast<int16_t>(0x3456));
    INFO_PRINTF("%s: skeleton - Sending Data testInt16", APP_N);
    skeleton.testInt16.Send(std::move(allocate_Int16).Value());

    // Send Event (int32_t)
    auto allocate_Int32     = skeleton.testInt32.Allocate();
    *allocate_Int32.Value() = (static_cast<int32_t>(0x789ABCDE));
    INFO_PRINTF("%s: skeleton - Sending Data testInt32", APP_N);
    skeleton.testInt32.Send(std::move(allocate_Int32).Value());

    // Send Event (int64_t)
    auto allocate_Int64     = skeleton.testInt64.Allocate();
    *allocate_Int64.Value() = (static_cast<int64_t>(0x123456789ABCDEF1));
    INFO_PRINTF("%s: skeleton - Sending Data testInt64", APP_N);
    skeleton.testInt64.Send(std::move(allocate_Int64).Value());

    // Send Event (uint8_t)
    auto allocate_Uint8     = skeleton.testUint8.Allocate();
    *allocate_Uint8.Value() = (static_cast<uint8_t>(0x12));
    INFO_PRINTF("%s: skeleton - Sending Data testUint8", APP_N);
    skeleton.testUint8.Send(std::move(allocate_Uint8).Value());

    // Send Event (uint16_t)
    auto allocate_Uint16     = skeleton.testUint16.Allocate();
    *allocate_Uint16.Value() = (static_cast<uint16_t>(0x3456));
    INFO_PRINTF("%s: skeleton - Sending Data testUint16", APP_N);
    skeleton.testUint16.Send(std::move(allocate_Uint16).Value());

    // Send Event (uint32_t)
    auto allocate_Uint32     = skeleton.testUint32.Allocate();
    *allocate_Uint32.Value() = (static_cast<uint32_t>(0x789ABCDE));
    INFO_PRINTF("%s: skeleton - Sending Data testUint32", APP_N);
    skeleton.testUint32.Send(std::move(allocate_Uint32).Value());

    // Send Event (uint64_t)
    auto allocate_Uint64     = skeleton.testUint64.Allocate();
    *allocate_Uint64.Value() = (static_cast<uint64_t>(0x123456789ABCDEF1));
    INFO_PRINTF("%s: skeleton - Sending Data testUint64", APP_N);
    skeleton.testUint64.Send(std::move(allocate_Uint64).Value());

    // Send Event (float)
    auto allocate_Float     = skeleton.testFloat.Allocate();
    *allocate_Float.Value() = (static_cast<float>(0x1));
    INFO_PRINTF("%s: skeleton - Sending Data testFloat", APP_N);
    skeleton.testFloat.Send(std::move(allocate_Float).Value());

    // Send Event (double)
    auto allocate_Double     = skeleton.testDouble.Allocate();
    *allocate_Double.Value() = (static_cast<double>(0x1));
    INFO_PRINTF("%s: skeleton - Sending Data testDouble", APP_N);
    skeleton.testDouble.Send(std::move(allocate_Double).Value());
}
void sendStringEvents(TestStringDataSkeleton& skeleton)
{
    // Send Event (string)
    auto allocate_String     = skeleton.testString.Allocate();
    *allocate_String.Value() = (static_cast<string>("ABCD"));
    INFO_PRINTF("%s: skeleton - Sending Data testString", APP_N);
    skeleton.testString.Send(std::move(allocate_String).Value());
}
void sendVectorEvents(TestVectorDataSkeleton& skeleton)
{
    // Send Event (vector)
    auto allocate_Vector = skeleton.testU16Vector.Allocate();
    allocate_Vector.Value()->resize(3);
    allocate_Vector.Value()->at(0) = 0x1122;
    allocate_Vector.Value()->at(1) = 0x3344;
    allocate_Vector.Value()->at(2) = 0x5566;

    INFO_PRINTF("%s: skeleton - Sending Data testVector", APP_N);
    skeleton.testU16Vector.Send(std::move(allocate_Vector).Value());
}
void sendStructEvents(TestStructDataSkeleton& skeleton)
{
    // Send Event (struct)
    auto allocate_struct                          = skeleton.testStruct.Allocate();
    allocate_struct.Value()->DataStruct.DataInt8  = 0x12;
    allocate_struct.Value()->DataStruct.DataInt16 = 0x3456;
    allocate_struct.Value()->DataStruct.DataInt32 = 0x789ABCDE;
    allocate_struct.Value()->DataBool             = true;
    allocate_struct.Value()->DataInt8             = 0x12;
    allocate_struct.Value()->DataInt16            = 0x3456;
    allocate_struct.Value()->DataInt32            = 0x789ABCDE;
    allocate_struct.Value()->DataInt64            = 0x123456789ABCDEF1;
    allocate_struct.Value()->DataUint8            = 0x12;
    allocate_struct.Value()->DataUint16           = 0x3456;
    allocate_struct.Value()->DataUint32           = 0x789ABCDE;
    allocate_struct.Value()->DataUint64           = 0x123456789ABCDEF1;
    allocate_struct.Value()->DataFloat            = 0x1;
    allocate_struct.Value()->DataDouble           = 0x1;
    allocate_struct.Value()->DataString           = "ABCD";
    allocate_struct.Value()->DataEnum             = Directions::RIGHT;
    allocate_struct.Value()->DataArray            = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    allocate_struct.Value()->DataVector.resize(3);
    allocate_struct.Value()->DataVector.at(0) = 0x1122;
    allocate_struct.Value()->DataVector.at(1) = 0x3344;
    allocate_struct.Value()->DataVector.at(2) = 0x5566;
    allocate_struct.Value()->DataMap.insert(std::pair<uint16_t, uint16_t>(0x2233, 0x4455));
    allocate_struct.Value()->DataMap.insert(std::pair<uint16_t, uint16_t>(0x6677, 0x8899));
    allocate_struct.Value()->DataVariant = static_cast<uint16_t>(0x9988);

    INFO_PRINTF("%s: skeleton - Sending Data testStruct", APP_N);
    skeleton.testStruct.Send(std::move(allocate_struct).Value());
}
void sendEnumEvents(TestEnumDataSkeleton& skeleton)
{
    // Send Event (Enum)
    auto allocate_Enum     = skeleton.testEnum.Allocate();
    *allocate_Enum.Value() = Directions::RIGHT;
    INFO_PRINTF("%s: skeleton - Sending Data testEnum", APP_N);
    skeleton.testEnum.Send(std::move(allocate_Enum).Value());
}
void sendVariantUintEvent(TestVariantDataSkeleton& skeleton)
{
    // Send Event (variant of uint16_t)
    auto allocate_Variant     = skeleton.testVariant.Allocate();
    *allocate_Variant.Value() = static_cast<uint16_t>(0x9988);
    INFO_PRINTF("%s: skeleton - Sending Data testVariant", APP_N);
    skeleton.testVariant.Send(std::move(allocate_Variant).Value());
}
void sendVariantStringEvent(TestVariantDataSkeleton& skeleton)
{
    // Send Event (variant of string)
    auto allocate_Variant     = skeleton.testVariant.Allocate();
    *allocate_Variant.Value() = StringVector({"ABCD"});
    INFO_PRINTF("%s: skeleton - Sending Data testVariant", APP_N);
    skeleton.testVariant.Send(std::move(allocate_Variant).Value());
}
void sendArrayEvents(TestArrayDataSkeleton& skeleton)
{
    // Send Event (array of uint8_t)
    auto allocate_U8Array     = skeleton.testU8Array.Allocate();
    *allocate_U8Array.Value() = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    INFO_PRINTF("%s: skeleton - Sending Data testU8Array", APP_N);
    skeleton.testU8Array.Send(std::move(allocate_U8Array).Value());

    // Send Event (array of uint16_t)
    auto allocate_U16Array     = skeleton.testU16Array.Allocate();
    *allocate_U16Array.Value() = {0x0000, 0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666, 0x7777, 0x8888, 0x9999};
    INFO_PRINTF("%s: skeleton - Sending Data testU16Array", APP_N);
    skeleton.testU16Array.Send(std::move(allocate_U16Array).Value());

    // Send Event (array of uint32_t)
    auto allocate_U32Array     = skeleton.testU32Array.Allocate();
    *allocate_U32Array.Value() = {0x00000000,
                                  0x11111111,
                                  0x22222222,
                                  0x33333333,
                                  0x44444444,
                                  0x55555555,
                                  0x66666666,
                                  0x77777777,
                                  0x88888888,
                                  0x99999999};

    INFO_PRINTF("%s: skeleton - Sending Data testU32Array", APP_N);
    skeleton.testU32Array.Send(std::move(allocate_U32Array).Value());

    // Send Event (multi-dimensional array of uint8_t)
    auto allocate_MultiDimensionalU8Array     = skeleton.testMultiDimensionalU8Array.Allocate();
    *allocate_MultiDimensionalU8Array.Value() = {{{0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
                                                  {10, 11, 12, 13, 14, 15, 16, 17, 18, 19},
                                                  {20, 21, 22, 23, 24, 25, 26, 27, 28, 29},
                                                  {30, 31, 32, 33, 34, 35, 36, 37, 38, 39}}};

    INFO_PRINTF("%s: skeleton - Sending Data testMultiDimensionalU8Array", APP_N);
    auto result = skeleton.testMultiDimensionalU8Array.Send(std::move(allocate_MultiDimensionalU8Array).Value());
}

int main(int, char*[])
{
    ara::core::Initialize();
    ara::Runtime::GetInstance(MQ_APP_NAME);

    loop();

    return 0;
}
