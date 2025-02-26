//=========================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------
//© 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=========================================================================================

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "client_sock_utils.h"
#include "utils_new.h"

#include <atomic>
#include <chrono>
#include <memory>
#include <thread>

#include "com/testing/bt/serializer/testarraydata_proxy.h"
#include "com/testing/bt/serializer/testenumdata_proxy.h"
#include "com/testing/bt/serializer/testprimitivedata_proxy.h"
#include "com/testing/bt/serializer/teststringdata_proxy.h"
#include "com/testing/bt/serializer/teststructdata_proxy.h"
#include "com/testing/bt/serializer/testvariantdata_proxy.h"
#include "com/testing/bt/serializer/testvectordata_proxy.h"

#define MQ_APP_NAME "/app1" // unique identifier

namespace tests
{
namespace binarytests
{
namespace bt_serializer
{
namespace
{
using namespace com::testing::bt::serializer::proxy;

std::unique_ptr<sock_utils::ClientSock> controlSocket;
} // namespace

/// @brief Binary tests for COM events' serialization.
/// @page BT_Serializer
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Serializer
///     :id: TS_Serializer
///     :status: accepted
///     :tests: SWS_CM_EXT_10034, SWS_CM_EXT_10036_1,SWS_CM_EXT_10361_1, SWS_CM_EXT_10042_1, SWS_CM_EXT_10053_1,
///             SWS_CM_EXT_10058_1, SWS_CM_EXT_10060_1,
///             SWS_CM_EXT_10076_1, SWS_CM_EXT_10234_1, SWS_CM_EXT_10235_1, SWS_CM_EXT_10070_1, SWS_CM_EXT_10291_1,
///             SWS_CM_EXT_10294_1, SWS_CM_EXT_10304_1, SWS_CM_EXT_10316_1, SWS_CM_EXT_10326_1, SWS_CM_EXT_10336_1,
///             SWS_CM_EXT_10348_1, PRS_SOMEIP_00065__COM, PRS_SOMEIP_00079__COM, PRS_SOMEIP_00370__COM,
///             PRS_SOMEIP_00089__COM, PRS_SOMEIP_00090__COM, PRS_SOMEIP_00091__COM, PRS_SOMEIP_00095__COM,
///             PRS_SOMEIP_00944__COM, PRS_SOMEIP_00099__COM, PRS_SOMEIP_00376__COM, PRS_SOMEIP_00377__COM,
///             PRS_SOMEIP_00705__COM, PRS_SOMEIP_00118__COM, PRS_SOMEIP_00129__COM, PRS_SOMEIP_00926,
///             PRS_SOMEIP_00948__COM, PRS_SOMEIP_00077__COM, PRS_SOMEIP_00101__COM, SC_COM_GEN_SERIALIZERS,
///             PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///             Testing that serialized event communication with UDP are working correctly with various types
///
///         .. doxygenpage:: BT_Serializer_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}

namespace fixture
{
class BT_Serializer : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        log_init();
        ara::Runtime::GetInstance(MQ_APP_NAME);

        controlSocket.reset(new sock_utils::ClientSock("192.168.111.11", 5200));
    }

public:
    template<typename Event, typename EventType>
    void setEventHandler(Event& e,
                         ara::com::SampleContainer<ara::com::SamplePtr<EventType const>>& samples,
                         pipc::utils::Semaphore& sem)
    {
        e.SetReceiveHandler([&]() {
            e.GetNewSamples([&](ara::com::SamplePtr<EventType const> sample) {
                samples.push_back(std::move(sample));
                sem.post();
            });
        });
    }
};
} // namespace fixture

using fixture::BT_Serializer;

/// @page BT_Serializer_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication in case that payload is primitive data type**
///
/// **Test Steps**
///     1. Scapy(Server) offers service that has payload of primitive data type.
///     2. App1 subscribes to its events and checks received events its payload.
///
/// **Expected Result:**
///     1. When App1 receives event from Scapy(Server), the payload is the same as expected data.
/// @endverbatim
/// @}
namespace primitivedata
{
TEST_F(BT_Serializer, EventClient_SerializationPrimitiveData)
{
    controlSocket->send_message(RequestType::OFFER_PRIMITIVE);

    INFO_PRINTF("app1: TestPrimitiveDataProxy - GetProxy");
    auto proxy = GetProxy<TestPrimitiveDataProxy>(primitiveInstance);
    ASSERT_TRUE(proxy);

    ara::com::SampleContainer<ara::com::SamplePtr<bool const>> boolSamples;
    ara::com::SampleContainer<ara::com::SamplePtr<int8_t const>> int8Samples;
    ara::com::SampleContainer<ara::com::SamplePtr<int16_t const>> int16Samples;
    ara::com::SampleContainer<ara::com::SamplePtr<int32_t const>> int32Samples;
    ara::com::SampleContainer<ara::com::SamplePtr<int64_t const>> int64Samples;
    ara::com::SampleContainer<ara::com::SamplePtr<uint8_t const>> uint8Samples;
    ara::com::SampleContainer<ara::com::SamplePtr<uint16_t const>> uint16Samples;
    ara::com::SampleContainer<ara::com::SamplePtr<uint32_t const>> uint32Samples;
    ara::com::SampleContainer<ara::com::SamplePtr<uint64_t const>> uint64Samples;
    ara::com::SampleContainer<ara::com::SamplePtr<float const>> floatSamples;
    ara::com::SampleContainer<ara::com::SamplePtr<double const>> doubleSamples;

    pipc::utils::Semaphore boolSem{0, false};
    pipc::utils::Semaphore int8Sem{0, false};
    pipc::utils::Semaphore int16Sem{0, false};
    pipc::utils::Semaphore int32Sem{0, false};
    pipc::utils::Semaphore int64Sem{0, false};
    pipc::utils::Semaphore uint8Sem{0, false};
    pipc::utils::Semaphore uint16Sem{0, false};
    pipc::utils::Semaphore uint32Sem{0, false};
    pipc::utils::Semaphore uint64Sem{0, false};
    pipc::utils::Semaphore floatSem{0, false};
    pipc::utils::Semaphore doubleSem{0, false};

    setEventHandler(proxy->testBool, boolSamples, boolSem);
    setEventHandler(proxy->testInt8, int8Samples, int8Sem);
    setEventHandler(proxy->testInt16, int16Samples, int16Sem);
    setEventHandler(proxy->testInt32, int32Samples, int32Sem);
    setEventHandler(proxy->testInt64, int64Samples, int64Sem);
    setEventHandler(proxy->testUint8, uint8Samples, uint8Sem);
    setEventHandler(proxy->testUint16, uint16Samples, uint16Sem);
    setEventHandler(proxy->testUint32, uint32Samples, uint32Sem);
    setEventHandler(proxy->testUint64, uint64Samples, uint64Sem);
    setEventHandler(proxy->testFloat, floatSamples, floatSem);
    setEventHandler(proxy->testDouble, doubleSamples, doubleSem);

    controlSocket->send_message(RequestType::PRIMITIVE_EVENT_SUBSCRIBE);

    // Subscribe
    proxy->testBool.Subscribe(10);
    proxy->testInt8.Subscribe(10);
    proxy->testInt16.Subscribe(10);
    proxy->testInt32.Subscribe(10);
    proxy->testInt64.Subscribe(10);
    proxy->testUint8.Subscribe(10);
    proxy->testUint16.Subscribe(10);
    proxy->testUint32.Subscribe(10);
    proxy->testUint64.Subscribe(10);
    proxy->testFloat.Subscribe(10);
    proxy->testDouble.Subscribe(10);

    // Wait for successful subscription
    INFO_PRINTF("app1: TestPrimitiveDataProxy - Wait for successful subscription");
    WaitForEventSubscription(proxy->testBool);
    WaitForEventSubscription(proxy->testInt8);
    WaitForEventSubscription(proxy->testInt16);
    WaitForEventSubscription(proxy->testInt32);
    WaitForEventSubscription(proxy->testInt64);
    WaitForEventSubscription(proxy->testUint8);
    WaitForEventSubscription(proxy->testUint16);
    WaitForEventSubscription(proxy->testUint32);
    WaitForEventSubscription(proxy->testUint64);
    WaitForEventSubscription(proxy->testFloat);
    WaitForEventSubscription(proxy->testDouble);

    controlSocket->send_message(RequestType::SEND_PRIMITIVE_EVENTS);

    // Wait and check receive data
    // testBool
    ASSERT_TRUE(boolSem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*boolSamples.front(), true);

    // testInt8
    ASSERT_TRUE(int8Sem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*int8Samples.front(), 0x12);

    // testInt16
    ASSERT_TRUE(int16Sem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*int16Samples.front(), 0x3456);

    // testInt32
    ASSERT_TRUE(int32Sem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*int32Samples.front(), 0x789ABCDE);

    // testInt64
    ASSERT_TRUE(int64Sem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*int64Samples.front(), 0x123456789ABCDEF1);

    // testUint8
    ASSERT_TRUE(uint8Sem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*uint8Samples.front(), 0x12);

    // testUint16
    ASSERT_TRUE(uint16Sem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*uint16Samples.front(), 0x3456);

    // testUint32
    ASSERT_TRUE(uint32Sem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*uint32Samples.front(), 0x789ABCDE);

    // testUint64
    ASSERT_TRUE(uint64Sem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*uint64Samples.front(), 0x123456789ABCDEF1);

    // testFloat
    ASSERT_TRUE(floatSem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*floatSamples.front(), 0x1);

    // testDouble
    ASSERT_TRUE(doubleSem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*doubleSamples.front(), 0x1);
}
} // namespace primitivedata
/// @page BT_Serializer_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication in case that payload is string data type**
///
/// **Test Steps**
///     1. Scapy(Server) offers service that has payload of string data type.
///     2. App1 subscribes to its events and checks received events its payload.
///
/// **Expected Result:**
///     1. When App1 receives event from Scapy(Server), the payload is the same as expected data.
/// @endverbatim
/// @}
namespace stringdata
{
TEST_F(BT_Serializer, EventClient_SerializationStringData)
{
    controlSocket->send_message(RequestType::OFFER_STRING);

    INFO_PRINTF("app1: TestStringDataProxy - GetProxy");
    auto proxy = GetProxy<TestStringDataProxy>(stringInstance);
    ASSERT_TRUE(proxy);

    ara::com::SampleContainer<ara::com::SamplePtr<string const>> stringSamples;
    pipc::utils::Semaphore stringSem{0, false};

    setEventHandler(proxy->testString, stringSamples, stringSem);

    controlSocket->send_message(RequestType::STRING_EVENT_SUBSCRIBE);

    // Subscribe
    proxy->testString.Subscribe(10);

    // Wait for successful subscription
    INFO_PRINTF("app1: TestStringDataProxy - Wait for successful subscription");
    WaitForEventSubscription(proxy->testString);

    controlSocket->send_message(RequestType::SEND_STRING_EVENT);

    // Wait and check receive data
    // testString
    ASSERT_TRUE(stringSem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*stringSamples.front(), "ABCD");
}
} // namespace stringdata

/// @page BT_Serializer_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication in case that payload is array data type**
///
/// **Test Steps**
///     1. Scapy(Server) offers service that has payload of array data type.
///     2. App1 subscribes to its events and checks received events its payload.
///
/// **Expected Result:**
///     1. When App1 receives event from Scapy(Server), the payload is the same as expected data.
/// @endverbatim
/// @}
namespace arraydata
{
TEST_F(BT_Serializer, EventClient_SerializationArrayData)
{
    controlSocket->send_message(RequestType::OFFER_ARRAY);

    INFO_PRINTF("app1: TestArrayDataProxy - GetProxy");
    auto proxy = GetProxy<TestArrayDataProxy>(arrayInstance);
    ASSERT_TRUE(proxy);

    ara::com::SampleContainer<ara::com::SamplePtr<U8Array const>> u8ArraySamples;
    ara::com::SampleContainer<ara::com::SamplePtr<U16Array const>> u16ArraySamples;
    ara::com::SampleContainer<ara::com::SamplePtr<U32Array const>> u32ArraySamples;
    ara::com::SampleContainer<ara::com::SamplePtr<MultiDimensionalU8Array const>> MultiDimensionalU8ArraySamples;

    pipc::utils::Semaphore u8ArraySem{0, false};
    pipc::utils::Semaphore u16ArraySem{0, false};
    pipc::utils::Semaphore u32ArraySem{0, false};
    pipc::utils::Semaphore MultiDimensionalU8rraySem{0, false};

    setEventHandler(proxy->testU8Array, u8ArraySamples, u8ArraySem);
    setEventHandler(proxy->testU16Array, u16ArraySamples, u16ArraySem);
    setEventHandler(proxy->testU32Array, u32ArraySamples, u32ArraySem);
    setEventHandler(proxy->testMultiDimensionalU8Array, MultiDimensionalU8ArraySamples, MultiDimensionalU8rraySem);

    controlSocket->send_message(RequestType::ARRAY_EVENT_SUBSCRIBE);

    // Subscribe
    proxy->testU8Array.Subscribe(10);
    proxy->testU16Array.Subscribe(10);
    proxy->testU32Array.Subscribe(10);
    proxy->testMultiDimensionalU8Array.Subscribe(10);

    // Wait for successful subscription
    INFO_PRINTF("app1: TestArrayDataProxy - Wait for successful subscription");
    WaitForEventSubscription(proxy->testU8Array);
    WaitForEventSubscription(proxy->testU16Array);
    WaitForEventSubscription(proxy->testU32Array);
    WaitForEventSubscription(proxy->testMultiDimensionalU8Array);

    controlSocket->send_message(RequestType::SEND_ARRAY_EVENTS);

    // Wait and check receive data
    // testU8Array
    U8Array expectedU8Array = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    ASSERT_TRUE(u8ArraySem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_TRUE(compareContainers(expectedU8Array, *u8ArraySamples.front()));

    // testU16Array
    U16Array expectedU16Array = {0x0000, 0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666, 0x7777, 0x8888, 0x9999};

    ASSERT_TRUE(u16ArraySem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_TRUE(compareContainers(expectedU16Array, *u16ArraySamples.front()));

    // testU32Array
    U32Array expectedU32Array = {0x00000000,
                                 0x11111111,
                                 0x22222222,
                                 0x33333333,
                                 0x44444444,
                                 0x55555555,
                                 0x66666666,
                                 0x77777777,
                                 0x88888888,
                                 0x99999999};

    ASSERT_TRUE(u32ArraySem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_TRUE(compareContainers(expectedU32Array, *u32ArraySamples.front()));

    // testMultiDimensionalU8Array
    MultiDimensionalU8Array expectedMultiDimensionalU8Array = {{{0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
                                                                {10, 11, 12, 13, 14, 15, 16, 17, 18, 19},
                                                                {20, 21, 22, 23, 24, 25, 26, 27, 28, 29},
                                                                {30, 31, 32, 33, 34, 35, 36, 37, 38, 39}}};

    ASSERT_TRUE(MultiDimensionalU8rraySem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_TRUE(compareContainers(expectedMultiDimensionalU8Array, *MultiDimensionalU8ArraySamples.front()));
}
} // namespace arraydata

/// @page BT_Serializer_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication in case that payload is vector data type**
///
/// **Test Steps**
///     1. Scapy(Server) offers service that has payload of vector data type.
///     2. App1 subscribes to its events and checks received events its payload.
///
/// **Expected Result:**
///     1. When App1 receives event from Scapy(Server), the payload is the same as expected data.
/// @endverbatim
/// @}
namespace vectordata
{
TEST_F(BT_Serializer, EventClient_SerializationVectorData)
{
    controlSocket->send_message(RequestType::OFFER_VECTOR);

    INFO_PRINTF("app1: TestVectorDataProxy - GetProxy");
    auto proxy = GetProxy<TestVectorDataProxy>(vectorInstance);
    ASSERT_TRUE(proxy);

    ara::com::SampleContainer<ara::com::SamplePtr<U16Vector const>> u16VectorSamples;
    pipc::utils::Semaphore u16VectorSem{0, false};

    setEventHandler(proxy->testU16Vector, u16VectorSamples, u16VectorSem);

    controlSocket->send_message(RequestType::VECTOR_EVENT_SUBSCRIBE);

    // Subscribe
    proxy->testU16Vector.Subscribe(10);

    // Wait for successful subscription
    INFO_PRINTF("app1: TestVectorDataProxy - Wait for successful subscription");
    WaitForEventSubscription(proxy->testU16Vector);

    controlSocket->send_message(RequestType::SEND_VECTOR_EVENT);

    // Wait and check receive data
    // testU16Vector
    U16Vector expectedVector = {0x1122, 0x3344, 0x5566};
    ASSERT_TRUE(u16VectorSem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_TRUE(compareContainers(expectedVector, *u16VectorSamples.front()));
}
} // namespace vectordata

/// @page BT_Serializer_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication in case that payload is struct data type**
///
/// **Test Steps**
///     1. Scapy(Server) offers service that has payload of struct data type.
///     2. App1 subscribes to its events and checks received events its payload.
///
/// **Expected Result:**
///     1. When App1 receives event from Scapy(Server), the payload is the same as expected data.
/// @endverbatim
/// @}
namespace structdata
{
TEST_F(BT_Serializer, EventClient_SerializationStructData)
{
    controlSocket->send_message(RequestType::OFFER_STRUCT);

    INFO_PRINTF("app1: TestStructDataProxy - GetProxy");
    auto proxy = GetProxy<TestStructDataProxy>(structInstance);
    ASSERT_TRUE(proxy);

    ara::com::SampleContainer<ara::com::SamplePtr<TestStruct const>> testStructSamples;
    pipc::utils::Semaphore testStructSem{0, false};

    setEventHandler(proxy->testStruct, testStructSamples, testStructSem);

    controlSocket->send_message(RequestType::STRUCT_EVENT_SUBSCRIBE);

    // Subscribe
    proxy->testStruct.Subscribe(10);

    // Wait for successful subscription
    INFO_PRINTF("app1: TestStructDataProxy - Wait for successful subscription");
    WaitForEventSubscription(proxy->testStruct);

    controlSocket->send_message(RequestType::SEND_STRUCT_EVENT);

    // Wait and check receive data
    // testStruct
    TestStruct expectedStruct;
    expectedStruct.DataStruct.DataInt8  = 0x12;
    expectedStruct.DataStruct.DataInt16 = 0x3456;
    expectedStruct.DataStruct.DataInt32 = 0x789ABCDE;
    expectedStruct.DataBool             = true;
    expectedStruct.DataInt8             = 0x12;
    expectedStruct.DataInt16            = 0x3456;
    expectedStruct.DataInt32            = 0x789ABCDE;
    expectedStruct.DataInt64            = 0x123456789ABCDEF1;
    expectedStruct.DataUint8            = 0x12;
    expectedStruct.DataUint16           = 0x3456;
    expectedStruct.DataUint32           = 0x789ABCDE;
    expectedStruct.DataUint64           = 0x123456789ABCDEF1;
    expectedStruct.DataFloat            = 0x1;
    expectedStruct.DataDouble           = 0x1;
    expectedStruct.DataString           = "ABCD";
    expectedStruct.DataEnum             = Directions::RIGHT;
    expectedStruct.DataArray            = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    expectedStruct.DataVector.resize(3);
    expectedStruct.DataVector.at(0) = 0x1122;
    expectedStruct.DataVector.at(1) = 0x3344;
    expectedStruct.DataVector.at(2) = 0x5566;
    expectedStruct.DataMap.insert(std::pair<uint16_t, uint16_t>(0x2233, 0x4455));
    expectedStruct.DataMap.insert(std::pair<uint16_t, uint16_t>(0x6677, 0x8899));
    expectedStruct.DataVariant = static_cast<uint16_t>(0x9988);

    ASSERT_TRUE(testStructSem.waitFor(std::chrono::milliseconds(100)));
    auto& sample = testStructSamples.front();

    EXPECT_EQ(expectedStruct.DataStruct.DataInt8, sample->DataStruct.DataInt8);
    EXPECT_EQ(expectedStruct.DataStruct.DataInt16, sample->DataStruct.DataInt16);
    EXPECT_EQ(expectedStruct.DataStruct.DataInt32, sample->DataStruct.DataInt32);
    EXPECT_EQ(expectedStruct.DataBool, sample->DataBool);
    EXPECT_EQ(expectedStruct.DataInt8, sample->DataInt8);
    EXPECT_EQ(expectedStruct.DataInt16, sample->DataInt16);
    EXPECT_EQ(expectedStruct.DataInt32, sample->DataInt32);
    EXPECT_EQ(expectedStruct.DataInt64, sample->DataInt64);
    EXPECT_EQ(expectedStruct.DataUint8, sample->DataUint8);
    EXPECT_EQ(expectedStruct.DataUint16, sample->DataUint16);
    EXPECT_EQ(expectedStruct.DataUint32, sample->DataUint32);
    EXPECT_EQ(expectedStruct.DataUint64, sample->DataUint64);
    EXPECT_EQ(expectedStruct.DataFloat, sample->DataFloat);
    EXPECT_EQ(expectedStruct.DataDouble, sample->DataDouble);
    EXPECT_EQ(expectedStruct.DataString.length(), sample->DataString.length());
    EXPECT_EQ(expectedStruct.DataString, sample->DataString);
    EXPECT_EQ(expectedStruct.DataEnum, sample->DataEnum);
    ASSERT_TRUE(compareContainers(expectedStruct.DataArray, sample->DataArray));
    ASSERT_TRUE(compareContainers(expectedStruct.DataVector, sample->DataVector));
    EXPECT_EQ(expectedStruct.DataMap, sample->DataMap);
    EXPECT_EQ(expectedStruct.DataVariant.index(), sample->DataVariant.index());
    size_t actualType = sample->DataVariant.index();
    if (actualType == 0)
    {
        EXPECT_EQ(*expectedStruct.DataVariant.template get<uint8_t>(), *sample->DataVariant.template get<uint8_t>());
    }
    else if (actualType == 1)
    {
        EXPECT_EQ(*expectedStruct.DataVariant.template get<uint16_t>(), *sample->DataVariant.template get<uint16_t>());
    }
    else if (actualType == 2)
    {
        EXPECT_EQ(*expectedStruct.DataVariant.template get<uint32_t>(), *sample->DataVariant.template get<uint32_t>());
    }
}
} // namespace structdata

/// @page BT_Serializer_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication in case that payload is enum data type**
///
/// **Test Steps**
///     1. Scapy(Server) offers service that has payload of enum data type.
///     2. App1 subscribes to its events and checks received events its payload.
///
/// **Expected Result:**
///     1. When App1 receives event from Scapy(Server), the payload is the same as expected data.
/// @endverbatim
/// @}
namespace enumdata
{
TEST_F(BT_Serializer, EventClient_SerializationEnumData)
{
    controlSocket->send_message(RequestType::OFFER_EMUN);

    INFO_PRINTF("app1: TestEnumDataProxy - GetProxy");
    auto proxy = GetProxy<TestEnumDataProxy>(enumInstance);

    ASSERT_TRUE(proxy);

    ara::com::SampleContainer<ara::com::SamplePtr<Directions const>> directionsSamples;
    pipc::utils::Semaphore directionsSem{0, false};

    setEventHandler(proxy->testEnum, directionsSamples, directionsSem);

    controlSocket->send_message(RequestType::ENUM_EVENT_SUBSCRIBE);

    // Subscribe
    proxy->testEnum.Subscribe(10);

    controlSocket->send_message(RequestType::SEND_ENUM_EVENT);

    // Wait for successful subscription
    INFO_PRINTF("app1: TestEnumDataProxy - Wait for successful subscription");
    WaitForEventSubscription(proxy->testEnum);

    // Wait and check receive data
    // testEnum
    ASSERT_TRUE(directionsSem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*directionsSamples.front(), Directions::RIGHT);
}
} // namespace enumdata

/// @page BT_Serializer_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication in case that payload is variant data type**
///
/// **Test Steps**
///     1. Scapy(Server) offers service that has payload of variant data type.
///     2. App1 subscribes to its events and checks received events its payload.
///
/// **Expected Result:**
///     1. When App1 receives event from Scapy(Server), the payload is the same as expected data.
/// @endverbatim
/// @}
namespace variantdata
{
TEST_F(BT_Serializer, EventClient_SerializationVariantData)
{
    controlSocket->send_message(RequestType::OFFER_VARIANT);

    INFO_PRINTF("app1: TestVariantDataProxy - GetProxy");
    auto proxy = GetProxy<TestVariantDataProxy>(variantInstance);
    ASSERT_TRUE(proxy);

    ara::com::SampleContainer<ara::com::SamplePtr<TestVariant const>> testVariantSamples;
    pipc::utils::Semaphore testVariantSem{0, false};

    setEventHandler(proxy->testVariant, testVariantSamples, testVariantSem);

    controlSocket->send_message(RequestType::VARIANT_EVENT_SUBSCRIBE);

    // Subscribe
    proxy->testVariant.Subscribe(10);

    // Wait for successful subscription
    INFO_PRINTF("app1: TestVariantDataProxy - Wait for successful subscription");
    WaitForEventSubscription(proxy->testVariant);

    controlSocket->send_message(RequestType::SEND_VARIANT_UINT_EVENT);

    // Wait and check receive data
    // testVariant(uint16)
    ASSERT_TRUE(testVariantSem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(*(*testVariantSamples.front()).get<uint16_t>(), 0x9988);

    testVariantSamples.clear();

    controlSocket->send_message(RequestType::SEND_VARIANT_STRING_EVENT);

    // testVariant(string)
    ASSERT_TRUE(testVariantSem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ((*testVariantSamples.front()).get<StringVector>()->front(), "ABCD");
}
} // namespace variantdata

} // namespace bt_serializer
} // namespace binarytests
} // namespace tests
