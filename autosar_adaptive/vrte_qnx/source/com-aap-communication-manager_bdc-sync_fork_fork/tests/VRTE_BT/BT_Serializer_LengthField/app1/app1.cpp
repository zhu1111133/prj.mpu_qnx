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

// Below line enables verbose logging for this test app
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "client_sock_utils.h"
#include "com/testing/bt/serializer/testlengthfield0_proxy.h"
#include "com/testing/bt/serializer/testlengthfield1_proxy.h"
#include "com/testing/bt/serializer/testlengthfield2_proxy.h"
#include "com/testing/bt/serializer/testlengthfield4_proxy.h"
#include "com/testing/bt/serializer/testlengthfieldnone_proxy.h"
#include "utils_new.h"

#include "gmock/gmock-matchers.h"
#include "gtest/gtest.h"
#include <vector>

static constexpr const char* APP_NAME = "/app1"; // unique identifier

namespace tests
{
namespace binarytests
{
namespace bt_serializer_lengthlield
{
namespace
{
using namespace com::testing::bt::serializer::proxy;
using namespace ::testing;

std::unique_ptr<sock_utils::ClientSock> controlSocket;

} // namespace

/// @brief Binary tests for COM events' serializer lengthfield.
/// @page BT_Serializer_LengthField
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Serializer_LengthField
///     :id: TS_BT_Serializer_LengthField
///     :status: accepted
///     :tests: SWS_CM_EXT_00253_1, SWS_CM_EXT_00254_1, SWS_CM_EXT_00255_1, SWS_CM_EXT_00256_1, SWS_CM_EXT_00258_1,
///             SWS_CM_EXT_00259_1,SWS_CM_EXT_00260_1, SWS_CM_EXT_00264_1, SWS_CM_EXT_00265_1, SWS_CM_EXT_10218_1,
///             SWS_CM_EXT_10222_1, SWS_CM_EXT_10227_1, SWS_CM_EXT_10230_1, SWS_CM_EXT_10254_1, SWS_CM_EXT_10255_1,
///             SWS_CM_EXT_10258_1, SWS_CM_EXT_10267_1, SWS_CM_EXT_10273_1, SWS_CM_EXT_10275_1, SWS_CM_EXT_10278_1,
///             SWS_CM_EXT_10283_1, 
///             PRS_SOMEIP_00093__COM, PRS_SOMEIP_00094__COM, PRS_SOMEIP_00107__COM, PRS_SOMEIP_00127__COM,
///             PRS_SOMEIP_00375__COM, PRS_SOMEIP_00915__COM, PRS_SOMEIP_00938__COM, SC_COM_GEN_SERIALIZERS,
///             PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///             Testing that event communication with UDP are working correctly with various LengthField values
///
///         .. doxygenpage:: BT_Serializer_LengthField_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}

namespace fixture
{
class BT_Serializer_LengthField : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        log_init();
        ara::Runtime::GetInstance(APP_NAME);

        controlSocket.reset(new sock_utils::ClientSock("192.168.111.11", 5200));
    }

    template<typename Event, typename EventType>
    void setEventHandler(Event& e,
                         std::vector<ara::com::SamplePtr<EventType const>>& samples,
                         pipc::utils::Semaphore& sem)
    {
        e.SetReceiveHandler([&]() {
            e.GetNewSamples([&](ara::com::SamplePtr<EventType const> sample) {
                samples.push_back(std::move(sample));
                sem.post();
            });
        });
    }

    void checkStruct(const StructData& recvStruct)
    {
        ASSERT_EQ(recvStruct.DataStruct.DataInt16, structData.DataStruct.DataInt16);
        ASSERT_EQ(recvStruct.DataStruct.DataInt32, structData.DataStruct.DataInt32);
        ASSERT_EQ(recvStruct.DataStruct.DataInt64, structData.DataStruct.DataInt64);
        ASSERT_EQ(recvStruct.DataInt8, structData.DataInt8);
    }

    template<typename TVariantType>
    void checkStructVariant(const StructVariantData& recvStructVariant, const StructVariantData& expectedStructVariant)
    {
        ASSERT_EQ(*recvStructVariant.DataVariant.template get<TVariantType>(),
                  *expectedStructVariant.DataVariant.template get<TVariantType>());
        ASSERT_EQ(recvStructVariant.DataUint16, expectedStructVariant.DataUint16);
    }

    void checkMap(const MapData& recvMap)
    {
        ASSERT_EQ(recvMap.at(0x2233), mapData.at(0x2233));
        ASSERT_EQ(recvMap.at(0x6677), mapData.at(0x6677));
    }

    void checkStructTlvWithoutLengthField(const StructTlv& recvStructTlv)
    {
        if (recvStructTlv.a.has_value())
        {
            ASSERT_TRUE(structTlvDataWithoutLengthField.a.has_value());
            ASSERT_EQ(*recvStructTlv.a, *structTlvDataWithoutLengthField.a);
        }
    }

    void checkStructTlvWithLengthField(const StructTlv& recvStructTlv)
    {
        if (recvStructTlv.a.has_value())
        {
            ASSERT_TRUE(structTlvDataWithLengthField.a.has_value());
            ASSERT_EQ(*recvStructTlv.a, *structTlvDataWithLengthField.a);
        }

        if (recvStructTlv.b.has_value())
        {
            ASSERT_TRUE(structTlvDataWithLengthField.b.has_value());
            ASSERT_EQ(*recvStructTlv.b, *structTlvDataWithLengthField.b);
        }

        if (recvStructTlv.c.has_value() && !recvStructTlv.c->empty())
        {
            ASSERT_TRUE(structTlvDataWithLengthField.c.has_value());
            ASSERT_FALSE(structTlvDataWithLengthField.c->empty());
            EXPECT_THAT(*recvStructTlv.c, ElementsAreArray(*structTlvDataWithLengthField.c));
        }
    }

    std::vector<ara::com::SamplePtr<StructData const>> structSamples;
    std::vector<ara::com::SamplePtr<ArrayData const>> arraySamples;
    std::vector<ara::com::SamplePtr<vrte_int::it_types::StringData const>> stringSamples;
    std::vector<ara::com::SamplePtr<MapData const>> mapSamples;
    std::vector<ara::com::SamplePtr<VariantData const>> variantSamples;
    std::vector<ara::com::SamplePtr<VectorData const>> vectorSamples;
    std::vector<ara::com::SamplePtr<CompareArrayData const>> compareSamples;
    std::vector<ara::com::SamplePtr<StructVariantData const>> structVariantSamples;
    std::vector<ara::com::SamplePtr<StructTlv const>> structTlvSamples;

    pipc::utils::Semaphore structSem{0, false};
    pipc::utils::Semaphore arraySem{0, false};
    pipc::utils::Semaphore stringSem{0, false};
    pipc::utils::Semaphore mapSem{0, false};
    pipc::utils::Semaphore variantSem{0, false};
    pipc::utils::Semaphore vectorSem{0, false};
    pipc::utils::Semaphore compareSem{0, false};
    pipc::utils::Semaphore structVariantSem{0, false};
    pipc::utils::Semaphore structTlvSem{0, false};
};
} // namespace fixture

using fixture::BT_Serializer_LengthField;

/// @page BT_Serializer_LengthField_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication in case that LengthField is 0 and byte order is Big endian**
///
/// **Test Steps**
///     1. Scapy(Server) offers service that has multi events
///     2. App1 subscribes to its events and checks received events different payloads
///
/// **Expected Result:**
///     1. When App1 receives event from Scapy(Server), the payload is the same as expected data.
/// @endverbatim
/// @}
///@ID{[SWS_CM_EXT_00253_1]}
TEST_F(BT_Serializer_LengthField, EventClient_LengthField_0)
{
    controlSocket->send_message(RequestType::OFFER_LENGTH_FIELD0);

    INFO_PRINTF("app1: TestLengthField0Proxy - GetProxy");
    auto start = std::chrono::steady_clock::now();
    auto proxy = GetProxy<TestLengthField0Proxy>(lengthField0Instance);
    ASSERT_TRUE(proxy);
    auto end = std::chrono::steady_clock::now();
    std::cout << "EventClient_LengthField_0 GetProxy time difference = "
              << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() << "[ms]" << std::endl;

    setEventHandler(proxy->testStruct, structSamples, structSem);
    setEventHandler(proxy->testArray, arraySamples, arraySem);
    setEventHandler(proxy->testString, stringSamples, stringSem);

    controlSocket->send_message(RequestType::LENGTH_FIELD0_SUBSCRIBE);
    // Subscribe
    {
        auto start = std::chrono::steady_clock::now();
        ASSERT_TRUE(SubscribeEvents(proxy->testStruct, proxy->testArray, proxy->testString));
        auto end = std::chrono::steady_clock::now();
        std::cout << "EventClient_LengthField_0 SubscribeEvents time difference = "
                  << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() << "[ms]" << std::endl;
    }

    controlSocket->send_message(RequestType::SEND_LENGTH_FIELD0_EVENTS);

    ASSERT_TRUE(structSem.waitFor(10s));
    ASSERT_TRUE(structSem.waitFor(10s));
    checkStruct(*structSamples.at(0));
    // Test for part of PRS_SOMEIP_00938__COM
    // Receive Event(Struct with unexpected data)
    checkStruct(*structSamples.at(1));

    ASSERT_TRUE(arraySem.waitFor(10s));
    ASSERT_EQ(*arraySamples.front(), arrayData);

    ASSERT_TRUE(stringSem.waitFor(10s));
    ASSERT_EQ(*stringSamples.front(), stringData);
}

/// @page BT_Serializer_LengthField_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication in case that LengthField is 1 and byte order is Big endian**
///
/// **Test Steps**
///     1. Scapy(Server) offers service that has multi events
///     2. App1 subscribes to its events and checks received events different payloads
///
/// **Expected Result:**
///     1. When App1 receives event from Scapy(Server), the payload is the same as expected data.
/// @endverbatim
/// @}
///@ID{[SWS_CM_EXT_00254_1], [SWS_CM_EXT_10283_1], [SWS_CM_EXT_00264_1]}
TEST_F(BT_Serializer_LengthField, EventClient_LengthField_1)
{
    controlSocket->send_message(RequestType::OFFER_LENGTH_FIELD1);

    INFO_PRINTF("app1: TestLengthField1Proxy - GetProxy");
    auto start = std::chrono::steady_clock::now();
    auto proxy = GetProxy<TestLengthField1Proxy>(lengthField1Instance);
    ASSERT_TRUE(proxy);
    auto end = std::chrono::steady_clock::now();
    std::cout << "EventClient_LengthField_1 GetProxy time difference = "
              << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() << "[ms]" << std::endl;

    setEventHandler(proxy->testStruct, structSamples, structSem);
    setEventHandler(proxy->testArray, arraySamples, arraySem);
    setEventHandler(proxy->testString, stringSamples, stringSem);
    setEventHandler(proxy->testMap, mapSamples, mapSem);
    setEventHandler(proxy->testVariant, variantSamples, variantSem);
    setEventHandler(proxy->testVector, vectorSamples, vectorSem);
    setEventHandler(proxy->testCompareArray, compareSamples, compareSem);
    setEventHandler(proxy->testStructVariant, structVariantSamples, structVariantSem);
    setEventHandler(proxy->testStructTlv, structTlvSamples, structTlvSem);

    controlSocket->send_message(RequestType::LENGTH_FIELD1_SUBSCRIBE);
    // Subscribe
    {
        auto start = std::chrono::steady_clock::now();
        ASSERT_TRUE(SubscribeEvents(proxy->testStruct,
                                    proxy->testArray,
                                    proxy->testString,
                                    proxy->testMap,
                                    proxy->testVariant,
                                    proxy->testVector,
                                    proxy->testCompareArray,
                                    proxy->testStructVariant,
                                    proxy->testStructTlv));
        auto end = std::chrono::steady_clock::now();
        std::cout << "EventClient_LengthField_1 SubscribeEvents time difference = "
                  << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() << "[ms]" << std::endl;
    }

    controlSocket->send_message(RequestType::SEND_LENGTH_FIELD1_EVENTS);
    // Receive Event(Struct)
    ASSERT_TRUE(structSem.waitFor(10s));
    ASSERT_TRUE(structSem.waitFor(10s));
    checkStruct(*structSamples.at(0));
    // Test for part of PRS_SOMEIP_00938__COM
    // Receive Event(Struct with unexpected data)
    checkStruct(*structSamples.at(1));

    // Receive Event(String)
    ASSERT_TRUE(stringSem.waitFor(10s));
    ASSERT_EQ(*stringSamples.front(), stringData);

    // Receive Event(Array)
    ASSERT_TRUE(arraySem.waitFor(10s));
    ASSERT_EQ(*arraySamples.front(), arrayData);

    // Receive Event(Map)
    ASSERT_TRUE(mapSem.waitFor(10s));
    checkMap(*mapSamples.front());

    // Receive Event(Variant)
    ASSERT_TRUE(variantSem.waitFor(10s));
    ASSERT_EQ(*(*variantSamples.front()).template get<uint8_t>(), static_cast<uint8_t>(0x99));

    // Receive Event(Vector)
    ASSERT_TRUE(vectorSem.waitFor(10s));
    ASSERT_TRUE(compareContainers(*vectorSamples.front(), vectorData));

    // Receive Event
    ASSERT_TRUE(compareSem.waitFor(10s));
    ASSERT_TRUE(compareContainers(*compareSamples.front(), compareData));

    // Receive Event(StructVariant)
    ASSERT_TRUE(structVariantSem.waitFor(10s));
    StructVariantData expectedStructVariant = {static_cast<uint8_t>(0x99), 0xAABB};
    checkStructVariant<uint8_t>(*structVariantSamples.front(), expectedStructVariant);

    // Receive Event(StructTlv)
    ASSERT_TRUE(structTlvSem.waitFor(10s));
    ASSERT_TRUE(structTlvSem.waitFor(10s));
    checkStructTlvWithLengthField(*structTlvSamples.at(0));
    checkStructTlvWithLengthField(*structTlvSamples.at(1));
}

/// @page BT_Serializer_LengthField_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication in case that LengthField is 2 and byte order is Big endian**
///
/// **Test Steps**
///     1. Scapy(Server) offers service that has multi events
///     2. App1 subscribes to its events and checks received events different payloads
///
/// **Expected Result:**
///     1. When App1 receives event from Scapy(Server), the payload is the same as expected data.
/// @endverbatim
/// @}
///@ID{[SWS_CM_EXT_00254_1], [SWS_CM_EXT_10283_1], [SWS_CM_EXT_00264_1]}
TEST_F(BT_Serializer_LengthField, EventClient_LengthField_2)
{
    controlSocket->send_message(RequestType::OFFER_LENGTH_FIELD2);

    INFO_PRINTF("app1: TestLengthField2Proxy - GetProxy");
    auto proxy = GetProxy<TestLengthField2Proxy>(lengthField2Instance);
    ASSERT_TRUE(proxy);

    setEventHandler(proxy->testStruct, structSamples, structSem);
    setEventHandler(proxy->testArray, arraySamples, arraySem);
    setEventHandler(proxy->testString, stringSamples, stringSem);
    setEventHandler(proxy->testMap, mapSamples, mapSem);
    setEventHandler(proxy->testVariant, variantSamples, variantSem);
    setEventHandler(proxy->testVector, vectorSamples, vectorSem);
    setEventHandler(proxy->testStructVariant, structVariantSamples, structVariantSem);
    setEventHandler(proxy->testStructTlv, structTlvSamples, structTlvSem);

    controlSocket->send_message(RequestType::LENGTH_FIELD2_SUBSCRIBE);
    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->testStruct,
                                proxy->testArray,
                                proxy->testString,
                                proxy->testMap,
                                proxy->testVariant,
                                proxy->testVector,
                                proxy->testStructVariant,
                                proxy->testStructTlv));

    controlSocket->send_message(RequestType::SEND_LENGTH_FIELD2_EVENTS);
    // Receive Event(Struct)
    ASSERT_TRUE(structSem.waitFor(10s));
    ASSERT_TRUE(structSem.waitFor(10s));
    checkStruct(*structSamples.at(0));
    // Test for part of PRS_SOMEIP_00938__COM
    // Receive Event(Struct with unexpected data)
    checkStruct(*structSamples.at(1));

    // Receive Event(String)
    ASSERT_TRUE(stringSem.waitFor(10s));
    ASSERT_EQ(*stringSamples.front(), stringData);

    // Receive Event(Array)
    ASSERT_TRUE(arraySem.waitFor(10s));
    ASSERT_EQ(*arraySamples.front(), arrayData);

    // Receive Event(Map)
    ASSERT_TRUE(mapSem.waitFor(10s));
    checkMap(*mapSamples.front());

    // Receive Event(Variant)
    ASSERT_TRUE(variantSem.waitFor(10s));
    ASSERT_EQ(*(*variantSamples.front()).template get<uint16_t>(), static_cast<uint16_t>(0x8899));

    // Receive Event(Vector)
    ASSERT_TRUE(vectorSem.waitFor(10s));
    ASSERT_TRUE(compareContainers(*vectorSamples.front(), vectorData));

    // Receive Event(StructVariant)
    ASSERT_TRUE(structVariantSem.waitFor(10s));
    StructVariantData expectedStructVariant = {static_cast<uint16_t>(0x8899), 0xAABB};
    checkStructVariant<uint16_t>(*structVariantSamples.front(), expectedStructVariant);

    // Receive Event(StructTlv)
    ASSERT_TRUE(structTlvSem.waitFor(10s));
    ASSERT_TRUE(structTlvSem.waitFor(10s));
    checkStructTlvWithLengthField(*structTlvSamples.at(0));
    checkStructTlvWithLengthField(*structTlvSamples.at(1));
}

/// @page BT_Serializer_LengthField_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication in case that LengthField is 4 and byte order is Big endian**
///
/// **Test Steps**
///     1. Scapy(Server) offers service that has multi events
///     2. App1 subscribes to its events and checks received events different payloads
///
/// **Expected Result:**
///     1. When App1 receives event from Scapy(Server), the payload is the same as expected data.
/// @endverbatim
/// @}
///@ID{[SWS_CM_EXT_00254_1], [SWS_CM_EXT_10283_1], [SWS_CM_EXT_00264_1]}
TEST_F(BT_Serializer_LengthField, EventClient_LengthField_4)
{
    controlSocket->send_message(RequestType::OFFER_LENGTH_FIELD4);

    INFO_PRINTF("app1: TestLengthField4Proxy - GetProxy");
    auto proxy = GetProxy<TestLengthField4Proxy>(lengthField4Instance);
    ASSERT_TRUE(proxy);

    setEventHandler(proxy->testStruct, structSamples, structSem);
    setEventHandler(proxy->testArray, arraySamples, arraySem);
    setEventHandler(proxy->testString, stringSamples, stringSem);
    setEventHandler(proxy->testMap, mapSamples, mapSem);
    setEventHandler(proxy->testVariant, variantSamples, variantSem);
    setEventHandler(proxy->testVector, vectorSamples, vectorSem);
    setEventHandler(proxy->testStructVariant, structVariantSamples, structVariantSem);
    setEventHandler(proxy->testStructTlv, structTlvSamples, structTlvSem);

    controlSocket->send_message(RequestType::LENGTH_FIELD4_SUBSCRIBE);
    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->testStruct,
                                proxy->testArray,
                                proxy->testString,
                                proxy->testMap,
                                proxy->testVariant,
                                proxy->testVector,
                                proxy->testStructVariant,
                                proxy->testStructTlv));

    controlSocket->send_message(RequestType::SEND_LENGTH_FIELD4_EVENTS);
    // Receive Event(Struct)
    ASSERT_TRUE(structSem.waitFor(10s));
    ASSERT_TRUE(structSem.waitFor(10s));
    checkStruct(*structSamples.at(0));
    // Test for part of PRS_SOMEIP_00938__COM
    // Receive Event(Struct with unexpected data)
    checkStruct(*structSamples.at(1));

    // Receive Event(String)
    ASSERT_TRUE(stringSem.waitFor(10s));
    ASSERT_EQ(*stringSamples.front(), stringData);

    // Receive Event(Array)
    ASSERT_TRUE(arraySem.waitFor(10s));
    ASSERT_EQ(*arraySamples.front(), arrayData);

    // Receive Event(Map)
    ASSERT_TRUE(mapSem.waitFor(10s));
    checkMap(*mapSamples.front());

    // Receive Event(Variant)
    ASSERT_TRUE(variantSem.waitFor(10s));
    ASSERT_EQ(*(*variantSamples.front()).template get<uint32_t>(), static_cast<uint32_t>(0x66778899));

    // Receive Event(Vector)
    ASSERT_TRUE(vectorSem.waitFor(10s));
    ASSERT_TRUE(compareContainers(*vectorSamples.front(), vectorData));

    // Receive Event(StructVariant)
    ASSERT_TRUE(structVariantSem.waitFor(10s));
    StructVariantData expectedStructVariant = {static_cast<uint32_t>(0x66778899), 0xAABB};
    checkStructVariant<uint32_t>(*structVariantSamples.front(), expectedStructVariant);

    // Receive Event(StructTlv)
    ASSERT_TRUE(structTlvSem.waitFor(10s));
    ASSERT_TRUE(structTlvSem.waitFor(10s));
    checkStructTlvWithLengthField(*structTlvSamples.at(0));
    checkStructTlvWithLengthField(*structTlvSamples.at(1));
}

/// @page BT_Serializer_LengthField_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication in case that LengthField is not set and byte order is Big endian**
///
/// **Test Steps**
///     1. Scapy(Server) offers service that has multi events
///     2. App1 subscribes to its events and checks received events different payloads
///
/// **Expected Result:**
///     1. When App1 receives event from Scapy(Server), the payload is the same as expected data.
/// @endverbatim
/// @}
//@ID{[SWS_CM_EXT_10275_1], [SWS_CM_EXT_00255_1], [SWS_CM_EXT_10283_1], [SWS_CM_EXT_10258_1]}
TEST_F(BT_Serializer_LengthField, EventClient_LengthField_None)
{
    controlSocket->send_message(RequestType::OFFER_LENGTH_FIELD_NONE);

    INFO_PRINTF("app1: TestLengthFieldNoneProxy - GetProxy");
    auto proxy = GetProxy<TestLengthFieldNoneProxy>(lengthFieldNoneInstance);
    ASSERT_TRUE(proxy);

    setEventHandler(proxy->testStruct, structSamples, structSem);
    setEventHandler(proxy->testArray, arraySamples, arraySem);
    setEventHandler(proxy->testString, stringSamples, stringSem);
    setEventHandler(proxy->testMap, mapSamples, mapSem);
    setEventHandler(proxy->testVector, vectorSamples, vectorSem);

    controlSocket->send_message(RequestType::LENGTH_FIELD_NONE_SUBSCRIBE);
    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->testStruct,
                                proxy->testArray,
                                proxy->testString,
                                proxy->testMap,
                                proxy->testVector));

    controlSocket->send_message(RequestType::SEND_LENGTH_FIELD_NONE_EVENTS);
    // Receive Event(Struct)
    ASSERT_TRUE(structSem.waitFor(10s));
    ASSERT_TRUE(structSem.waitFor(10s));
    checkStruct(*structSamples.at(0));
    // Test for part of PRS_SOMEIP_00938__COM
    // Receive Event(Struct with unexpected data)
    checkStruct(*structSamples.at(1));

    // Receive Event(Array)
    ASSERT_TRUE(arraySem.waitFor(10s));
    ASSERT_EQ(*arraySamples.front(), arrayData);

    // Receive Event(String)
    ASSERT_TRUE(stringSem.waitFor(10s));
    ASSERT_EQ(*stringSamples.front(), stringData);

    // Receive Event(Map)
    ASSERT_TRUE(mapSem.waitFor(10s));
    checkMap(*mapSamples.front());

    // Receive Event(Vector)
    ASSERT_TRUE(vectorSem.waitFor(10s));
    ASSERT_TRUE(compareContainers(*vectorSamples.front(), vectorData));
}

} // namespace bt_serializer_lengthlield
} // namespace binarytests
} // namespace tests
