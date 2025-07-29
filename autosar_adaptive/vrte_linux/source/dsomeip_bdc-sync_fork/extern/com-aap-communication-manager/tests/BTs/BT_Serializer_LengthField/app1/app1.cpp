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

#include "gtest/gtest.h"
#include <vector>

static constexpr const char* APP_NAME = "/app1"; // unique identifier

using namespace com::testing::bt::serializer::proxy;

std::unique_ptr<sock_utils::ClientSock> controlSocket;

///
/// @defgroup BT_Serializer_LengthField_tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Serializer_LengthField
///     :id: TS_BT_Serializer_LengthField
///     :status: accepted
///     :tests: SWS_CM_00253, SWS_CM_00254, SWS_CM_00255, SWS_CM_00256, SWS_CM_00258, SWS_CM_00259,
///             SWS_CM_00260, SWS_CM_00264, SWS_CM_00265, SWS_CM_10218, SWS_CM_10222, SWS_CM_10227,
///             SWS_CM_10230, SWS_CM_10254, SWS_CM_10255, SWS_CM_10258, SWS_CM_10267, SWS_CM_10273,
///             SWS_CM_10275, SWS_CM_10278,
///             PRS_SOMEIP_00093, PRS_SOMEIP_00094, PRS_SOMEIP_00107, PRS_SOMEIP_00127, PRS_SOMEIP_00375,
///             PRS_SOMEIP_00915, PRS_SOMEIP_00938,
///             SC_COM_GEN_SERIALIZERS, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, BP_DEP_ARA_SOMEIP
///
///         **Test Design**
///             Testing that event communication with UDP are working correctly with various LengthField values
///
///         .. doxygengroup:: BT_Serializer_LengthField_Test_Cases
///             :project: VRTE
/// @endverbatim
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

    std::vector<ara::com::SamplePtr<StructData const>> structSamples;
    std::vector<ara::com::SamplePtr<ArrayData const>> arraySamples;
    std::vector<ara::com::SamplePtr<vrte_int::it_types::StringData const>> stringSamples;
    std::vector<ara::com::SamplePtr<MapData const>> mapSamples;
    std::vector<ara::com::SamplePtr<VariantData const>> variantSamples;
    std::vector<ara::com::SamplePtr<VectorData const>> vectorSamples;
    std::vector<ara::com::SamplePtr<CompareArrayData const>> compareSamples;
    std::vector<ara::com::SamplePtr<StructVariantData const>> structVariantSamples;

    pipc::utils::Semaphore structSem{0, false};
    pipc::utils::Semaphore arraySem{0, false};
    pipc::utils::Semaphore stringSem{0, false};
    pipc::utils::Semaphore mapSem{0, false};
    pipc::utils::Semaphore variantSem{0, false};
    pipc::utils::Semaphore vectorSem{0, false};
    pipc::utils::Semaphore compareSem{0, false};
    pipc::utils::Semaphore structVariantSem{0, false};
};

/// @addtogroup BT_Serializer_LengthField_Test_Cases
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
    // Test for part of PRS_SOMEIP_00938
    // Receive Event(Struct with unexpected data)
    checkStruct(*structSamples.at(1));

    ASSERT_TRUE(arraySem.waitFor(10s));
    ASSERT_EQ(*arraySamples.front(), arrayData);

    ASSERT_TRUE(stringSem.waitFor(10s));
    ASSERT_EQ(*stringSamples.front(), stringData);
}

/// @addtogroup BT_Serializer_LengthField_Test_Cases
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
                                    proxy->testStructVariant));
        auto end = std::chrono::steady_clock::now();
        std::cout << "EventClient_LengthField_1 SubscribeEvents time difference = "
                  << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() << "[ms]" << std::endl;
    }

    controlSocket->send_message(RequestType::SEND_LENGTH_FIELD1_EVENTS);
    // Receive Event(Struct)
    ASSERT_TRUE(structSem.waitFor(10s));
    ASSERT_TRUE(structSem.waitFor(10s));
    checkStruct(*structSamples.at(0));
    // Test for part of PRS_SOMEIP_00938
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
}

/// @addtogroup BT_Serializer_LengthField_Test_Cases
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

    controlSocket->send_message(RequestType::LENGTH_FIELD2_SUBSCRIBE);
    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->testStruct,
                                proxy->testArray,
                                proxy->testString,
                                proxy->testMap,
                                proxy->testVariant,
                                proxy->testVector,
                                proxy->testStructVariant));

    controlSocket->send_message(RequestType::SEND_LENGTH_FIELD2_EVENTS);
    // Receive Event(Struct)
    ASSERT_TRUE(structSem.waitFor(10s));
    ASSERT_TRUE(structSem.waitFor(10s));
    checkStruct(*structSamples.at(0));
    // Test for part of PRS_SOMEIP_00938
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
}

/// @addtogroup BT_Serializer_LengthField_Test_Cases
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

    controlSocket->send_message(RequestType::LENGTH_FIELD4_SUBSCRIBE);
    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->testStruct,
                                proxy->testArray,
                                proxy->testString,
                                proxy->testMap,
                                proxy->testVariant,
                                proxy->testVector,
                                proxy->testStructVariant));

    controlSocket->send_message(RequestType::SEND_LENGTH_FIELD4_EVENTS);
    // Receive Event(Struct)
    ASSERT_TRUE(structSem.waitFor(10s));
    ASSERT_TRUE(structSem.waitFor(10s));
    checkStruct(*structSamples.at(0));
    // Test for part of PRS_SOMEIP_00938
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
}

/// @addtogroup BT_Serializer_LengthField_Test_Cases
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
    ASSERT_TRUE(
        SubscribeEvents(proxy->testStruct, proxy->testArray, proxy->testString, proxy->testMap, proxy->testVector));

    controlSocket->send_message(RequestType::SEND_LENGTH_FIELD_NONE_EVENTS);
    // Receive Event(Struct)
    ASSERT_TRUE(structSem.waitFor(10s));
    ASSERT_TRUE(structSem.waitFor(10s));
    checkStruct(*structSamples.at(0));
    // Test for part of PRS_SOMEIP_00938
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
