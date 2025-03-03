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

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "client_sock_utils.h"
#include "com/testing/bt/serializer/testlengthfield0_skeleton.h"
#include "com/testing/bt/serializer/testlengthfield1_skeleton.h"
#include "com/testing/bt/serializer/testlengthfield2_skeleton.h"
#include "com/testing/bt/serializer/testlengthfield4_skeleton.h"
#include "com/testing/bt/serializer/testlengthfieldnone_skeleton.h"

static constexpr const char* APP_NAME = "/app2"; // unique identifier

using namespace com::testing::bt::serializer::skeleton;

void sendLengthField0Events(TestLengthField0Skeleton& skeleton);
void sendLengthField1Events(TestLengthField1Skeleton& skeleton);
void sendLengthField2Events(TestLengthField2Skeleton& skeleton);
void sendLengthField4Events(TestLengthField4Skeleton& skeleton);
void sendLengthFieldNoneEvents(TestLengthFieldNoneSkeleton& skeleton);

void loop()
{
    TestLengthField0Skeleton lengthField0Skeleton(lengthField0Instance);
    TestLengthField1Skeleton lengthField1Skeleton(lengthField1Instance);
    TestLengthField2Skeleton lengthField2Skeleton(lengthField2Instance);
    TestLengthField4Skeleton lengthField4Skeleton(lengthField4Instance);
    TestLengthFieldNoneSkeleton lengthFieldNoneSkeleton(lengthFieldNoneInstance);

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
        case OFFER_LENGTH_FIELD0:
            lengthField0Skeleton.OfferService();
            break;
        case OFFER_LENGTH_FIELD1:
            lengthField1Skeleton.OfferService();
            break;
        case OFFER_LENGTH_FIELD2:
            lengthField2Skeleton.OfferService();
            break;
        case OFFER_LENGTH_FIELD4:
            lengthField4Skeleton.OfferService();
            break;
        case OFFER_LENGTH_FIELD_NONE:
            lengthFieldNoneSkeleton.OfferService();
            break;
        case SEND_LENGTH_FIELD0_EVENTS:
            sendLengthField0Events(lengthField0Skeleton);
            break;
        case SEND_LENGTH_FIELD1_EVENTS:
            sendLengthField1Events(lengthField1Skeleton);
            break;
        case SEND_LENGTH_FIELD2_EVENTS:
            sendLengthField2Events(lengthField2Skeleton);
            break;
        case SEND_LENGTH_FIELD4_EVENTS:
            sendLengthField4Events(lengthField4Skeleton);
            break;
        case SEND_LENGTH_FIELD_NONE_EVENTS:
            sendLengthFieldNoneEvents(lengthFieldNoneSkeleton);
            break;
        case LENGTH_FIELD0_SUBSCRIBE:
        case LENGTH_FIELD1_SUBSCRIBE:
        case LENGTH_FIELD2_SUBSCRIBE:
        case LENGTH_FIELD4_SUBSCRIBE:
        case LENGTH_FIELD_NONE_SUBSCRIBE:
        default:
            ERR_PRINTF("Request not supported!");
            break;
        }
    }
}

void sendLengthField0Events(TestLengthField0Skeleton& skeleton)
{
    // Send Event(SWS_CM_EXT_00253_1)
    INFO_PRINTF("%s: TestLengthField0Skeleton - Sending Data testStruct", APP_NAME);
    skeleton.testStruct.Send(structData);

    // Send Event(SWS_CM_EXT_10275_1, PRS_SOMEIP_00094__COM)
    INFO_PRINTF("%s: TestLengthField0Skeleton - Sending Data testString", APP_NAME);
    skeleton.testString.Send(stringData);

    // Send Event(SWS_CM_EXT_00258_1)
    INFO_PRINTF("%s: TestLengthField0Skeleton - Sending Data testArray", APP_NAME);
    skeleton.testArray.Send(arrayData);
}

void sendLengthField1Events(TestLengthField1Skeleton& skeleton)
{
    // Send Event(SWS_CM_EXT_00254_1, SWS_CM_EXT_00256_1, SWS_CM_EXT_10218_1)
    INFO_PRINTF("%s: TestLengthField1Skeleton - Sending Data testStruct", APP_NAME);
    skeleton.testStruct.Send(structData);

    // Send Event(SWS_CM_EXT_10273_1, SWS_CM_EXT_10278_1, RS_SOMEIP_00095, PRS_SOMEIP_00093__COM)
    INFO_PRINTF("%s: TestLengthField1Skeleton - Sending Data testString", APP_NAME);
    skeleton.testString.Send(stringData);

    // Send Event(SWS_CM_EXT_00259_1, SWS_CM_EXT_00260_1, SWS_CM_EXT_10222_1)
    INFO_PRINTF("%s: TestLengthField1Skeleton - Sending Data testArray", APP_NAME);
    skeleton.testArray.Send(arrayData);

    // Send Event(SWS_CM_EXT_00264_1, SWS_CM_EXT_00265_1)
    INFO_PRINTF("%s: TestLengthField1Skeleton - Sending Data testMap", APP_NAME);
    skeleton.testMap.Send(mapData);

    // Send Event(SWS_CM_EXT_10254_1, SWS_CM_EXT_10255_1, SWS_CM_EXT_10230_1, PRS_SOMEIP_00127__COM)
    INFO_PRINTF("%s: TestLengthField1Skeleton - Sending Data testVariant", APP_NAME);
    skeleton.testVariant.Send(VariantData(static_cast<uint8_t>(0x99)));

    // Send Event(PRS_SOMEIP_00107__COM)
    INFO_PRINTF("%s: TestLengthField1Skeleton - Sending Data testVector", APP_NAME);
    skeleton.testVector.Send(vectorData);

    // Send Event(PRS_SOMEIP_00375__COM)
    INFO_PRINTF("%s: TestLengthField1Skeleton - Sending Data testCompareArray", APP_NAME);
    skeleton.testCompareArray.Send(compareData);

    INFO_PRINTF("%s: TestLengthField1Skeleton - Sending Data testStructTlv", APP_NAME);
    skeleton.testStructTlv.Send(structTlvDataWithLengthField);

    INFO_PRINTF("%s: TestLengthField1Skeleton - Sending Data testStructTlv w/o Optional Member", APP_NAME);
    skeleton.testStructTlv.Send(structTlvDataWithLengthFieldWithoutOptionalMember);
}

void sendLengthField2Events(TestLengthField2Skeleton& skeleton)
{
    // Send Event(SWS_CM_EXT_00254_1, SWS_CM_EXT_00256_1)
    INFO_PRINTF("%s: TestLengthField2Skeleton - Sending Data testStruct", APP_NAME);
    skeleton.testStruct.Send(structData);

    // Send Event(SWS_CM_EXT_10273_1, SWS_CM_EXT_10278_1, PRS_SOMEIP_00093__COM)
    INFO_PRINTF("%s: TestLengthField2Skeleton - Sending Data testString", APP_NAME);
    skeleton.testString.Send(stringData);

    // Send Event(SWS_CM_EXT_00259_1, SWS_CM_EXT_00260_1)
    INFO_PRINTF("%s: TestLengthField2Skeleton - Sending Data testArray", APP_NAME);
    skeleton.testArray.Send(arrayData);

    // Send Event(SWS_CM_EXT_00264_1, SWS_CM_EXT_00265_1)
    INFO_PRINTF("%s: TestLengthField2Skeleton - Sending Data testMap", APP_NAME);
    skeleton.testMap.Send(mapData);

    // Send Event(SWS_CM_EXT_10254_1, SWS_CM_EXT_10255_1, SWS_CM_EXT_10230_1, PRS_SOMEIP_00127__COM)
    INFO_PRINTF("%s: TestLengthField2Skeleton - Sending Data testVariant", APP_NAME);
    skeleton.testVariant.Send(VariantData(static_cast<uint16_t>(0x8899)));

    // Send Event(PRS_SOMEIP_00107__COM)
    INFO_PRINTF("%s: TestLengthField2Skeleton - Sending Data testVector", APP_NAME);
    skeleton.testVector.Send(vectorData);

    INFO_PRINTF("%s: TestLengthField2Skeleton - Sending Data testStructTlv", APP_NAME);
    skeleton.testStructTlv.Send(structTlvDataWithLengthField);

    INFO_PRINTF("%s: TestLengthField2Skeleton - Sending Data testStructTlv w/o Optional Member", APP_NAME);
    skeleton.testStructTlv.Send(structTlvDataWithLengthFieldWithoutOptionalMember);
}

void sendLengthField4Events(TestLengthField4Skeleton& skeleton)
{
    // Send Event(SWS_CM_EXT_00254_1, SWS_CM_EXT_00256_1)
    INFO_PRINTF("%s: TestLengthField4Skeleton - Sending Data testStruct", APP_NAME);
    skeleton.testStruct.Send(structData);

    // Send Event(SWS_CM_EXT_10273_1, SWS_CM_EXT_10278_1, PRS_SOMEIP_00093__COM)
    INFO_PRINTF("%s: TestLengthField4Skeleton - Sending Data testString", APP_NAME);
    skeleton.testString.Send(stringData);

    // Send Event(SWS_CM_EXT_00259_1, SWS_CM_EXT_00260_1)
    INFO_PRINTF("%s: TestLengthField4Skeleton - Sending Data testArray", APP_NAME);
    skeleton.testArray.Send(arrayData);

    // Send Event(SWS_CM_EXT_00264_1, SWS_CM_EXT_00265_1)
    INFO_PRINTF("%s: TestLengthField4Skeleton - Sending Data testMap", APP_NAME);
    skeleton.testMap.Send(mapData);

    // Send Event(SWS_CM_EXT_10254_1, SWS_CM_EXT_10255_1, SWS_CM_EXT_10230_1, PRS_SOMEIP_00127__COM)
    INFO_PRINTF("%s: TestLengthField4Skeleton - Sending Data testVariant", APP_NAME);
    skeleton.testVariant.Send(VariantData(static_cast<uint32_t>(0x66778899)));

    // Send Event(PRS_SOMEIP_00107__COM)
    INFO_PRINTF("%s: TestLengthField4Skeleton - Sending Data testVector", APP_NAME);
    skeleton.testVector.Send(vectorData);

    INFO_PRINTF("%s: TestLengthField4Skeleton - Sending Data testStructTlv", APP_NAME);
    skeleton.testStructTlv.Send(structTlvDataWithLengthField);

    INFO_PRINTF("%s: TestLengthField4Skeleton - Sending Data testStructTlv w/o Optional Member", APP_NAME);
    skeleton.testStructTlv.Send(structTlvDataWithLengthFieldWithoutOptionalMember);
}

void sendLengthFieldNoneEvents(TestLengthFieldNoneSkeleton& skeleton)
{
    // Send Event(SWS_CM_EXT_00255_1)
    INFO_PRINTF("%s: TestLengthFieldNoneSkeleton - Sending Data testStruct", APP_NAME);
    skeleton.testStruct.Send(structData);

    // Send Event(SWS_CM_EXT_10275_1, PRS_SOMEIP_00094__COM)
    INFO_PRINTF("%s: TestLengthFieldNoneSkeleton - Sending Data testString", APP_NAME);
    skeleton.testString.Send(stringData);

    // Send Event(SWS_CM_EXT_10258_1)
    INFO_PRINTF("%s: TestLengthFieldNoneSkeleton - Sending Data testArray", APP_NAME);
    skeleton.testArray.Send(arrayData);

    // Send Event(SWS_CM_EXT_10267_1)
    INFO_PRINTF("%s: TestLengthFieldNoneSkeleton - Sending Data testMap", APP_NAME);
    skeleton.testMap.Send(mapData);

    // Send Event(SWS_CM_EXT_10258_1)
    INFO_PRINTF("%s: TestLengthFieldNoneSkeleton - Sending Data testVector", APP_NAME);
    skeleton.testVector.Send(vectorData);
}

int main(int, char*[])
{
    ara::core::Initialize();
    ara::Runtime::GetInstance(APP_NAME);

    loop();

    return 0;
}
