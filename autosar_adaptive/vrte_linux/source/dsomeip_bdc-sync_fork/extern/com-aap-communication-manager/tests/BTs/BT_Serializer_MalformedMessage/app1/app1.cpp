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

#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "client_sock_utils.h"
#include "com/testing/bt/serializer_malformed/iappmalformedmessage_proxy.h"
#include "utils_new.h"

#include "gtest/gtest.h"

#define MQ_APP_NAME "/app1" // unique identifier

using namespace com::testing::bt::serializer_malformed::proxy;

enum RequestType : uint8_t
{
    OFFER_INSTANCE            = 1,
    WAIT_FOR_EVENTS_SUBSCRIBE = 2,
    SEND_EVENTS               = 3
};

std::unique_ptr<sock_utils::ClientSock> controlSocket;

///
/// @defgroup BT_Serializer_MalformedMessage_tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Serializer_MalformedMessage
///     :id: TS_BT_Serializer_MalformedMessage
///     :status: accepted
///     :tests: SWS_CM_10416, PRS_SOMEIP_00900, PRS_SOMEIP_00914, PRS_SOMEIP_00916, PRS_SOMEIP_00918,
///             PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, BP_DEP_ARA_SOMEIP, SC_COM_GEN_SERIALIZERS
///
///         **Test Design**
///             Tests that COM behaves correctly when receiving malformed messages. The test setup consists
///             on starting two machines. On one machine the adaptive test application and daemons are stated, and
///             on the other scapy scripts are started. When the test application is ready, it will notify the scapy
///             machine to start sending ok and malformed messaged. In case of a received malformed message,
///             the GetNewSamples should return kNetworkBindingFailure.
///
///         .. doxygengroup:: BT_Serializer_MalformedMessage_Test_Cases
///             :project: VRTE
/// @endverbatim
class BT_Serializer_MalformedMessage : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(MQ_APP_NAME);

        controlSocket.reset(new sock_utils::ClientSock("192.168.111.11", 5200));
    }

    template<typename Event, typename EventType>
    void setEventHandler(Event& e,
                         std::vector<ara::com::SamplePtr<EventType const>>& samples,
                         pipc::utils::Semaphore& sem,
                         uint8_t& malformedMsgCount)
    {
        e.SetReceiveHandler([&]() {
            auto result = e.GetNewSamples([&](ara::com::SamplePtr<EventType const> sample) {
                samples.push_back(std::move(sample));
                sem.post();
            });
            if (!result.HasValue() && result.Error() == ara::com::ComErrc::kNetworkBindingFailure)
            {
                malformedMsgCount++;
                sem.post();
            }
        });
    }
};

bool operator==(const DataStruct& lhs, const DataStruct& rhs)
{
    return (lhs.DataInt8 == rhs.DataInt8) && (lhs.DataInt16 == rhs.DataInt16) && (lhs.DataInt32 == rhs.DataInt32);
}

/// @addtogroup BT_Serializer_MalformedMessage_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication in case malformed message is received**
///
/// **Test Steps**
///     1. Find service offered by scapy.
///     2. Set Event Receive Handlers.
///     3. Subscribe to events.
///     4. Notify scapy to start sending ok and malformed events.
///     5. Check number of ok and malformed events received.
///     6. Check content of ok events.
///
/// **Expected Result:**
///     1. Number of ok samples is as expected.
///     2. Number of malformed events is as expected.
///     3. The ok samples contains the expected data.
///
/// @endverbatim
TEST_F(BT_Serializer_MalformedMessage, TestMalformedMessage)
{
    controlSocket->send_message(RequestType::OFFER_INSTANCE);

    INFO_PRINTF("app1: IAppMalformedMessageProxy - GetProxy");
    auto proxy = GetProxy<IAppMalformedMessageProxy>(ara::com::InstanceIdentifier("2004"));
    ASSERT_TRUE(proxy);

    controlSocket->send_message(RequestType::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(
        SubscribeEvents(proxy->DataApp_Struct, proxy->DataApp_String, proxy->DataApp_Array, proxy->DataApp_Variant));

    std::vector<ara::com::SamplePtr<DataStruct const>> structSamples;
    std::vector<ara::com::SamplePtr<string const>> stringSamples;
    std::vector<ara::com::SamplePtr<U8Array const>> arraySamples;
    std::vector<ara::com::SamplePtr<TestVariant const>> variantSamples;

    pipc::utils::Semaphore structSem{0, false};
    pipc::utils::Semaphore stringSem{0, false};
    pipc::utils::Semaphore arraySem{0, false};
    pipc::utils::Semaphore variantSem{0, false};

    uint8_t structMalformedMsgCount  = 0;
    uint8_t stringMalformedMsgCount  = 0;
    uint8_t arrayMalformedMsgCount   = 0;
    uint8_t variantMalformedMsgCount = 0;

    setEventHandler(proxy->DataApp_Struct, structSamples, structSem, structMalformedMsgCount);
    setEventHandler(proxy->DataApp_String, stringSamples, stringSem, stringMalformedMsgCount);
    setEventHandler(proxy->DataApp_Array, arraySamples, arraySem, arrayMalformedMsgCount);
    setEventHandler(proxy->DataApp_Variant, variantSamples, variantSem, variantMalformedMsgCount);

    controlSocket->send_message(RequestType::SEND_EVENTS);

    ASSERT_TRUE(structSem.waitFor(1s));
    ASSERT_TRUE(structSem.waitFor(1s));
    ASSERT_TRUE(stringSem.waitFor(1s));
    ASSERT_TRUE(stringSem.waitFor(1s));
    ASSERT_TRUE(arraySem.waitFor(1s));
    ASSERT_TRUE(arraySem.waitFor(1s));
    ASSERT_TRUE(variantSem.waitFor(1s));
    ASSERT_TRUE(variantSem.waitFor(1s));
    ASSERT_TRUE(variantSem.waitFor(1s));
    ASSERT_TRUE(variantSem.waitFor(1s));
    ASSERT_TRUE(variantSem.waitFor(1s));
    ASSERT_TRUE(variantSem.waitFor(1s));

    ASSERT_EQ(structSamples.size(), 1);
    ASSERT_EQ(stringSamples.size(), 1);
    ASSERT_EQ(arraySamples.size(), 1);
    ASSERT_EQ(variantSamples.size(), 3);
    ASSERT_EQ(structMalformedMsgCount, 1);
    ASSERT_EQ(stringMalformedMsgCount, 1);
    ASSERT_EQ(arrayMalformedMsgCount, 1);
    ASSERT_EQ(variantMalformedMsgCount, 3);

    // Check values
    DataStruct expectedStruct{0x12, 0x3456, 0x789ABCDE};
    string expectedString("ABCD");
    U8Array expectedArray = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a};

    ASSERT_EQ(*structSamples.front(), expectedStruct);
    ASSERT_EQ(*stringSamples.front(), expectedString);
    ASSERT_EQ(*arraySamples.front(), expectedArray);
    ASSERT_EQ(*(*variantSamples[0]).get<DataStruct>(), expectedStruct);
    ASSERT_EQ(*(*variantSamples[1]).get<string>(), expectedString);
    ASSERT_EQ(*(*variantSamples[2]).get<U8Array>(), expectedArray);
}
