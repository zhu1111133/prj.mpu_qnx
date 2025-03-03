// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "client_sock_utils.h"
#include "com/testing/bt/tlv/structure/teststructtlvdynamiclengthfield_skeleton.h"
#include "com/testing/bt/tlv/structure/teststructtlvfixedlengthfield_skeleton.h"
#include "com/testing/bt/tlv/structure/teststructtlvwithoptionalmembers_skeleton.h"

#define APP_NAME "/app2" /* unique identifier */

using namespace com::testing::bt::tlv::structure::skeleton;

void sendStructTlvFixedLengthFieldEvents(TestStructTlvFixedLengthFieldSkeleton& skeleton);
void sendStructTlvDynamicLengthFieldEvents(TestStructTlvDynamicLengthFieldSkeleton& skeleton);
void sendStructTlvWithOptionalMembersEvents(TestStructTlvWithOptionalMembersSkeleton& skeleton);

void loop()
{
    TestStructTlvFixedLengthFieldSkeleton structTlvFixedLengthFieldSkeleton(structtlvfixedlengthfieldInstance);
    TestStructTlvDynamicLengthFieldSkeleton structTlvDynamicLengthFieldSkeleton(structtlvdynamiclengthfieldInstance);
    TestStructTlvWithOptionalMembersSkeleton structTlvWithOptionalMembersSkeleton(structtlvwithoptionalmemberInstance);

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
        case OFFER_STRUCT_TLV_FIXED_LENGTH_FIELD:
            structTlvFixedLengthFieldSkeleton.OfferService();
            break;
        case OFFER_STRUCT_TLV_DYNAMIC_LENGTH_FIELD:
            structTlvDynamicLengthFieldSkeleton.OfferService();
            break;
        case OFFER_STRUCT_TLV_WITH_OPTIONAL_MEMBERS:
            structTlvWithOptionalMembersSkeleton.OfferService();
            break;
        case SEND_STRUCT_TLV_FIXED_LENGTH_FIELD_EVENTS:
            sendStructTlvFixedLengthFieldEvents(structTlvFixedLengthFieldSkeleton);
            break;
        case SEND_STRUCT_TLV_DYNAMIC_LENGTH_FIELD_EVENTS:
            sendStructTlvDynamicLengthFieldEvents(structTlvDynamicLengthFieldSkeleton);
            break;
        case SEND_STRUCT_TLV_WITH_OPTIONAL_MEMBERS_EVENTS:
            sendStructTlvWithOptionalMembersEvents(structTlvWithOptionalMembersSkeleton);
            break;
        case STRUCT_TLV_FIXED_LENGTH_FIELD_SUBSCRIBE:
        case STRUCT_TLV_DYNAMIC_LENGTH_FIELD_SUBSCRIBE:
        case STRUCT_TLV_WITH_OPTIONAL_MEMBERS_SUBSCRIBE:
        default:
            ERR_PRINTF("Request not supported!");
            break;
        }
    }
}

void sendStructTlvFixedLengthFieldEvents(TestStructTlvFixedLengthFieldSkeleton& skeleton)
{
    // Send Event(SWS_CM_ARA_90443_1, SWS_CM_ARA_90445_1, SWS_CM_ARA_90444_1)
    INFO_PRINTF("%s: TestStructTlvFixedLengthFieldSkeleton - Sending Data testStructTlvFixedLengthField", APP_NAME);
    skeleton.testStructTlvFixedLengthField.Send(tlvStruct);
}

void sendStructTlvDynamicLengthFieldEvents(TestStructTlvDynamicLengthFieldSkeleton& skeleton)
{
    // Send Event(SWS_CM_ARA_90443_1, SWS_CM_ARA_90445_1, SWS_CM_ARA_90444_1)
    INFO_PRINTF("%s: TestStructTlvDynamicLengthFieldSkeleton - Sending Data testStructTlvDynamicLengthField", APP_NAME);
    skeleton.testStructTlvDynamicLengthField.Send(tlvStruct);
}

void sendStructTlvWithOptionalMembersEvents(TestStructTlvWithOptionalMembersSkeleton& skeleton)
{
    // Send Event(SWS_CM_ARA_90443_1, SWS_CM_ARA_90445_1, SWS_CM_ARA_90444_1)
    INFO_PRINTF("%s: TestStructTlvWithOptionalMembersSkeleton - Sending Data testStructTlvWithOptionalMembers",
                APP_NAME);
    tlvStructWithOptionalMembers_app2.a = aData;
    tlvStructWithOptionalMembers_app2.b = bData;
    tlvStructWithOptionalMembers_app2.c = cData;
    tlvStructWithOptionalMembers_app2.d = dData;
    tlvStructWithOptionalMembers_app2.e = eData;
    tlvStructWithOptionalMembers_app2.f = fData;
    tlvStructWithOptionalMembers_app2.g = gData;
    // tlvStructWithOptionalMembers_app2.h and tlvStructWithOptionalMembers_app2.i are not set and therefore they are
    // not transmitted
    skeleton.testStructTlvWithOptionalMembers.Send(tlvStructWithOptionalMembers_app2);
}

int main(int, char*[])
{
    ara::core::Initialize();
    ara::Runtime::GetInstance(APP_NAME);

    loop();

    ara::core::Deinitialize();

    return 0;
}
