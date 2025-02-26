/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "Definitions.hpp"
#include "Payloads.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerImpl.hpp"
#include "ara/core/initialization.h"
#include "com/testing/bt/types/iapparray_proxy.h"
#include "com/testing/bt/types/iappcomplex_proxy.h"
#include "com/testing/bt/types/iappmap_proxy.h"
#include "com/testing/bt/types/iappsingle_proxy.h"
#include "com/testing/bt/types/iappstructenum_proxy.h"
#include "com/testing/bt/types/iappvariant_proxy.h"
#include "com/testing/bt/types/iappvector_proxy.h"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <chrono>

#define APP_NAME "/app1" // unique identifier

bool operator==(const DataStruct& ds1, const DataStruct& ds2)
{
    return ((ds1.DataBool == ds2.DataBool) && (ds1.DataUint32Array[0] == ds2.DataUint32Array[0])
            && (ds1.DataUint32Array[1] == ds2.DataUint32Array[1]) && (ds1.DataUint32Array[2] == ds2.DataUint32Array[2])
            && (ds1.Enum == ds2.Enum));
}
namespace tests
{
namespace binarytests
{
namespace bt_types
{
namespace
{
using namespace com::testing::bt::types::proxy;

/*
 * The testController proxy instance to control the tests.
 */
std::unique_ptr<TestControllerProxyImpl> testControllerProxy;

const std::chrono::seconds timeout{10};
} // namespace

/// @brief Binary tests for various data types communication.
/// @page BT_Types
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_TYPES
///     :id: TS_BT_TYPES
///     :status: accepted
///     :tests: SC_COM_GEN_SERIALIZERS, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_interface
///
///         **Test Scope**
///             Testing that event communication via SOME/IP is working with various types. Test is using adaptive to
///             adaptive machines.
///
///         **Test Design**
///             Test is using adaptive to adaptive machines communicating through SOME/IP and check that different
///             data types are successfully transferred
///
///         .. doxygenpage:: BT_Types_test_cases
///             :project: VRTE
/// @endverbatim
/// @}
namespace fixture
{
class BT_TYPES : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);
        testControllerProxy = GetProxy<TestControllerProxyImpl>(testControllerInstance, timeout);
        ASSERT_FALSE(testControllerProxy == nullptr);
    }

    static void TearDownTestSuite()
    {
        testControllerProxy.reset();
        ara::core::Deinitialize();
    }

    template<typename Event, typename EventType>
    void setEventHandler(Event& e, EventType& receivedSample)
    {
        e.SetReceiveHandler([&]() {
            e.GetNewSamples([&](ara::com::SamplePtr<EventType const> sample) {
                receivedSample = *sample;
                sem.post();
            });
        });
    }

    void waitForAmountOfPosts(uint8_t amount)
    {
        for (uint8_t i = 0U; i < amount; i++)
        {
            ASSERT_TRUE(sem.waitFor(1s));
        }
    }

    pipc::utils::Semaphore sem{0, false};
};
} // namespace fixture

using fixture::BT_TYPES;

/// @page BT_Types_test_cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication via SOME/IP with array types**
///
/// **Test Steps**
///     1. App2 offers AppArray service.
///     2. App1 subscribes to its events and checks received event payloads.
///
/// **Expected Result:**
///     1. When App1 receive event from app2, the payload is the same as expected data.
/// @endverbatim
/// @}
namespace arraytype
{
TEST_F(BT_TYPES, Event_ArrayTypes)
{
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{ServiceType::kArray});
    auto proxy = GetProxy<IAppArrayProxy>(arrayInstance);
    ASSERT_TRUE(proxy);

    DataInt8Array receivedArrayOfInt8;
    DataInt16Array receivedArrayOfInt16;
    DataInt32Array receivedArrayOfInt32;
    DataInt64Array receivedArrayOfInt64;
    DataUint8Array receivedArrayOfUint8;
    DataUint16Array receivedArrayOfUint16;
    DataUint32Array receivedArrayOfUint32;
    DataUint64Array receivedArrayOfUint64;
    DataFloatArray receivedArrayOfFloat;
    DataDoubleArray receivedArrayOfDouble;

    // Set event handlers
    setEventHandler(proxy->DataApp_Uint8Array, receivedArrayOfUint8);
    setEventHandler(proxy->DataApp_Uint16Array, receivedArrayOfUint16);
    setEventHandler(proxy->DataApp_Uint32Array, receivedArrayOfUint32);
    setEventHandler(proxy->DataApp_Uint64Array, receivedArrayOfUint64);
    setEventHandler(proxy->DataApp_Int8Array, receivedArrayOfInt8);
    setEventHandler(proxy->DataApp_Int16Array, receivedArrayOfInt16);
    setEventHandler(proxy->DataApp_Int32Array, receivedArrayOfInt32);
    setEventHandler(proxy->DataApp_Int64Array, receivedArrayOfInt64);
    setEventHandler(proxy->DataApp_FloatArray, receivedArrayOfFloat);
    setEventHandler(proxy->DataApp_DoubleArray, receivedArrayOfDouble);

    SubscribeEvents(proxy->DataApp_Uint8Array,
                    proxy->DataApp_Uint16Array,
                    proxy->DataApp_Uint32Array,
                    proxy->DataApp_Uint64Array,
                    proxy->DataApp_Int8Array,
                    proxy->DataApp_Int16Array,
                    proxy->DataApp_Int32Array,
                    proxy->DataApp_Int64Array,
                    proxy->DataApp_FloatArray,
                    proxy->DataApp_DoubleArray);

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendEvents{ServiceType::kArray});

    waitForAmountOfPosts(10);

    EXPECT_EQ(receivedArrayOfInt8.Data, payloadArrayOfInt8.Data);
    EXPECT_EQ(receivedArrayOfInt16.Data, payloadArrayOfInt16.Data);
    EXPECT_EQ(receivedArrayOfInt32.Data, payloadArrayOfInt32.Data);
    EXPECT_EQ(receivedArrayOfInt64.Data, payloadArrayOfInt64.Data);
    EXPECT_EQ(receivedArrayOfUint8.Data, payloadArrayOfUint8.Data);
    EXPECT_EQ(receivedArrayOfUint16.Data, payloadArrayOfUint16.Data);
    EXPECT_EQ(receivedArrayOfUint32.Data, payloadArrayOfUint32.Data);
    EXPECT_EQ(receivedArrayOfUint64.Data, payloadArrayOfUint64.Data);
    EXPECT_EQ(receivedArrayOfFloat.Data, payloadArrayOfFloat.Data);
    EXPECT_EQ(receivedArrayOfDouble.Data, payloadArrayOfDouble.Data);
}
} // namespace arraytype

/// @page BT_Types_test_cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication via SOME/IP with basic data types**
///
/// **Test Steps**
///     1. App2 offers AppSingle service.
///     2. App1 subscribes to its events and checks received event payloads.
///
/// **Expected Result:**
///     1. When App1 receives events from app2, the payload is the same as expected data.
/// @endverbatim
/// @}
namespace primitivetype
{
TEST_F(BT_TYPES, Event_SingleTypes)
{
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{ServiceType::kSingle});
    auto proxy = GetProxy<IAppSingleProxy>(singleInstance);
    ASSERT_TRUE(proxy);

    DataBoolSingle receivedBool;
    DataInt8Single receivedInt8;
    DataInt16Single receiveddInt16;
    DataInt32Single receivedInt32;
    DataInt64Single receivedInt64;
    DataUint8Single receivedUint8;
    DataUint16Single receivedUint16;
    DataUint32Single receivedUint32;
    DataUint64Single receivedUint64;
    DataFloatSingle receivedFloat;
    DataDoubleSingle receivedDouble;
    DataEmptyStruct receivedEmptyStruct;

    // Set event handlers
    setEventHandler(proxy->DataApp_BoolSingle, receivedBool);
    setEventHandler(proxy->DataApp_Uint8Single, receivedUint8);
    setEventHandler(proxy->DataApp_Uint16Single, receivedUint16);
    setEventHandler(proxy->DataApp_Uint32Single, receivedUint32);
    setEventHandler(proxy->DataApp_Uint64Single, receivedUint64);
    setEventHandler(proxy->DataApp_Int8Single, receivedInt8);
    setEventHandler(proxy->DataApp_Int16Single, receiveddInt16);
    setEventHandler(proxy->DataApp_Int32Single, receivedInt32);
    setEventHandler(proxy->DataApp_Int64Single, receivedInt64);
    setEventHandler(proxy->DataApp_FloatSingle, receivedFloat);
    setEventHandler(proxy->DataApp_DoubleSingle, receivedDouble);
    setEventHandler(proxy->DataApp_EmptyStruct, receivedEmptyStruct);

    SubscribeEvents(proxy->DataApp_BoolSingle,
                    proxy->DataApp_Uint8Single,
                    proxy->DataApp_Uint16Single,
                    proxy->DataApp_Uint32Single,
                    proxy->DataApp_Uint64Single,
                    proxy->DataApp_Int8Single,
                    proxy->DataApp_Int16Single,
                    proxy->DataApp_Int32Single,
                    proxy->DataApp_Int64Single,
                    proxy->DataApp_FloatSingle,
                    proxy->DataApp_DoubleSingle,
                    proxy->DataApp_EmptyStruct);

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendEvents{ServiceType::kSingle});

    waitForAmountOfPosts(12);

    EXPECT_EQ(receivedBool.Data, payloadBool.Data);
    EXPECT_EQ(receivedInt8.Data, payloadInt8.Data);
    EXPECT_EQ(receiveddInt16.Data, payloadInt16.Data);
    EXPECT_EQ(receivedInt32.Data, payloadInt32.Data);
    EXPECT_EQ(receivedInt64.Data, payloadInt64.Data);
    EXPECT_EQ(receivedUint8.Data, payloadUint8.Data);
    EXPECT_EQ(receivedUint16.Data, payloadUint16.Data);
    EXPECT_EQ(receivedUint32.Data, payloadUint32.Data);
    EXPECT_EQ(receivedUint64.Data, payloadUint64.Data);
    EXPECT_EQ(receivedFloat.Data, payloadFloat.Data);
    EXPECT_EQ(receivedDouble.Data, payloadDouble.Data);
    // for the empty struct we check only by the number of posts
}
} // namespace primitivetype

/// @page BT_Types_test_cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication via SOME/IP with struct and enum data types**
///
/// **Test Steps**
///     1. App2 offers AppStruct service.
///     2. App1 subscribes to its events and checks received event payloads.
///
/// **Expected Result:**
///     1. When App1 receives events from app2, the payload is the same as expected data.
/// @endverbatim
/// @}
namespace structenum
{
TEST_F(BT_TYPES, Event_StructEnumTypes)
{
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{ServiceType::kStructEnum});
    auto proxy = GetProxy<IAppStructEnumProxy>(structEnumInstance);
    ASSERT_TRUE(proxy);

    DataStruct receivedStruct;

    // Set event handlers
    setEventHandler(proxy->DataApp_Struct, receivedStruct);

    SubscribeEvents(proxy->DataApp_Struct);

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendEvents{ServiceType::kStructEnum});

    waitForAmountOfPosts(1);

    EXPECT_EQ(receivedStruct, payloadStruct);
}
} // namespace structenum

/// @page BT_Types_test_cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication via SOME/IP with vector types**
///
/// **Test Steps**
///     1. App2 offers AppVector service.
///     2. App1 subscribes to its events and checks received event payloads.
///
/// **Expected Result:**
///     1. When App1 receives events from app2, the payload is the same as expected data.
/// @endverbatim
/// @}
namespace vector
{
TEST_F(BT_TYPES, Event_VectorTypes)
{
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{ServiceType::kVector});
    auto proxy = GetProxy<IAppVectorProxy>(vectorInstance);
    ASSERT_TRUE(proxy);

    DataInt16Vector receivedVectorOfInts;
    DataString receivedVectorOfStrings;

    // Set event handlers
    setEventHandler(proxy->DataApp_Int16Vector, receivedVectorOfInts);
    setEventHandler(proxy->DataApp_String, receivedVectorOfStrings);

    SubscribeEvents(proxy->DataApp_Int16Vector, proxy->DataApp_String);

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendEvents{ServiceType::kVector});

    waitForAmountOfPosts(2);

    EXPECT_EQ(receivedVectorOfInts.Data, payloadVectorOfInts.Data);
    EXPECT_EQ(receivedVectorOfStrings.Data, payloadVectorOfStrings.Data);
}
} // namespace vector

/// @page BT_Types_test_cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication via SOME/IP with complex types**
///
/// **Test Steps**
///     1. App2 offers AppComplex service.
///     2. App1 subscribes to its events and checks received event payloads.
///
/// **Expected Result:**
///     1. When App1 receives events from app3, the payload is the same as expected data.
/// @endverbatim
/// @}
namespace complextype
{
TEST_F(BT_TYPES, Event_ComplexTypes)
{
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{ServiceType::kComplex});
    auto proxy = GetProxy<IAppComplexProxy>(complexInstance);
    ASSERT_TRUE(proxy);

    DataEnumVector receivedComplexEnumVector;
    DataStringVector receivedComplexStringVector;
    DataArrayU8Vector receivedComplexArrayU8Vector;
    DataArrayStringVector receivedComplexArrayStringVector;

    // Set event handlers
    setEventHandler(proxy->DataApp_ArrayU8Vector, receivedComplexArrayU8Vector);
    setEventHandler(proxy->DataApp_ArrayStringVector, receivedComplexArrayStringVector);
    setEventHandler(proxy->DataApp_EnumVector, receivedComplexEnumVector);
    setEventHandler(proxy->DataApp_StringVector, receivedComplexStringVector);

    SubscribeEvents(proxy->DataApp_ArrayU8Vector,
                    proxy->DataApp_ArrayStringVector,
                    proxy->DataApp_EnumVector,
                    proxy->DataApp_StringVector);

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendEvents{ServiceType::kComplex});

    waitForAmountOfPosts(4);

    EXPECT_EQ(receivedComplexEnumVector.Data, payloadComplexEnumVector.Data);
    EXPECT_EQ(receivedComplexStringVector.Data, payloadComplexStringVector.Data);
    EXPECT_EQ(receivedComplexArrayU8Vector.Data, payloadComplexArrayU8Vector.Data);
    EXPECT_EQ(receivedComplexArrayStringVector.Data, payloadComplexArrayStringVector.Data);
}
} // namespace complextype

/// @page BT_Types_test_cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication via SOME/IP with variant types**
///
/// **Test Steps**
///     1. App2 offers AppVariant service.
///     2. App1 subscribes to its events and checks received event payloads.
///
/// **Expected Result:**
///     1. When App1 receives events from app2, the payload is the same as expected data.
/// @endverbatim
/// @}
namespace variant
{
TEST_F(BT_TYPES, Event_VariantTypes)
{
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{ServiceType::kVariant});
    auto proxy = GetProxy<IAppVariantProxy>(variantInstance);
    ASSERT_TRUE(proxy);

    std::vector<DataVariant> receivedVariants;

    // Set event handlers
    proxy->DataApp_Variant.SetReceiveHandler([&]() {
        proxy->DataApp_Variant.GetNewSamples([&](ara::com::SamplePtr<DataVariant const> sample) {
            receivedVariants.push_back(*sample);
            sem.post();
        });
    });

    SubscribeEvents(proxy->DataApp_Variant);

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendEvents{ServiceType::kVariant});

    waitForAmountOfPosts(3);

    ASSERT_EQ(receivedVariants.size(), 3);

    for (uint8_t i = 0; i < 3; i++)
    {
        auto& receivedVariant = receivedVariants[i];
        if (receivedVariant.Data.index() == 0)
        {
            EXPECT_EQ(*(receivedVariant.Data.template get<uint8_t>()),
                      *(payloadVariantUint8.Data.template get<uint8_t>()));
        }
        else if (receivedVariant.Data.index() == 1)
        {
            EXPECT_EQ(*(receivedVariant.Data.template get<uint32_t>()),
                      *(payloadVariantUint32.Data.template get<uint32_t>()));
        }
        else
        {
            EXPECT_EQ(*(receivedVariant.Data.template get<StringVector>()),
                      *(payloadVariantStringVector.Data.template get<StringVector>()));
        }
    }
}
} // namespace variant
namespace map
{
/// @page BT_Types_test_cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event communication via SOME/IP with map types**
///
/// **Test Steps**
///     1. App2 offers AppMap service.
///     2. App1 subscribes to its events and checks received event payloads.
///
/// **Expected Result:**
///     1. When App1 receives events from app2, the payload is the same as expected data.
/// @endverbatim
/// @}
TEST_F(BT_TYPES, Event_MapTypes)
{
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{ServiceType::kMap});
    auto proxy = GetProxy<IAppMapProxy>(mapInstance);
    ASSERT_TRUE(proxy);

    StringMap receivedMapOfStrings;
    Uint8Map receivedMapOfInts;
    StructMap receivedMapOfStructs;

    // Set event handlers
    setEventHandler(proxy->DataApp_Uint8Map, receivedMapOfInts);
    setEventHandler(proxy->DataApp_StringMap, receivedMapOfStrings);
    setEventHandler(proxy->DataApp_StructMap, receivedMapOfStructs);

    SubscribeEvents(proxy->DataApp_Uint8Map, proxy->DataApp_StringMap, proxy->DataApp_StructMap);

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendEvents{ServiceType::kMap});

    waitForAmountOfPosts(3);

    EXPECT_EQ(receivedMapOfStrings, payloadMapOfStrings);
    EXPECT_EQ(receivedMapOfInts, payloadMapOfInts);
    EXPECT_EQ(receivedMapOfStructs, payloadMapOfStructs);
}
} // namespace map

} // namespace bt_types
} // namespace binarytests
} // namespace tests
