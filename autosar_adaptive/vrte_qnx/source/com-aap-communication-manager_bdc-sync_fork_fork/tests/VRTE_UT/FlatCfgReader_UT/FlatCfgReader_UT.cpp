//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// include stubs
#include "stubs/COMFlatBuffer/com_flatcfg_generated.h"
#include "stubs/flatcfg/flatcfg.h"
#include "stubs/flatcfg/flatcfg_error.h"

// include mocks
#include "mocks/flatcfg/Mock_flatcfg.h"

// Units under test
#define private public
#define protected public
// Class FlatCfgReader
#include "FlatCfgReader.cpp"
#undef protected
#undef private

#include "gtest/gtest.h"

using namespace ::testing;
using namespace ara::core;

flatcfg::testing::Mock_Flatcfg* flatcfg::FlatCfg::global_mockFlatcfg = nullptr;

namespace com
{
namespace someip
{
namespace testing
{
/// @defgroup FlatCfgReader_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: FlatcfgReader_UT
///     :id: TS_UT_FLATCFGREADER
///     :status: accepted
///     :tests: SC_COM_SIPGW_CONFIG_READER
///     :tags: test_req_based
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          FlatcfgReader class.
///
///      **Test Design**
///
///          Construct a new FlatCfgReader instance via the default constructor
///          and call the various member functions.
///
///     .. doxygengroup:: FlatCfgReader_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class FlatcfgReader_UT : public ::testing::Test
{
public:
    void SetUp() override
    {
        flatCfgReader = std::make_unique<FlatCfgReader>();
    }

    /** @brief Unit under test. */
    std::unique_ptr<FlatCfgReader> flatCfgReader;
    ServiceDefinition serviceDefinition{1, 1, 0, 1, true};
};

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that collectEvents() stores event definitions inside the
/// passed service definition**
///
/// **Test Steps**
///
///  1. Add two elements to a SomeipEventDeployment vector.
///  2. Call collectEvents() and pass the vector and a service definition
///     instance.
///
/// **Expected Result**
///
///  1. The service definition instance contains two event definitions with the
///     properties of the two added elements.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectEvents)
{
    // create a flatbuffer vector with 2 event deployments
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipEventDeployment>> vector1;
    flatbuffers::Offset<COMFlatBuffer::SomeipEventDeployment> element1;
    COMFlatBuffer::ServiceInterfaceEvent eventInterface1;
    flatbuffers::Offset<COMFlatBuffer::SomeipEventDeployment> element2;
    COMFlatBuffer::ServiceInterfaceEvent eventInterface2;
    vector1.push_back(std::move(element1));
    vector1.push_back(std::move(element2));

    EXPECT_CALL(*vector1[0].obj.get(), eventId()).WillOnce(Return(1));
    EXPECT_CALL(*vector1[0].obj.get(), signalBased()).WillOnce(Return(true));
    EXPECT_CALL(*vector1[0].obj.get(), serializationSize()).WillOnce(Return(32));
    EXPECT_CALL(*vector1[0].obj.get(), publisherSlots()).WillOnce(Return(31));
    EXPECT_CALL(*vector1[0].obj.get(), subscriberSlots()).WillOnce(Return(30));
    std::string contextKey1 = "/ara/com/event1";
    EXPECT_CALL(eventInterface1, ruleContextKey()).WillOnce(Return(&contextKey1));
    EXPECT_CALL(*vector1[0].obj.get(), event()).WillOnce(Return(&eventInterface1));
    EXPECT_CALL(*vector1[0].obj.get(), transportProtocol())
        .WillOnce(Return(COMFlatBuffer::TransportLayerProtocolEnum::Tcp));
    EXPECT_CALL(*vector1[0].obj.get(), maximumSegmentLength()).WillOnce(Return(1392));

    EXPECT_CALL(*vector1[1].obj.get(), eventId()).WillOnce(Return(2));
    EXPECT_CALL(*vector1[1].obj.get(), signalBased()).WillOnce(Return(false));
    EXPECT_CALL(*vector1[1].obj.get(), serializationSize()).WillOnce(Return(16));
    EXPECT_CALL(*vector1[1].obj.get(), publisherSlots()).WillOnce(Return(15));
    EXPECT_CALL(*vector1[1].obj.get(), subscriberSlots()).WillOnce(Return(14));
    std::string contextKey2 = "/ara/com/event2";
    EXPECT_CALL(eventInterface2, ruleContextKey()).WillOnce(Return(&contextKey2));
    EXPECT_CALL(*vector1[1].obj.get(), event()).WillOnce(Return(&eventInterface2));
    EXPECT_CALL(*vector1[1].obj.get(), transportProtocol())
        .WillOnce(Return(COMFlatBuffer::TransportLayerProtocolEnum::Udp));
    EXPECT_CALL(*vector1[1].obj.get(), maximumSegmentLength()).WillOnce(Return(1360));

    flatCfgReader->collectEvents(&vector1, serviceDefinition);

    // check if the event definitions obtained are as expected
    auto eventDefinitions = serviceDefinition.getEventDefinitions();
    ASSERT_EQ(eventDefinitions.size(), 2);

    auto event1def = eventDefinitions.at(0);
    EXPECT_EQ(event1def.eventInterface, contextKey1);
    EXPECT_EQ(event1def.eventId, 1);
    EXPECT_EQ(event1def.serializationSize, 32);
    EXPECT_EQ(event1def.publisherSlots, 31);
    EXPECT_EQ(event1def.subscriberSlots, 30);
    EXPECT_EQ(event1def.isSignalBased, true);
    EXPECT_EQ(event1def.transportProtocol, COMFlatBuffer::TransportLayerProtocolEnum::Tcp);
    EXPECT_EQ(event1def.maximumSegmentLength, 1392);

    auto event2def = eventDefinitions.at(1);
    EXPECT_EQ(event2def.eventInterface, contextKey2);
    EXPECT_EQ(event2def.eventId, 2);
    EXPECT_EQ(event2def.serializationSize, 16);
    EXPECT_EQ(event2def.publisherSlots, 15);
    EXPECT_EQ(event2def.subscriberSlots, 14);
    EXPECT_EQ(event2def.isSignalBased, false);
    EXPECT_EQ(event2def.transportProtocol, COMFlatBuffer::TransportLayerProtocolEnum::Udp);
    EXPECT_EQ(event2def.maximumSegmentLength, 1360);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that nullptr check in collectEvents() works correctly**
///
/// **Test Steps**
///
///  1. Create one SomeipEventDeployment with valid data and add it to the vector, along with two SomeipEventDeployments
///     that have invalid data (null pointer elements).
///  2. Call collectEvents() and pass the vector and a service definition instance.
///
/// **Expected Result**
///
///  1. collectEvents() returns without causing any undefined behavior.
///  2. The service definition instance contains one event definition collected from a valid SomeipEventDeployment.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectEvents_checkNullptr)
{
    // create a flatbuffer vector with 3 event deployments
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipEventDeployment>> vector1;
    flatbuffers::Offset<COMFlatBuffer::SomeipEventDeployment> invalidElement1;
    flatbuffers::Offset<COMFlatBuffer::SomeipEventDeployment> validElement;
    flatbuffers::Offset<COMFlatBuffer::SomeipEventDeployment> invalidElement2;
    vector1.push_back(std::move(invalidElement1));
    vector1.push_back(std::move(validElement));
    vector1.push_back(std::move(invalidElement2));

    COMFlatBuffer::ServiceInterfaceEvent eventInterface1;
    COMFlatBuffer::ServiceInterfaceEvent eventInterface2;

    // Invalid configuration 1
    EXPECT_CALL(*vector1[0].obj.get(), event()).WillOnce(Return(nullptr));

    // Valid configuration
    EXPECT_CALL(*vector1[1].obj.get(), event()).WillOnce(Return(&eventInterface1));
    std::string contextKey = "/ara/com/event2";
    EXPECT_CALL(eventInterface1, ruleContextKey()).WillOnce(Return(&contextKey));
    EXPECT_CALL(*vector1[1].obj.get(), eventId()).WillOnce(Return(2));
    EXPECT_CALL(*vector1[1].obj.get(), serializationSize()).WillOnce(Return(16));
    EXPECT_CALL(*vector1[1].obj.get(), publisherSlots()).WillOnce(Return(15));
    EXPECT_CALL(*vector1[1].obj.get(), subscriberSlots()).WillOnce(Return(14));
    EXPECT_CALL(*vector1[1].obj.get(), signalBased()).WillOnce(Return(false));
    EXPECT_CALL(*vector1[1].obj.get(), transportProtocol())
        .WillOnce(Return(COMFlatBuffer::TransportLayerProtocolEnum::Udp));
    EXPECT_CALL(*vector1[1].obj.get(), maximumSegmentLength()).WillOnce(Return(1360));

    // Invalid configuration 2
    EXPECT_CALL(*vector1[2].obj.get(), event()).WillOnce(Return(&eventInterface2));
    EXPECT_CALL(eventInterface2, ruleContextKey()).WillOnce(Return(nullptr));

    flatCfgReader->collectEvents(&vector1, serviceDefinition);

    auto eventDefinitions = serviceDefinition.getEventDefinitions();
    ASSERT_EQ(eventDefinitions.size(), 1);

    auto eventdef = eventDefinitions.at(0);
    EXPECT_EQ(eventdef.eventInterface, contextKey);
    EXPECT_EQ(eventdef.eventId, 2);
    EXPECT_EQ(eventdef.serializationSize, 16);
    EXPECT_EQ(eventdef.publisherSlots, 15);
    EXPECT_EQ(eventdef.subscriberSlots, 14);
    EXPECT_EQ(eventdef.isSignalBased, false);
    EXPECT_EQ(eventdef.transportProtocol, COMFlatBuffer::TransportLayerProtocolEnum::Udp);
    EXPECT_EQ(eventdef.maximumSegmentLength, 1360);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that collectFields() stores field definitions inside the
/// passed service definition**
///
/// **Test Steps**
///
///  1. Add two elements to a SomeipFieldDeployment vector.
///  2. Call collectFields() and pass the vector and a service definition
///     instance.
///
/// **Expected Result**
///
///  1. The service definition instance contains two field definitions with the
///     properties of the two added elements.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectFields)
{
    // create a flatbuffer vector with 2 field deployments
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipFieldDeployment>> vector1;
    flatbuffers::Offset<COMFlatBuffer::SomeipFieldDeployment> element1;
    flatbuffers::Offset<COMFlatBuffer::SomeipFieldDeployment> element2;
    vector1.push_back(std::move(element1));
    vector1.push_back(std::move(element2));

    std::string shortname1 = "field1";
    EXPECT_CALL(*vector1[0].obj.get(), shortName()).WillOnce(Return(&shortname1));
    EXPECT_CALL(*vector1[0].obj.get(), notifier_eventId()).WillOnce(Return(11));
    EXPECT_CALL(*vector1[0].obj.get(), set_methodId()).WillOnce(Return(12));
    EXPECT_CALL(*vector1[0].obj.get(), get_methodId()).WillOnce(Return(13));
    EXPECT_CALL(*vector1[0].obj.get(), serializationSize()).WillOnce(Return(32));
    EXPECT_CALL(*vector1[0].obj.get(), publisherSlots()).WillOnce(Return(31));
    EXPECT_CALL(*vector1[0].obj.get(), subscriberSlots()).WillOnce(Return(30));
    EXPECT_CALL(*vector1[0].obj.get(), maxSlots()).WillOnce(Return(19));
    COMFlatBuffer::ServiceInterfaceField field1;
    EXPECT_CALL(*vector1[0].obj.get(), field()).WillOnce(Return(&field1));
    EXPECT_CALL(field1, hasGetter()).WillOnce(Return(false));
    EXPECT_CALL(field1, hasSetter()).WillOnce(Return(false));
    EXPECT_CALL(field1, hasNotifier()).WillOnce(Return(false));

    std::string shortname2 = "field2";
    EXPECT_CALL(*vector1[1].obj.get(), shortName()).WillOnce(Return(&shortname2));
    EXPECT_CALL(*vector1[1].obj.get(), notifier_eventId()).WillOnce(Return(21));
    EXPECT_CALL(*vector1[1].obj.get(), set_methodId()).WillOnce(Return(22));
    EXPECT_CALL(*vector1[1].obj.get(), get_methodId()).WillOnce(Return(23));
    EXPECT_CALL(*vector1[1].obj.get(), serializationSize()).WillOnce(Return(32));
    EXPECT_CALL(*vector1[1].obj.get(), publisherSlots()).WillOnce(Return(31));
    EXPECT_CALL(*vector1[1].obj.get(), subscriberSlots()).WillOnce(Return(30));
    EXPECT_CALL(*vector1[1].obj.get(), maxSlots()).WillOnce(Return(19));
    COMFlatBuffer::ServiceInterfaceField field2;
    EXPECT_CALL(*vector1[1].obj.get(), field()).WillOnce(Return(&field2));
    EXPECT_CALL(field2, hasGetter()).WillOnce(Return(true));
    EXPECT_CALL(field2, hasSetter()).WillOnce(Return(true));
    EXPECT_CALL(field2, hasNotifier()).WillOnce(Return(true));

    flatCfgReader->collectFields(&vector1, serviceDefinition);
    auto fieldDefinitions = serviceDefinition.getFieldDefinitions();
    ASSERT_EQ(fieldDefinitions.size(), 2);

    // check if the field definitions obtained are as expected
    auto field1def = fieldDefinitions.at(0);
    EXPECT_EQ(field1def.fieldName, shortname1);
    EXPECT_EQ(field1def.fieldNotifierId, 11);
    EXPECT_EQ(field1def.fieldSetterId, 12);
    EXPECT_EQ(field1def.fieldGetterId, 13);
    EXPECT_EQ(field1def.serializationSize, 32);
    EXPECT_EQ(field1def.publisherSlots, 31);
    EXPECT_EQ(field1def.subscriberSlots, 30);
    EXPECT_EQ(field1def.maxSlots, 19);
    EXPECT_EQ(field1def.fieldHasNotifierGetterSetter, 0);

    auto field2def = fieldDefinitions.at(1);
    EXPECT_EQ(field2def.fieldName, shortname2);
    EXPECT_EQ(field2def.fieldNotifierId, 21);
    EXPECT_EQ(field2def.fieldSetterId, 22);
    EXPECT_EQ(field2def.fieldGetterId, 23);
    EXPECT_EQ(field2def.serializationSize, 32);
    EXPECT_EQ(field2def.publisherSlots, 31);
    EXPECT_EQ(field2def.subscriberSlots, 30);
    EXPECT_EQ(field2def.maxSlots, 19);
    EXPECT_TRUE(field2def.hasNotifier());
    EXPECT_TRUE(field2def.hasGetter());
    EXPECT_TRUE(field2def.hasSetter());
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that nullptr check in collectFields() works correctly**
///
/// **Test Steps**
///
///  1. Create one SomeipFieldDeployment with valid data and add it to the vector, along with two SomeipFieldDeployment
///     that have invalid data (null pointer elements).
///  2. Call collectFields() and pass the vector and a service definition instance.
///
/// **Expected Result**
///
///  1. collectFields() returns without causing any undefined behavior.
///  2. The service definition instance contains one field definition collected from a valid SomeipFieldDeployment.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectFields_checkNullptr)
{
    // create a flatbuffer vector with 3 field deployments
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipFieldDeployment>> vector1;
    flatbuffers::Offset<COMFlatBuffer::SomeipFieldDeployment> invalidElement1;
    flatbuffers::Offset<COMFlatBuffer::SomeipFieldDeployment> validElement;
    flatbuffers::Offset<COMFlatBuffer::SomeipFieldDeployment> invalidElement2;
    vector1.push_back(std::move(invalidElement1));
    vector1.push_back(std::move(validElement));
    vector1.push_back(std::move(invalidElement2));

    // Invalid configuration 1
    EXPECT_CALL(*vector1[0].obj.get(), shortName()).WillOnce(Return(nullptr));
    EXPECT_CALL(*vector1[0].obj.get(), notifier_eventId()).WillOnce(Return(21));
    EXPECT_CALL(*vector1[0].obj.get(), set_methodId()).WillOnce(Return(22));
    EXPECT_CALL(*vector1[0].obj.get(), get_methodId()).WillOnce(Return(23));
    EXPECT_CALL(*vector1[0].obj.get(), serializationSize()).WillOnce(Return(32));
    EXPECT_CALL(*vector1[0].obj.get(), publisherSlots()).WillOnce(Return(31));
    EXPECT_CALL(*vector1[0].obj.get(), subscriberSlots()).WillOnce(Return(30));
    EXPECT_CALL(*vector1[0].obj.get(), maxSlots()).WillOnce(Return(19));
    COMFlatBuffer::ServiceInterfaceField field1;
    EXPECT_CALL(*vector1[0].obj.get(), field()).WillOnce(Return(&field1));

    // Valid configuration
    std::string shortname2 = "field2";
    EXPECT_CALL(*vector1[1].obj.get(), shortName()).WillOnce(Return(&shortname2));
    EXPECT_CALL(*vector1[1].obj.get(), notifier_eventId()).WillOnce(Return(21));
    EXPECT_CALL(*vector1[1].obj.get(), set_methodId()).WillOnce(Return(22));
    EXPECT_CALL(*vector1[1].obj.get(), get_methodId()).WillOnce(Return(23));
    EXPECT_CALL(*vector1[1].obj.get(), serializationSize()).WillOnce(Return(32));
    EXPECT_CALL(*vector1[1].obj.get(), publisherSlots()).WillOnce(Return(31));
    EXPECT_CALL(*vector1[1].obj.get(), subscriberSlots()).WillOnce(Return(30));
    EXPECT_CALL(*vector1[1].obj.get(), maxSlots()).WillOnce(Return(19));
    COMFlatBuffer::ServiceInterfaceField field2;
    EXPECT_CALL(*vector1[1].obj.get(), field()).WillOnce(Return(&field2));
    EXPECT_CALL(field2, hasGetter()).WillOnce(Return(true));
    EXPECT_CALL(field2, hasSetter()).WillOnce(Return(true));
    EXPECT_CALL(field2, hasNotifier()).WillOnce(Return(true));

    // Invalid configuration 2
    std::string shortname3 = "field3";
    EXPECT_CALL(*vector1[2].obj.get(), shortName()).WillOnce(Return(&shortname3));
    EXPECT_CALL(*vector1[2].obj.get(), notifier_eventId()).WillOnce(Return(21));
    EXPECT_CALL(*vector1[2].obj.get(), set_methodId()).WillOnce(Return(22));
    EXPECT_CALL(*vector1[2].obj.get(), get_methodId()).WillOnce(Return(23));
    EXPECT_CALL(*vector1[2].obj.get(), serializationSize()).WillOnce(Return(32));
    EXPECT_CALL(*vector1[2].obj.get(), publisherSlots()).WillOnce(Return(31));
    EXPECT_CALL(*vector1[2].obj.get(), subscriberSlots()).WillOnce(Return(30));
    EXPECT_CALL(*vector1[2].obj.get(), maxSlots()).WillOnce(Return(19));
    EXPECT_CALL(*vector1[2].obj.get(), field()).WillOnce(Return(nullptr));

    flatCfgReader->collectFields(&vector1, serviceDefinition);
    auto fieldDefinitions = serviceDefinition.getFieldDefinitions();
    ASSERT_EQ(fieldDefinitions.size(), 1);

    auto fielddef = fieldDefinitions.at(0);
    EXPECT_EQ(fielddef.fieldName, shortname2);
    EXPECT_EQ(fielddef.fieldNotifierId, 21);
    EXPECT_EQ(fielddef.fieldSetterId, 22);
    EXPECT_EQ(fielddef.fieldGetterId, 23);
    EXPECT_EQ(fielddef.serializationSize, 32);
    EXPECT_EQ(fielddef.publisherSlots, 31);
    EXPECT_EQ(fielddef.subscriberSlots, 30);
    EXPECT_EQ(fielddef.maxSlots, 19);
    EXPECT_TRUE(fielddef.hasNotifier());
    EXPECT_TRUE(fielddef.hasGetter());
    EXPECT_TRUE(fielddef.hasSetter());
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that collectMethods() stores method definitions inside
/// the passed service definition**
///
/// **Test Steps**
///
///  1. Add two elements to a SomeipMethodDeployment vector.
///  2. Call collectMethods() and pass the vector and a service definition
///     instance.
///
/// **Expected Result**
///
///  1. The service definition instance contains two method definitions with the
///     properties of the two added elements.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectMethods)
{
    // create a flatbuffer vector with 2 method deployments
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipMethodDeployment>> vector1;
    flatbuffers::Offset<COMFlatBuffer::SomeipMethodDeployment> element1;
    flatbuffers::Offset<COMFlatBuffer::SomeipMethodDeployment> element2;
    vector1.push_back(std::move(element1));
    vector1.push_back(std::move(element2));

    EXPECT_CALL(*vector1[0].obj.get(), methodId()).WillOnce(Return(1));
    EXPECT_CALL(*vector1[0].obj.get(), isFireAndForget()).WillOnce(Return(true));
    EXPECT_CALL(*vector1[0].obj.get(), requestSerializationSize()).WillOnce(Return(32));
    EXPECT_CALL(*vector1[0].obj.get(), responseSerializationSize()).WillOnce(Return(0));
    EXPECT_CALL(*vector1[0].obj.get(), maxSlots()).WillOnce(Return(20));
    std::string shortname1 = "method1";
    EXPECT_CALL(*vector1[0].obj.get(), shortName()).WillOnce(Return(&shortname1));

    EXPECT_CALL(*vector1[1].obj.get(), methodId()).WillOnce(Return(2));
    EXPECT_CALL(*vector1[1].obj.get(), isFireAndForget()).WillOnce(Return(false));
    EXPECT_CALL(*vector1[1].obj.get(), requestSerializationSize()).WillOnce(Return(16));
    EXPECT_CALL(*vector1[1].obj.get(), responseSerializationSize()).WillOnce(Return(0));
    EXPECT_CALL(*vector1[1].obj.get(), maxSlots()).WillOnce(Return(20));
    std::string shortname2 = "method2";
    EXPECT_CALL(*vector1[1].obj.get(), shortName()).WillOnce(Return(&shortname2));

    flatCfgReader->collectMethods(&vector1, serviceDefinition);

    // check if the method definitions obtained are as expected
    auto methodDefinitions = serviceDefinition.getMethodDefinitions();
    ASSERT_EQ(methodDefinitions.size(), 2);

    auto method1def = methodDefinitions.at(0);
    EXPECT_EQ(method1def.methodName, shortname1);
    EXPECT_EQ(method1def.methodId, 1);
    EXPECT_EQ(method1def.requestSerializationSize, 32);
    EXPECT_EQ(method1def.responseSerializationSize, 0);
    EXPECT_EQ(method1def.isFireAndForget, true);
    EXPECT_EQ(method1def.maxSlots, 20);

    auto method2def = methodDefinitions.at(1);
    EXPECT_EQ(method2def.methodName, shortname2);
    EXPECT_EQ(method2def.methodId, 2);
    EXPECT_EQ(method2def.requestSerializationSize, 16);
    EXPECT_EQ(method2def.responseSerializationSize, 0);
    EXPECT_EQ(method2def.isFireAndForget, false);
    EXPECT_EQ(method2def.maxSlots, 20);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that nullptr check in collectMethods() works correctly**
///
/// **Test Steps**
///
///  1. Create one SomeipMethodDeployment with valid data and one with invalid data (null pointer element), and add them
///     to a vector.
///  2. Call collectMethods() and pass the vector and a service definition instance.
///
/// **Expected Result**
///
///  1. collectMethods() returns without causing any undefined behavior.
///  2. The service definition instance contains one method definition collected from a valid SomeipMethodDeployment.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectMethods_checkNullptr)
{
    // create a flatbuffer vector with 2 method deployments
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipMethodDeployment>> vector1;
    flatbuffers::Offset<COMFlatBuffer::SomeipMethodDeployment> invalidElement;
    flatbuffers::Offset<COMFlatBuffer::SomeipMethodDeployment> validElement;
    vector1.push_back(std::move(invalidElement));
    vector1.push_back(std::move(validElement));

    // Invalid configuration
    EXPECT_CALL(*vector1[0].obj.get(), shortName()).WillOnce(Return(nullptr));

    // Valid configuration
    std::string shortname = "method";
    EXPECT_CALL(*vector1[1].obj.get(), shortName()).WillOnce(Return(&shortname));
    EXPECT_CALL(*vector1[1].obj.get(), methodId()).WillOnce(Return(2));
    EXPECT_CALL(*vector1[1].obj.get(), requestSerializationSize()).WillOnce(Return(16));
    EXPECT_CALL(*vector1[1].obj.get(), responseSerializationSize()).WillOnce(Return(0));
    EXPECT_CALL(*vector1[1].obj.get(), isFireAndForget()).WillOnce(Return(false));
    EXPECT_CALL(*vector1[1].obj.get(), maxSlots()).WillOnce(Return(20));

    flatCfgReader->collectMethods(&vector1, serviceDefinition);

    auto methodDefinitions = serviceDefinition.getMethodDefinitions();
    ASSERT_EQ(methodDefinitions.size(), 1);

    auto methoddef = methodDefinitions.at(0);
    EXPECT_EQ(methoddef.methodName, shortname);
    EXPECT_EQ(methoddef.methodId, 2);
    EXPECT_EQ(methoddef.requestSerializationSize, 16);
    EXPECT_EQ(methoddef.responseSerializationSize, 0);
    EXPECT_EQ(methoddef.isFireAndForget, false);
    EXPECT_EQ(methoddef.maxSlots, 20);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that collectCryptoKeySlotMapping() removes duplicates and
/// stores the result in a map**
///
/// **Test Steps**
///
///  1. Add two elements with the same rule context key to a
///     ComSecOcToCryptoKeySlotMapping vector.
///  2. Call collectCryptoKeySlotMapping() and pass the vector and a map where
///     the output is stored.
///
/// **Expected Result**
///
///  1. The output map contains only a single key-value pair.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectCryptoKeySlotMapping)
{
    // create a flatbuffer vector with 2 ComSecOcToCryptoKeySlotMappings
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping>> vector1;
    flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping> element1;
    flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping> element2;
    vector1.push_back(std::move(element1));
    vector1.push_back(std::move(element2));

    std::map<std::string, ElementSecOcConfig> elementSecureComConfigs;
    std::string comSecocMappingContextKey1 = "/com/test/com_mapping_to_event_1";
    EXPECT_CALL(*vector1[0].obj.get(), ruleContextKey()).WillOnce(Return(&comSecocMappingContextKey1));
    COMFlatBuffer::ServiceInterfaceElementSecureComConfig elementSecureComConfig1;
    std::string elementSecureComConfigContextKey1 = "contextKey1";
    EXPECT_CALL(*vector1[0].obj.get(), serviceElementSecureComConfig()).WillOnce(Return(&elementSecureComConfig1));
    EXPECT_CALL(elementSecureComConfig1, ruleContextKey()).WillOnce(Return(&elementSecureComConfigContextKey1));

    // second element from the ComSecOcToCryptoKeySlotMappings vector contains the same ElementSecureComConfig like the
    // first one, should not be added in the elementSecureComConfigs map
    std::string comSecocMappingContextKey2 = "/com/test/com_mapping_to_event_2";
    EXPECT_CALL(*vector1[1].obj.get(), ruleContextKey()).WillOnce(Return(&comSecocMappingContextKey2));
    COMFlatBuffer::ServiceInterfaceElementSecureComConfig elementSecureComConfig2;
    EXPECT_CALL(*vector1[1].obj.get(), serviceElementSecureComConfig()).WillOnce(Return(&elementSecureComConfig2));
    EXPECT_CALL(elementSecureComConfig2, ruleContextKey()).WillOnce(Return(&elementSecureComConfigContextKey1));

    flatCfgReader->collectCryptoKeySlotMapping(&vector1, elementSecureComConfigs);
    EXPECT_EQ(elementSecureComConfigs.size(), 1);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that nullptr check in collectCryptoKeySlotMapping() works correctly**
///
/// **Test Steps**
///
///  1. Create one ComSecOcToCryptoKeySlotMapping with valid data and add it to the vector, along with four
///     ComSecOcToCryptoKeySlotMapping that have invalid data (null pointer elements).
///  2. Call collectCryptoKeySlotMapping() and pass the vector and a map where the output is stored.
///
/// **Expected Result**
///
///  1. collectCryptoKeySlotMapping() returns without causing any undefined behavior.
///  2. The output map contains a single key-value pair collected from a valid ComSecOcToCryptoKeySlotMapping.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectCryptoKeySlotMapping_checkNullptr)
{
    // create a flatbuffer vector with 5 ComSecOcToCryptoKeySlotMappings
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping>> vector1;
    flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping> invaildElement1;
    flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping> validElement;
    flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping> invaildElement2;
    flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping> invaildElement3;
    flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping> invaildElement4;
    vector1.push_back(std::move(invaildElement1));
    vector1.push_back(std::move(validElement));
    vector1.push_back(std::move(invaildElement2));
    vector1.push_back(std::move(invaildElement3));
    vector1.push_back(std::move(invaildElement4));

    std::map<std::string, ElementSecOcConfig> elementSecureComConfigs;

    // Invalid configuration 1
    std::string comSecocMappingContextKey = "/com/test/com_mapping_to_event";
    EXPECT_CALL(*vector1[0].obj.get(), serviceElementSecureComConfig()).WillOnce(Return(nullptr));
    EXPECT_CALL(*vector1[0].obj.get(), ruleContextKey()).WillOnce(Return(&comSecocMappingContextKey));

    // Valid configuration
    COMFlatBuffer::ServiceInterfaceElementSecureComConfig elementSecureComConfig1;
    std::string comSecocMappingContextKey1        = "/com/test/com_mapping_to_event_1";
    std::string elementSecureComConfigContextKey1 = "contextKey1";
    EXPECT_CALL(*vector1[1].obj.get(), serviceElementSecureComConfig()).WillOnce(Return(&elementSecureComConfig1));
    EXPECT_CALL(*vector1[1].obj.get(), ruleContextKey()).WillOnce(Return(&comSecocMappingContextKey1));
    EXPECT_CALL(elementSecureComConfig1, ruleContextKey()).WillOnce(Return(&elementSecureComConfigContextKey1));

    // Invalid configuration 2
    COMFlatBuffer::ServiceInterfaceElementSecureComConfig elementSecureComConfig2;
    EXPECT_CALL(*vector1[2].obj.get(), serviceElementSecureComConfig()).WillOnce(Return(&elementSecureComConfig2));
    EXPECT_CALL(*vector1[2].obj.get(), ruleContextKey()).WillOnce(Return(nullptr));

    // Invalid configuration 3
    COMFlatBuffer::ServiceInterfaceElementSecureComConfig elementSecureComConfig3;
    std::string comSecocMappingContextKey3;
    EXPECT_CALL(*vector1[3].obj.get(), serviceElementSecureComConfig()).WillOnce(Return(&elementSecureComConfig3));
    EXPECT_CALL(*vector1[3].obj.get(), ruleContextKey()).WillOnce(Return(&comSecocMappingContextKey3));

    // Invalid configuration 4
    COMFlatBuffer::ServiceInterfaceElementSecureComConfig elementSecureComConfig4;
    std::string comSecocMappingContextKey4 = "/com/test/com_mapping_to_event_4";
    EXPECT_CALL(*vector1[4].obj.get(), serviceElementSecureComConfig()).WillOnce(Return(&elementSecureComConfig4));
    EXPECT_CALL(*vector1[4].obj.get(), ruleContextKey()).WillOnce(Return(&comSecocMappingContextKey4));
    EXPECT_CALL(elementSecureComConfig4, ruleContextKey()).WillOnce(Return(nullptr));

    flatCfgReader->collectCryptoKeySlotMapping(&vector1, elementSecureComConfigs);
    EXPECT_EQ(elementSecureComConfigs.size(), 1);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that collectSecOCElementConfig() sets the SecOC
/// configuration of a matching event**
///
/// **Test Steps**
///
///  1. Create a ServiceInterfaceElementSecureComConfig.
///  2. Create a ElementSecOcConfig map with one entry that references the rule
///     context key of the created secure COM config.
///  3. Add an event definition to the service definition with the same id as
///     the one the secure COM config references to.
///  4. Call collectSecOCElementConfig() with the secure COM config, the SecOC
///     map and the service definition.
///
/// **Expected Result**
///
///  1. The event definition inside the service definition has a SecOC
///     configuration with the properties of the secure COM config.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectSecOCElementConfig)
{
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInterfaceElementSecureComConfig>>
        elementSecureComConfig;
    flatbuffers::Offset<COMFlatBuffer::ServiceInterfaceElementSecureComConfig> element1;
    elementSecureComConfig.push_back(std::move(element1));
    flatbuffers::Offset<COMFlatBuffer::ServiceInterfaceElementSecureComConfig> element2;
    elementSecureComConfig.push_back(std::move(element2));

    std::map<std::string, ElementSecOcConfig> elementSecureComConfigs;
    ElementSecOcConfig securedElement1;
    elementSecureComConfigs.emplace("contextKey1", securedElement1);
    ElementSecOcConfig securedElement2;
    elementSecureComConfigs.emplace("contextKey2", securedElement2);

    // add an event in service definition
    EventDefinition eventDefinition2;
    eventDefinition2.eventId = 2;
    serviceDefinition.eventDefinitions_.emplace_back(std::move(eventDefinition2));

    EventDefinition eventDefinition1;
    eventDefinition1.eventId = 1;
    serviceDefinition.eventDefinitions_.emplace_back(std::move(eventDefinition1));

    std::string element1_ruleContextKey = "contextKey1";
    COMFlatBuffer::SomeipEventDeployment element1_eventDeployment;
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), ruleContextKey()).WillOnce(Return(&element1_ruleContextKey));
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), event()).Times(2).WillRepeatedly(Return(&element1_eventDeployment));
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), freshnessValueId()).WillOnce(Return(123));
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), dataId()).WillOnce(Return(321));
    EXPECT_CALL(element1_eventDeployment, eventId()).WillOnce(Return(1));

    std::string element2_ruleContextKey = "contextKey2";
    EXPECT_CALL(*elementSecureComConfig[1].obj.get(), ruleContextKey()).WillOnce(Return(&element2_ruleContextKey));
    EXPECT_CALL(*elementSecureComConfig[1].obj.get(), event()).WillOnce(Return(nullptr));

    flatCfgReader->collectSecOCElementConfig(&elementSecureComConfig, serviceDefinition, elementSecureComConfigs);

    // check if secOcConfig was set correctly in event
    EXPECT_EQ(serviceDefinition.eventDefinitions_[1].secOcConfig.dataID, 321);
    EXPECT_EQ(serviceDefinition.eventDefinitions_[1].secOcConfig.freshnessValueId, 123);
    EXPECT_EQ(serviceDefinition.eventDefinitions_[1].secOcConfig.secOCState,
              static_cast<uint8_t>(SecOCState::kElementSecOCSet));
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that nullptr check in collectSecOCElementConfig() works correctly**
///
/// **Test Steps**
///
///  1. Create one ServiceInterfaceElementSecureComConfig with valid data and one with invalid data (null pointer element),
///     and add them to a vector.
///  2. Create a ElementSecOcConfig map with one entry that references the rule context key of the created secure COM config.
///  3. Add an event definition to the service definition with the same id as the one the secure COM config references to.
///  4. Call collectSecOCElementConfig() with the secure COM config, the SecOC map and the service definition.
///
/// **Expected Result**
///
///  1. collectSecOCElementConfig() returns without causing any undefined behavior.
///  2. The event definition inside the service definition has one SecOC configuration with the properties collected from
///     a valid ServiceInterfaceElementSecureComConfig.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectSecOCElementConfig_checkNullptr)
{
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInterfaceElementSecureComConfig>>
        elementSecureComConfig;
    flatbuffers::Offset<COMFlatBuffer::ServiceInterfaceElementSecureComConfig> validElement;
    flatbuffers::Offset<COMFlatBuffer::ServiceInterfaceElementSecureComConfig> invalidElement;
    elementSecureComConfig.push_back(std::move(validElement));
    elementSecureComConfig.push_back(std::move(invalidElement));

    std::map<std::string, ElementSecOcConfig> elementSecureComConfigs;
    ElementSecOcConfig securedElement;
    elementSecureComConfigs.emplace("contextKey", securedElement);

    // add an event in service definition
    EventDefinition eventDefinition1;
    eventDefinition1.eventId = 1;
    serviceDefinition.eventDefinitions_.emplace_back(std::move(eventDefinition1));

    // Valid configuration
    std::string contextKey = "contextKey";
    COMFlatBuffer::SomeipEventDeployment eventDeployment;
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), ruleContextKey()).WillOnce(Return(&contextKey));
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), event()).Times(2).WillRepeatedly(Return(&eventDeployment));
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), freshnessValueId()).WillOnce(Return(123));
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), dataId()).WillOnce(Return(321));
    EXPECT_CALL(eventDeployment, eventId()).WillOnce(Return(1));

    // Invalid configuration
    EXPECT_CALL(*elementSecureComConfig[1].obj.get(), ruleContextKey()).WillOnce(Return(nullptr));

    flatCfgReader->collectSecOCElementConfig(&elementSecureComConfig, serviceDefinition, elementSecureComConfigs);

    EXPECT_EQ(serviceDefinition.eventDefinitions_[0].secOcConfig.dataID, 321);
    EXPECT_EQ(serviceDefinition.eventDefinitions_[0].secOcConfig.freshnessValueId, 123);
    EXPECT_EQ(serviceDefinition.eventDefinitions_[0].secOcConfig.secOCState,
              static_cast<uint8_t>(SecOCState::kElementSecOCSet));
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if collectSecOCElementConfig on SecOCElementConfig has no ComSecOcToCryptoKeySlotMapping**
///
/// **Test Steps:**
///
///  1. Add ServiceInterfaceElementSecureComConfig.
///  2. Create empty ElementSecOcConfigs.
///  3. Call collectSecOCElementConfig.
///
/// **Expected Result:**
///
///  1. Mock is called except for event().
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectSecOCElementConfig_noConfig)
{
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInterfaceElementSecureComConfig>>
        elementSecureComConfig;
    flatbuffers::Offset<COMFlatBuffer::ServiceInterfaceElementSecureComConfig> element1;
    elementSecureComConfig.push_back(std::move(element1));

    std::map<std::string, ElementSecOcConfig> elementSecureComConfigs;

    std::string element1_ruleContextKey = "";
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), ruleContextKey()).WillOnce(Return(&element1_ruleContextKey));
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), event()).Times(0);

    flatCfgReader->collectSecOCElementConfig(&elementSecureComConfig, serviceDefinition, elementSecureComConfigs);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if collectSecOcSecureComProps on no serviceToIndex mapping**
///
/// **Test Steps:**
///
///  1. Add SomeipServiceInstanceToMachineMapping.
///  2. Create empty SecOcSecureComProps.
///  3. Create empty ServiceInstanceRef.
///  4. Create empty serviceToIndex mapping.
///  5. Call collectSecOcSecureComProps.
///
/// **Expected Result:**
///
///  1. Mock is called and serviceToIndex is not found.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectSecOcSecureComProps_noIndex)
{
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstanceToMachineMapping>> instanceMappings;
    flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstanceToMachineMapping> instanceMapping1;
    instanceMappings.push_back(std::move(instanceMapping1));

    COMFlatBuffer::SecOcSecureComProps secureProps1;
    std::string authAlgorithm1 = "algorithm1";

    EXPECT_CALL(secureProps1, authAlgorithm()).WillOnce(Return(&authAlgorithm1));
    EXPECT_CALL(secureProps1, authInfoTxLength()).WillOnce(Return(32));
    EXPECT_CALL(secureProps1, freshnessValueLength()).WillOnce(Return(32));
    EXPECT_CALL(secureProps1, freshnessValueTxLength()).WillOnce(Return(32));
    EXPECT_CALL(secureProps1, authenticationBuildAttempts()).WillOnce(Return(2));
    EXPECT_CALL(secureProps1, authenticationRetries()).WillOnce(Return(3));

    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInstanceRef>> servicesInstanceRef;
    flatbuffers::Offset<COMFlatBuffer::ServiceInstanceRef> serviceRef1;
    servicesInstanceRef.push_back(std::move(serviceRef1));
    std::string ruleContextKey1 = "ruleContextKey1";
    COMFlatBuffer::SomeipServiceInstance service1;
    EXPECT_CALL(service1, ruleContextKey()).WillOnce(Return(&ruleContextKey1));
    EXPECT_CALL(*servicesInstanceRef[0].obj.get(), serviceInstance()).WillOnce(Return(&service1));

    std::map<std::string, size_t> serviceToIndex;
    flatCfgReader->collectSecOcSecureComProps(&secureProps1,
                                              &servicesInstanceRef,
                                              serviceToIndex,
                                              COMFlatBuffer::TransportLayerProtocolEnum::Tcp);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that nullptr check in collectSecOcSecureComProps() works correctly**
///
/// **Test Steps**
///
///  1. Create one ServiceInstanceRef with valid data and add it to the vector, along with two ServiceInstanceRefs that
///     have invalid data (null pointer elements).
///  2. Call collectSecOcSecureComProps() with the created vector, secure COM config, and index map.
///
/// **Expected Result**
///
///  1. collectSecOcSecureComProps() returns without causing any undefined behavior.
///  2. The event definition inside the service definition has one SecOC configuration with the properties collected
///     from a valid ServiceInstanceRef.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectSecOcSecureComProps_checkNullptr)
{
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInstanceRef>> servicesInstanceRef;
    flatbuffers::Offset<COMFlatBuffer::ServiceInstanceRef> invalidServiceRef1;
    flatbuffers::Offset<COMFlatBuffer::ServiceInstanceRef> validServiceRef;
    flatbuffers::Offset<COMFlatBuffer::ServiceInstanceRef> invalidServiceRef2;
    servicesInstanceRef.push_back(std::move(invalidServiceRef1));
    servicesInstanceRef.push_back(std::move(validServiceRef));
    servicesInstanceRef.push_back(std::move(invalidServiceRef2));

    COMFlatBuffer::SecOcSecureComProps secureProps;
    std::string authAlgorithm = "algorithm";

    // set expected calls for secured com props
    EXPECT_CALL(secureProps, authAlgorithm()).WillOnce(Return(&authAlgorithm));
    EXPECT_CALL(secureProps, authInfoTxLength()).WillOnce(Return(32));
    EXPECT_CALL(secureProps, freshnessValueLength()).WillOnce(Return(32));
    EXPECT_CALL(secureProps, freshnessValueTxLength()).WillOnce(Return(32));
    EXPECT_CALL(secureProps, authenticationBuildAttempts()).WillOnce(Return(2));
    EXPECT_CALL(secureProps, authenticationRetries()).WillOnce(Return(3));

    // Invalid configuration 1
    EXPECT_CALL(*servicesInstanceRef[0].obj.get(), serviceInstance()).WillOnce(Return(nullptr));

    // Valid configuration
    COMFlatBuffer::SomeipServiceInstance service;
    std::string contextKey = "contextKey";
    EXPECT_CALL(*servicesInstanceRef[1].obj.get(), serviceInstance()).WillOnce(Return(&service));
    EXPECT_CALL(service, ruleContextKey()).WillOnce(Return(&contextKey));

    // Invalid configuration 2
    COMFlatBuffer::SomeipServiceInstance service2;
    EXPECT_CALL(*servicesInstanceRef[2].obj.get(), serviceInstance()).WillOnce(Return(&service2));
    EXPECT_CALL(service2, ruleContextKey()).WillOnce(Return(nullptr));

    std::map<std::string, size_t> serviceToIndex;
    ServiceDefinition serviceDefinition(1, 1, 0, 1, true);
    serviceDefinition.getEventDefinitions().push_back({"event1",
                                                       3,
                                                       10240,
                                                       20,
                                                       20,
                                                       true,
                                                       COMFlatBuffer::TransportLayerProtocolEnum::Tcp,
                                                       1392,
                                                       {ara::core::InstanceSpecifier{ara::core::StringView{"unusued"}},
                                                        "",
                                                        0,
                                                        0,
                                                        0,
                                                        0,
                                                        0,
                                                        0,
                                                        0,
                                                        static_cast<uint8_t>(SecOCState::kCryptoKeySlotSet)}});
    flatCfgReader->serviceDefinitions_.emplace_back(std::move(serviceDefinition));
    serviceToIndex[contextKey] = 0;

    flatCfgReader->collectSecOcSecureComProps(&secureProps,
                                              &servicesInstanceRef,
                                              serviceToIndex,
                                              COMFlatBuffer::TransportLayerProtocolEnum::Tcp);

    auto resultedServiceDefinition = flatCfgReader->getServiceInstances();

    EXPECT_EQ(resultedServiceDefinition[0].eventDefinitions_[0].secOcConfig.authInfoTxLength, 32);
    EXPECT_EQ(resultedServiceDefinition[0].eventDefinitions_[0].secOcConfig.freshnessValueLength, 32);
    EXPECT_EQ(resultedServiceDefinition[0].eventDefinitions_[0].secOcConfig.freshnessValueTxLength, 32);
    EXPECT_EQ(resultedServiceDefinition[0].eventDefinitions_[0].secOcConfig.authAlgorithm, authAlgorithm);
    EXPECT_EQ(resultedServiceDefinition[0].eventDefinitions_[0].secOcConfig.authenticationBuildAttempts, 2);
    EXPECT_EQ(resultedServiceDefinition[0].eventDefinitions_[0].secOcConfig.verificationBuildAttempts, 3);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that collectSecOCInstanceConfig() applies the passed
/// mappings correctly**
///
/// **Test Steps**
///
///  1. Create two SomeipServiceInstanceToMachineMappings and add them to a
///     vector and a service to index map.
///  2. Call collectSecOCInstanceConfig with the created vector and service to
///     index map.
///
/// **Expected Result**
///
///  1. Two service definitions were created with the properties defined inside
///     the passed mappings.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectSecOCInstanceConfig)
{
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstanceToMachineMapping>> instanceMappings;
    flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstanceToMachineMapping> instanceMapping1;
    flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstanceToMachineMapping> instanceMapping2;
    instanceMappings.push_back(std::move(instanceMapping1));
    instanceMappings.push_back(std::move(instanceMapping2));

    // create 2 instances, add them in service definition and in serviceToIndex
    std::map<std::string, size_t> serviceToIndex;
    std::string ruleContextKey1 = "ruleContextKey1";
    ServiceDefinition serviceDefinition1(1, 1, 0, 1, true);
    serviceDefinition1.getEventDefinitions().push_back({"event1",
                                                        3,
                                                        10240,
                                                        20,
                                                        20,
                                                        true,
                                                        COMFlatBuffer::TransportLayerProtocolEnum::Tcp,
                                                        1392,
                                                        {ara::core::InstanceSpecifier{ara::core::StringView{"unusued"}},
                                                         "",
                                                         0,
                                                         0,
                                                         0,
                                                         0,
                                                         0,
                                                         0,
                                                         0,
                                                         static_cast<uint8_t>(SecOCState::kCryptoKeySlotSet)}});
    flatCfgReader->serviceDefinitions_.emplace_back(std::move(serviceDefinition1));
    serviceToIndex[ruleContextKey1] = 0;

    std::string ruleContextKey2 = "ruleContextKey2";
    ServiceDefinition serviceDefinition2(2, 1, 0, 2, false);
    serviceDefinition2.getEventDefinitions().push_back({"event1",
                                                        3,
                                                        10240,
                                                        20,
                                                        20,
                                                        true,
                                                        COMFlatBuffer::TransportLayerProtocolEnum::Udp,
                                                        1392,
                                                        {ara::core::InstanceSpecifier{ara::core::StringView{"unusued"}},
                                                         "",
                                                         0,
                                                         0,
                                                         0,
                                                         0,
                                                         0,
                                                         0,
                                                         0,
                                                         static_cast<uint8_t>(SecOCState::kCryptoKeySlotSet)}});
    flatCfgReader->serviceDefinitions_.emplace_back(std::move(serviceDefinition2));
    serviceToIndex[ruleContextKey2] = 1;

    // set expected calls for secured com props
    COMFlatBuffer::SecOcSecureComProps secureProps1;
    std::string authAlgorithm1 = "algorithm1";
    EXPECT_CALL(*instanceMappings[0].obj.get(), secureTcp()).WillOnce(Return(&secureProps1));
    EXPECT_CALL(*instanceMappings[0].obj.get(), secureUdp()).WillOnce(Return(nullptr));
    EXPECT_CALL(secureProps1, authAlgorithm()).WillRepeatedly(Return(&authAlgorithm1));
    EXPECT_CALL(secureProps1, authInfoTxLength()).WillRepeatedly(Return(32));
    EXPECT_CALL(secureProps1, freshnessValueLength()).WillRepeatedly(Return(32));
    EXPECT_CALL(secureProps1, freshnessValueTxLength()).WillRepeatedly(Return(32));
    EXPECT_CALL(secureProps1, authenticationBuildAttempts()).WillRepeatedly(Return(2));
    EXPECT_CALL(secureProps1, authenticationRetries()).WillRepeatedly(Return(3));

    COMFlatBuffer::SecOcSecureComProps secureProps2;
    std::string authAlgorithm2 = "algorithm2";
    EXPECT_CALL(*instanceMappings[1].obj.get(), secureTcp()).WillOnce(Return(nullptr));
    EXPECT_CALL(*instanceMappings[1].obj.get(), secureUdp()).WillOnce(Return(&secureProps2));
    EXPECT_CALL(secureProps2, authAlgorithm()).WillRepeatedly(Return(&authAlgorithm2));
    EXPECT_CALL(secureProps2, authInfoTxLength()).WillRepeatedly(Return(16));
    EXPECT_CALL(secureProps2, freshnessValueLength()).WillRepeatedly(Return(16));
    EXPECT_CALL(secureProps2, freshnessValueTxLength()).WillRepeatedly(Return(16));
    EXPECT_CALL(secureProps2, authenticationBuildAttempts()).WillRepeatedly(Return(4));
    EXPECT_CALL(secureProps2, authenticationRetries()).WillRepeatedly(Return(5));

    // ServiceInstances
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInstanceRef>> servicesInstanceRef;
    flatbuffers::Offset<COMFlatBuffer::ServiceInstanceRef> serviceRef1;
    flatbuffers::Offset<COMFlatBuffer::ServiceInstanceRef> serviceRef2;
    servicesInstanceRef.push_back(std::move(serviceRef1));
    servicesInstanceRef.push_back(std::move(serviceRef2));
    COMFlatBuffer::SomeipServiceInstance service1;
    COMFlatBuffer::SomeipServiceInstance service2;
    EXPECT_CALL(service1, ruleContextKey()).WillRepeatedly(Return(&ruleContextKey1));
    EXPECT_CALL(service2, ruleContextKey()).WillRepeatedly(Return(&ruleContextKey2));
    EXPECT_CALL(*servicesInstanceRef[0].obj.get(), serviceInstance()).WillRepeatedly(Return(&service1));
    EXPECT_CALL(*servicesInstanceRef[1].obj.get(), serviceInstance()).WillRepeatedly(Return(&service2));

    EXPECT_CALL(*instanceMappings[0].obj.get(), serviceInstances()).WillRepeatedly(Return(&servicesInstanceRef));
    EXPECT_CALL(*instanceMappings[1].obj.get(), serviceInstances()).WillRepeatedly(Return(&servicesInstanceRef));

    flatCfgReader->collectSecOCInstanceConfig(&instanceMappings, serviceToIndex);

    auto resultedServiceDefinition = flatCfgReader->getServiceInstances();
    auto& eventSecOC0              = resultedServiceDefinition[0].eventDefinitions_[0].secOcConfig;
    auto& eventSecOC1              = resultedServiceDefinition[1].eventDefinitions_[0].secOcConfig;
    EXPECT_EQ(eventSecOC0.authInfoTxLength, 32);
    EXPECT_EQ(eventSecOC0.freshnessValueLength, 32);
    EXPECT_EQ(eventSecOC0.freshnessValueTxLength, 32);
    EXPECT_EQ(eventSecOC0.authAlgorithm, authAlgorithm1);
    EXPECT_EQ(eventSecOC0.authenticationBuildAttempts, 2);
    EXPECT_EQ(eventSecOC0.verificationBuildAttempts, 3);

    EXPECT_EQ(eventSecOC1.authInfoTxLength, 16);
    EXPECT_EQ(eventSecOC1.freshnessValueLength, 16);
    EXPECT_EQ(eventSecOC1.freshnessValueTxLength, 16);
    EXPECT_EQ(eventSecOC1.authAlgorithm, authAlgorithm2);
    EXPECT_EQ(eventSecOC1.authenticationBuildAttempts, 4);
    EXPECT_EQ(eventSecOC1.verificationBuildAttempts, 5);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that prepareServiceInstances() handles the case where the
/// cluster list could not be retrieved**
///
/// **Test Steps**
///
///  1. Mock getSwClusterList() of the global FlatCfg to return an unknown
///     error.
///  2. Call prepareServiceInstances().
///
/// **Expected Result**
///
///  1. The call of prepareServiceInstances() returned false.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, prepareServiceInstances_getSwClusterListError)
{
    flatcfg::testing::Mock_Flatcfg mockFlatCfg;
    ::flatcfg::FlatCfg::global_mockFlatcfg = &mockFlatCfg;

    EXPECT_CALL(mockFlatCfg, getSwClusterList)
        .WillOnce(Return(Result<Vector<String>>::FromError(flatcfg::FlatCfgErrorCode::kUnknown)));
    EXPECT_EQ(flatCfgReader->prepareServiceInstances(), false);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that prepareServiceInstances() handles empty cluster
/// lists**
///
/// **Test Steps**
///
///  1. Mock getSwClusterList() of the global FlatCfg to return an empty list.
///  2. Call prepareServiceInstances().
///
/// **Expected Result**
///
///  1. The call of prepareServiceInstances() returned false.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, prepareServiceInstances_clusterListEmpty)
{
    flatcfg::testing::Mock_Flatcfg mockFlatCfg;
    ::flatcfg::FlatCfg::global_mockFlatcfg = &mockFlatCfg;

    EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue({})));
    EXPECT_EQ(flatCfgReader->prepareServiceInstances(), false);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that prepareServiceInstances() handles flat config load
/// errors**
///
/// **Test Steps**
///
///  1. Mock getSwClusterList() of the global FlatCfg to return a list with one
///     entry.
///  2. Mock load() of the global FlatCfg to return an error.
///  3. Call prepareServiceInstances().
///
/// **Expected Result**
///
///  1. The call of prepareServiceInstances() returned false.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, prepareServiceInstances_loadingError)
{
    flatcfg::testing::Mock_Flatcfg mockFlatCfg;
    ::flatcfg::FlatCfg::global_mockFlatcfg = &mockFlatCfg;

    Vector<String> fileList;
    fileList.push_back("swCluster1");
    EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(fileList)));
    EXPECT_CALL(mockFlatCfg, load)
        .WillOnce(Return(Result<std::shared_ptr<void>>::FromError(flatcfg::FlatCfgErrorCode::kUnknown)));
    EXPECT_EQ(flatCfgReader->prepareServiceInstances(), false);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that prepareServiceInstances() succeeds**
///
/// **Test Steps**
///
///  1. Mock getSwClusterList() of the global FlatCfg to return a list with one
///     entry.
///  2. Mock load() of the global FlatCfg to return a valid config.
///  3. Call prepareServiceInstances().
///
/// **Expected Result**
///
///  1. The call of prepareServiceInstances() returned true.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, prepareServiceInstances_ok)
{
    flatcfg::testing::Mock_Flatcfg mockFlatCfg;
    ::flatcfg::FlatCfg::global_mockFlatcfg = &mockFlatCfg;

    Vector<String> fileList;
    fileList.push_back("swCluster1");
    EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(fileList)));

    std::shared_ptr<COMFlatBuffer::COMEcuCfg> mock_COMEcuCfg = std::make_shared<COMFlatBuffer::COMEcuCfg>();
    std::shared_ptr<void> voidp_mock_COMEcuCfg(mock_COMEcuCfg);

    EXPECT_CALL(*mock_COMEcuCfg.get(), ComSecOcToCryptoKeySlotMappings()).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_COMEcuCfg.get(), SomeipServiceInstances()).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_COMEcuCfg.get(), SomeipServiceInstanceToMachineMappings()).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_COMEcuCfg.get(), ServiceInstanceToSignalMappings()).WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_COMEcuCfg.get(), SecuredIPdus()).WillOnce(Return(nullptr));
    EXPECT_CALL(mockFlatCfg, load).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(voidp_mock_COMEcuCfg)));
    EXPECT_EQ(flatCfgReader->prepareServiceInstances(), true);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that collectConfig() processes the passed in
/// configuration**
///
/// **Test Steps**
///
///  1. Create a mocked COMEcuCfg instance with two service instances.
///  2. Call collectConfig() with the mocked COMEcuCfg instance.
///
/// **Expected Result**
///
///  1. The FlatCfgReader instance contains two service definitions with the
///     values of the service instances.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectConfig)
{
    COMFlatBuffer::COMEcuCfg mock_COMEcuCfg;

    EXPECT_CALL(mock_COMEcuCfg, ComSecOcToCryptoKeySlotMappings()).WillOnce(Return(nullptr));
    EXPECT_CALL(mock_COMEcuCfg, SomeipServiceInstanceToMachineMappings()).WillOnce(Return(nullptr));
    EXPECT_CALL(mock_COMEcuCfg, ServiceInstanceToSignalMappings()).WillOnce(Return(nullptr));
    EXPECT_CALL(mock_COMEcuCfg, SecuredIPdus()).WillOnce(Return(nullptr));

    // set expected calls for the service instances
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstance>> serviceInstances;

    flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstance> providedInstance1;
    COMFlatBuffer::SomeipServiceInterfaceDeployment deployment1;
    std::string ruleContextKey1 = "ruleContextKey1";
    EXPECT_CALL(*providedInstance1.obj.get(), serviceInterfaceDeployment()).WillOnce(Return(&deployment1));
    EXPECT_CALL(*providedInstance1.obj.get(), serviceInstanceId()).WillOnce(Return(1));
    EXPECT_CALL(*providedInstance1.obj.get(), isProvider()).WillOnce(Return(true));
    EXPECT_CALL(*providedInstance1.obj.get(), requiredMinorVersion()).Times(0);
    EXPECT_CALL(deployment1, serviceInterfaceId()).WillOnce(Return(1));
    EXPECT_CALL(deployment1, majorVersion()).WillOnce(Return(2));
    EXPECT_CALL(deployment1, minorVersion()).WillOnce(Return(3));
    EXPECT_CALL(deployment1, eventDeployments()).WillOnce(Return(nullptr));
    EXPECT_CALL(deployment1, methodDeployments()).WillOnce(Return(nullptr));
    EXPECT_CALL(deployment1, fieldDeployments()).WillOnce(Return(nullptr));
    EXPECT_CALL(*providedInstance1.obj.get(), elementSecOcConfigs()).WillOnce(nullptr);
    EXPECT_CALL(*providedInstance1.obj.get(), ruleContextKey()).WillOnce(Return(&ruleContextKey1));

    flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstance> requiredInstance1;
    COMFlatBuffer::SomeipServiceInterfaceDeployment deployment2;
    std::string ruleContextKey2 = "ruleContextKey2";
    EXPECT_CALL(*requiredInstance1.obj.get(), serviceInterfaceDeployment()).WillOnce(Return(&deployment2));
    EXPECT_CALL(*requiredInstance1.obj.get(), serviceInstanceId()).WillOnce(Return(2));
    EXPECT_CALL(*requiredInstance1.obj.get(), isProvider()).WillOnce(Return(false));
    EXPECT_CALL(*requiredInstance1.obj.get(), requiredMinorVersion()).WillOnce(Return(5));
    EXPECT_CALL(deployment2, serviceInterfaceId()).WillOnce(Return(2));
    EXPECT_CALL(deployment2, majorVersion()).WillOnce(Return(3));
    EXPECT_CALL(deployment2, minorVersion()).WillOnce(Return(4));
    EXPECT_CALL(deployment2, eventDeployments()).WillOnce(Return(nullptr));
    EXPECT_CALL(deployment2, methodDeployments()).WillOnce(Return(nullptr));
    EXPECT_CALL(deployment2, fieldDeployments()).WillOnce(Return(nullptr));
    EXPECT_CALL(*requiredInstance1.obj.get(), elementSecOcConfigs()).WillOnce(nullptr);
    EXPECT_CALL(*requiredInstance1.obj.get(), ruleContextKey()).WillOnce(Return(&ruleContextKey2));

    serviceInstances.push_back(std::move(providedInstance1));
    serviceInstances.push_back(std::move(requiredInstance1));
    EXPECT_CALL(mock_COMEcuCfg, SomeipServiceInstances).Times(2).WillRepeatedly(Return(&serviceInstances));

    flatCfgReader->collectConfig(&mock_COMEcuCfg);
    ASSERT_EQ(flatCfgReader->serviceDefinitions_.size(), 2);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[0].instanceId_, 1);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[0].serviceId_, 1);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[0].isProvided_, true);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[0].majorVer_, 2);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[0].minorVer_, 3);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[1].instanceId_, 2);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[1].serviceId_, 2);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[1].isProvided_, false);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[1].majorVer_, 3);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[1].minorVer_, 5);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that nullptr check in collectConfig() works correctly**
///
/// **Test Steps**
///
///  1. Create a mocked COMEcuCfg instance with three service instances. One is a valid service instance, and the other
///     two are invalid service instances with nullptr elements.
///  2. Call collectConfig() with the mocked COMEcuCfg instance.
///
/// **Expected Result**
///
///  1. collectConfig() returns without causing any undefined behavior.
///  2. The FlatCfgReader instance contains one service definition collected from a valid service instance.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectConfig_checkNullptr)
{
    COMFlatBuffer::COMEcuCfg mock_COMEcuCfg;

    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstance>> serviceInstances;

    EXPECT_CALL(mock_COMEcuCfg, ComSecOcToCryptoKeySlotMappings()).WillOnce(Return(nullptr));
    EXPECT_CALL(mock_COMEcuCfg, SomeipServiceInstances).Times(2).WillRepeatedly(Return(&serviceInstances));

    // Invalid configuration 1
    std::string ruleContextKey = "ruleContextKey";
    flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstance> invalidInstance1;
    EXPECT_CALL(*invalidInstance1.obj.get(), serviceInterfaceDeployment()).WillOnce(Return(nullptr));
    EXPECT_CALL(*invalidInstance1.obj.get(), ruleContextKey()).WillOnce(Return(&ruleContextKey));

    // Valid configuration
    flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstance> validInstance;
    COMFlatBuffer::SomeipServiceInterfaceDeployment deployment;
    std::string ruleContextKey1 = "ruleContextKey1";
    EXPECT_CALL(*validInstance.obj.get(), serviceInterfaceDeployment()).WillOnce(Return(&deployment));
    EXPECT_CALL(*validInstance.obj.get(), ruleContextKey()).WillOnce(Return(&ruleContextKey1));
    EXPECT_CALL(*validInstance.obj.get(), serviceInstanceId()).WillOnce(Return(1));
    EXPECT_CALL(deployment, serviceInterfaceId()).WillOnce(Return(1));
    EXPECT_CALL(*validInstance.obj.get(), isProvider()).WillOnce(Return(true));
    EXPECT_CALL(deployment, majorVersion()).WillOnce(Return(2));
    EXPECT_CALL(deployment, minorVersion()).WillOnce(Return(3));
    EXPECT_CALL(*validInstance.obj.get(), requiredMinorVersion()).Times(0);
    EXPECT_CALL(deployment, eventDeployments()).WillOnce(Return(nullptr));
    EXPECT_CALL(deployment, methodDeployments()).WillOnce(Return(nullptr));
    EXPECT_CALL(deployment, fieldDeployments()).WillOnce(Return(nullptr));
    EXPECT_CALL(*validInstance.obj.get(), elementSecOcConfigs()).WillOnce(nullptr);

    // Invalid configuration 2
    flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstance> invalidInstance2;
    COMFlatBuffer::SomeipServiceInterfaceDeployment deployment2;
    EXPECT_CALL(*invalidInstance2.obj.get(), serviceInterfaceDeployment()).WillOnce(Return(&deployment2));
    EXPECT_CALL(*invalidInstance2.obj.get(), ruleContextKey()).WillOnce(Return(nullptr));

    serviceInstances.push_back(std::move(invalidInstance1));
    serviceInstances.push_back(std::move(validInstance));
    serviceInstances.push_back(std::move(invalidInstance2));

    EXPECT_CALL(mock_COMEcuCfg, SomeipServiceInstanceToMachineMappings()).WillOnce(Return(nullptr));
    EXPECT_CALL(mock_COMEcuCfg, ServiceInstanceToSignalMappings()).WillOnce(Return(nullptr));
    EXPECT_CALL(mock_COMEcuCfg, SecuredIPdus()).WillOnce(Return(nullptr));

    flatCfgReader->collectConfig(&mock_COMEcuCfg);
    ASSERT_EQ(flatCfgReader->serviceDefinitions_.size(), 1);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[0].instanceId_, 1);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[0].serviceId_, 1);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[0].isProvided_, true);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[0].majorVer_, 2);
    EXPECT_EQ(flatCfgReader->serviceDefinitions_[0].minorVer_, 3);
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that collectISignalMappings() processes the passed in
/// service mappings**
///
/// **Test Steps**
///
///  1. Create a vector containing 3 service instance to signal mappings and a
///     service to index map where the last service is missing.
///  2. Call collectISignalMappings() with the vector of signal mappings, the
///     service to index map and an empty event map.
///
/// **Expected Result**
///
///  1. The event map contains two entries as specified by the service to index
///     map.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectISignalMappings)
{
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInstanceToSignalMapping>> iSignalMappings;

    flatbuffers::Offset<COMFlatBuffer::ServiceInstanceToSignalMapping> mapping1;
    flatbuffers::Offset<COMFlatBuffer::ServiceInstanceToSignalMapping> mapping2;
    flatbuffers::Offset<COMFlatBuffer::ServiceInstanceToSignalMapping> mapping3;
    COMFlatBuffer::SomeipServiceInstance service1;
    COMFlatBuffer::SomeipServiceInstance service2;
    COMFlatBuffer::SomeipServiceInstance service3;
    std::string serviceContextKey1 = "serviceContextKey1";
    std::string serviceContextKey2 = "serviceContextKey2";
    std::string serviceContextKey3 = "serviceContextKey3";
    EXPECT_CALL(service1, ruleContextKey()).WillRepeatedly(Return(&serviceContextKey1));
    EXPECT_CALL(service2, ruleContextKey()).WillRepeatedly(Return(&serviceContextKey2));
    EXPECT_CALL(service3, ruleContextKey()).WillRepeatedly(Return(&serviceContextKey3));
    EXPECT_CALL(*mapping1.obj.get(), serviceInstance()).WillRepeatedly(Return(&service1));
    EXPECT_CALL(*mapping2.obj.get(), serviceInstance()).WillRepeatedly(Return(&service2));
    EXPECT_CALL(*mapping3.obj.get(), serviceInstance()).WillRepeatedly(Return(&service3));

    ServiceDefinition serviceDefinition1(1, 1, 0, 1, true);
    serviceDefinition1.eventDefinitions_.push_back(
        {"eventRuleContextKey1", 0, 0, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});
    serviceDefinition1.eventDefinitions_.push_back(
        {"eventRuleContextKey2", 0, 0, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});
    serviceDefinition1.eventDefinitions_.push_back({});
    ServiceDefinition serviceDefinition2(2, 1, 0, 2, false);
    serviceDefinition2.eventDefinitions_.push_back(
        {"eventRuleContextKey1", 0, 0, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});
    serviceDefinition2.eventDefinitions_.push_back(
        {"eventRuleContextKey2", 0, 0, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});

    flatCfgReader->serviceDefinitions_.push_back(serviceDefinition1);
    flatCfgReader->serviceDefinitions_.push_back(serviceDefinition2);

    std::map<std::string, size_t> serviceToIndex;
    serviceToIndex[serviceContextKey1] = 0;
    serviceToIndex[serviceContextKey2] = 1;
    // Service 3 is missing

    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SignalBasedEventElementToISignalTriggeringMapping>>
        signalBasedMapping1;
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SignalBasedEventElementToISignalTriggeringMapping>>
        signalBasedMapping2;
    EXPECT_CALL(*mapping1.obj.get(), signalBasedMappings()).WillRepeatedly(Return(&signalBasedMapping1));
    EXPECT_CALL(*mapping2.obj.get(), signalBasedMappings()).WillRepeatedly(Return(&signalBasedMapping2));

    flatbuffers::Offset<COMFlatBuffer::SignalBasedEventElementToISignalTriggeringMapping> signalBased1;
    flatbuffers::Offset<COMFlatBuffer::SignalBasedEventElementToISignalTriggeringMapping> signalBased2;
    COMFlatBuffer::ISignalTriggering trigerring1;
    COMFlatBuffer::ISignalTriggering trigerring2;
    std::string triggeringRuleContextKey1 = "triggeringRuleContextKey1";
    std::string triggeringRuleContextKey2 = "triggeringRuleContextKey2";
    EXPECT_CALL(trigerring1, ruleContextKey()).WillRepeatedly(Return(&triggeringRuleContextKey1));
    EXPECT_CALL(trigerring2, ruleContextKey()).WillRepeatedly(Return(&triggeringRuleContextKey2));
    EXPECT_CALL(*signalBased1.obj.get(), iSignalTriggering()).WillRepeatedly(Return(&trigerring1));
    EXPECT_CALL(*signalBased2.obj.get(), iSignalTriggering()).WillRepeatedly(Return(&trigerring2));
    COMFlatBuffer::ServiceInterfaceEvent event1;
    COMFlatBuffer::ServiceInterfaceEvent event2;
    std::string eventRuleContextKey1 = "eventRuleContextKey1";
    std::string eventRuleContextKey2 = "eventRuleContextKey2";
    EXPECT_CALL(event1, ruleContextKey()).WillRepeatedly(Return(&eventRuleContextKey1));
    EXPECT_CALL(event2, ruleContextKey()).WillRepeatedly(Return(&eventRuleContextKey2));
    EXPECT_CALL(*signalBased1.obj.get(), event()).WillRepeatedly(Return(&event1));
    EXPECT_CALL(*signalBased2.obj.get(), event()).WillRepeatedly(Return(&event2));

    signalBasedMapping1.push_back(std::move(signalBased1));
    signalBasedMapping2.push_back(std::move(signalBased2));
    iSignalMappings.push_back(std::move(mapping1));
    iSignalMappings.push_back(std::move(mapping2));
    iSignalMappings.push_back(std::move(mapping3));

    std::map<std::string, std::vector<EventDefinition*>> triggeringToEvents;
    flatCfgReader->collectISignalMappings(&iSignalMappings, triggeringToEvents, serviceToIndex);
    EXPECT_EQ(triggeringToEvents.size(), 2);
    ASSERT_TRUE(triggeringToEvents.find(triggeringRuleContextKey1) != triggeringToEvents.end());
    ASSERT_TRUE(triggeringToEvents.find(triggeringRuleContextKey2) != triggeringToEvents.end());
    ASSERT_EQ(triggeringToEvents[triggeringRuleContextKey1].size(), 1);
    ASSERT_EQ(triggeringToEvents[triggeringRuleContextKey2].size(), 1);
    auto expectedEvent1 = &(flatCfgReader->serviceDefinitions_[0].eventDefinitions_[0]);
    auto expectedEvent2 = &(flatCfgReader->serviceDefinitions_[1].eventDefinitions_[1]);
    ASSERT_EQ(expectedEvent1, triggeringToEvents[triggeringRuleContextKey1].at(0));
    ASSERT_EQ(expectedEvent2, triggeringToEvents[triggeringRuleContextKey2].at(0));
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that nullptr check in collectISignalMappings() works correctly**
///
/// **Test Steps**
///
///  1. Create one ServiceInstanceToSignalMapping with valid data and add it to the vector, along with two
///     ServiceInstanceToSignalMappings that have invalid data (null pointer elements).
///  2. Call collectISignalMappings() with the vector of signal mappings, the service to index map and an empty event map.
///
/// **Expected Result**
///
///  1. collectISignalMappings() returns without causing any undefined behavior.
///  2. The event map contains one entry collected from a valid ServiceInstanceToSignalMapping.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectISignalMappings_checkNullptr)
{
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInstanceToSignalMapping>> iSignalMappings;

    // Invalid configuration 1 (ServiceInstanceToSignalMapping)
    flatbuffers::Offset<COMFlatBuffer::ServiceInstanceToSignalMapping> invalidMapping1;
    COMFlatBuffer::SomeipServiceInstance service1;
    EXPECT_CALL(*invalidMapping1.obj.get(), serviceInstance()).WillOnce(Return(&service1));
    EXPECT_CALL(service1, ruleContextKey()).WillOnce(Return(nullptr));

    // Invalid configuration 2 (ServiceInstanceToSignalMapping)
    flatbuffers::Offset<COMFlatBuffer::ServiceInstanceToSignalMapping> invalidMapping2;
    EXPECT_CALL(*invalidMapping2.obj.get(), serviceInstance()).WillOnce(Return(nullptr));

    // Valid configuration (ServiceInstanceToSignalMapping)
    flatbuffers::Offset<COMFlatBuffer::ServiceInstanceToSignalMapping> validMapping;
    COMFlatBuffer::SomeipServiceInstance service2;
    std::string serviceContextKey = "serviceContextKey";
    EXPECT_CALL(*validMapping.obj.get(), serviceInstance()).WillOnce(Return(&service2));
    EXPECT_CALL(service2, ruleContextKey()).WillOnce(Return(&serviceContextKey));

    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SignalBasedEventElementToISignalTriggeringMapping>>
        signalBasedMapping;
    EXPECT_CALL(*validMapping.obj.get(), signalBasedMappings()).WillOnce(Return(&signalBasedMapping));

    // Valid configuration (SignalBasedEventElementToISignalTriggeringMapping)
    flatbuffers::Offset<COMFlatBuffer::SignalBasedEventElementToISignalTriggeringMapping> signalBased;
    COMFlatBuffer::ISignalTriggering trigerring;
    std::string triggeringRuleContextKey = "triggeringRuleContextKey";
    COMFlatBuffer::ServiceInterfaceEvent event;
    std::string eventRuleContextKey = "eventRuleContextKey";
    EXPECT_CALL(*signalBased.obj.get(), iSignalTriggering()).WillOnce(Return(&trigerring));
    EXPECT_CALL(*signalBased.obj.get(), event()).WillOnce(Return(&event));
    EXPECT_CALL(trigerring, ruleContextKey()).WillOnce(Return(&triggeringRuleContextKey));
    EXPECT_CALL(event, ruleContextKey()).WillOnce(Return(&eventRuleContextKey));

    // Invalid configuration 1 (SignalBasedEventElementToISignalTriggeringMapping)
    flatbuffers::Offset<COMFlatBuffer::SignalBasedEventElementToISignalTriggeringMapping> invalidSignalBased1;
    EXPECT_CALL(*invalidSignalBased1.obj.get(), iSignalTriggering()).WillOnce(Return(nullptr));
    EXPECT_CALL(*invalidSignalBased1.obj.get(), event()).WillOnce(Return(&event));

    // Invalid configuration 2 (SignalBasedEventElementToISignalTriggeringMapping)
    flatbuffers::Offset<COMFlatBuffer::SignalBasedEventElementToISignalTriggeringMapping> invalidSignalBased2;
    COMFlatBuffer::ISignalTriggering trigerring2;
    EXPECT_CALL(*invalidSignalBased2.obj.get(), iSignalTriggering()).WillOnce(Return(&trigerring2));
    EXPECT_CALL(*invalidSignalBased2.obj.get(), event()).WillOnce(Return(nullptr));

    // Invalid configuration 3 (SignalBasedEventElementToISignalTriggeringMapping)
    flatbuffers::Offset<COMFlatBuffer::SignalBasedEventElementToISignalTriggeringMapping> invalidSignalBased3;
    COMFlatBuffer::ISignalTriggering trigerring3;
    COMFlatBuffer::ServiceInterfaceEvent event3;
    EXPECT_CALL(*invalidSignalBased3.obj.get(), iSignalTriggering()).WillOnce(Return(&trigerring3));
    EXPECT_CALL(*invalidSignalBased3.obj.get(), event()).WillOnce(Return(&event3));
    EXPECT_CALL(trigerring3, ruleContextKey()).WillOnce(Return(nullptr));
    EXPECT_CALL(event3, ruleContextKey()).WillOnce(Return(&eventRuleContextKey));

    // Invalid configuration 4 (SignalBasedEventElementToISignalTriggeringMapping)
    flatbuffers::Offset<COMFlatBuffer::SignalBasedEventElementToISignalTriggeringMapping> invalidSignalBased4;
    COMFlatBuffer::ISignalTriggering trigerring4;
    COMFlatBuffer::ServiceInterfaceEvent event4;
    EXPECT_CALL(*invalidSignalBased4.obj.get(), iSignalTriggering()).WillOnce(Return(&trigerring4));
    EXPECT_CALL(*invalidSignalBased4.obj.get(), event()).WillOnce(Return(&event4));
    EXPECT_CALL(trigerring4, ruleContextKey()).WillOnce(Return(&triggeringRuleContextKey));
    EXPECT_CALL(event4, ruleContextKey()).WillOnce(Return(nullptr));

    signalBasedMapping.push_back(std::move(invalidSignalBased1));
    signalBasedMapping.push_back(std::move(signalBased));
    signalBasedMapping.push_back(std::move(invalidSignalBased2));
    signalBasedMapping.push_back(std::move(invalidSignalBased3));
    signalBasedMapping.push_back(std::move(invalidSignalBased4));

    iSignalMappings.push_back(std::move(invalidMapping1));
    iSignalMappings.push_back(std::move(validMapping));
    iSignalMappings.push_back(std::move(invalidMapping2));

    ServiceDefinition serviceDefinition(1, 1, 0, 1, true);
    serviceDefinition.eventDefinitions_.push_back(
        {"eventRuleContextKey", 0, 0, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});
    flatCfgReader->serviceDefinitions_.push_back(serviceDefinition);

    std::map<std::string, size_t> serviceToIndex;
    serviceToIndex[serviceContextKey] = 0;

    std::map<std::string, std::vector<EventDefinition*>> triggeringToEvents;
    flatCfgReader->collectISignalMappings(&iSignalMappings, triggeringToEvents, serviceToIndex);

    EXPECT_EQ(triggeringToEvents.size(), 1);
    ASSERT_TRUE(triggeringToEvents.find(triggeringRuleContextKey) != triggeringToEvents.end());
    ASSERT_EQ(triggeringToEvents[triggeringRuleContextKey].size(), 1);
    auto expectedEvent = &(flatCfgReader->serviceDefinitions_[0].eventDefinitions_[0]);
    ASSERT_EQ(expectedEvent, triggeringToEvents[triggeringRuleContextKey].at(0));
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that collectSecuredIPdus() applies the passed in
/// SecuredIPdus**
///
/// **Test Steps**
///
///  1. Create a vector containing a single SecuredIPdu.
///  2. Add a service definition to the FlatCfgReader instance.
///  3. Call collectSecuredIPdus() with the vector and an event definition map
///     referencing the event of the added service definition.
///
/// **Expected Result**
///
///  1. The event in the service definition of the FlatCfgReader instance was
///     filled with the values specified in the SecuredIPdu.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectSecuredIPdus)
{
    COMFlatBuffer::ISignalTriggering triggering1;
    COMFlatBuffer::ISignalTriggering triggering2;
    std::string triggeringRuleContextKey1 = "triggeringRuleContextKey1";
    std::string triggeringRuleContextKey2 = "triggeringRuleContextKey2";
    EXPECT_CALL(triggering1, ruleContextKey).WillOnce(Return(&triggeringRuleContextKey1));
    EXPECT_CALL(triggering2, ruleContextKey).WillOnce(Return(&triggeringRuleContextKey2));

    flatbuffers::Offset<COMFlatBuffer::ISignalTriggeringRef> triggeringRef1;
    flatbuffers::Offset<COMFlatBuffer::ISignalTriggeringRef> triggeringRef2;
    EXPECT_CALL(*triggeringRef1.obj.get(), iSignalTriggering()).WillOnce(Return(&triggering1));
    EXPECT_CALL(*triggeringRef2.obj.get(), iSignalTriggering()).WillOnce(Return(&triggering2));

    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ISignalTriggeringRef>> triggeringRefs;
    triggeringRefs.push_back(std::move(triggeringRef1));
    triggeringRefs.push_back(std::move(triggeringRef2));

    COMFlatBuffer::PduTriggering pduTriggering;
    EXPECT_CALL(pduTriggering, iSignalTriggeringsRefs()).WillOnce(Return(&triggeringRefs));

    flatbuffers::Offset<COMFlatBuffer::SecuredIPdu> securedPdu;
    EXPECT_CALL(*securedPdu.obj.get(), payload()).WillOnce(Return(&pduTriggering));
    EXPECT_CALL(*securedPdu.obj.get(), authInfoTxLength).WillOnce(Return(1));
    EXPECT_CALL(*securedPdu.obj.get(), freshnessValueLength).WillOnce(Return(2));
    EXPECT_CALL(*securedPdu.obj.get(), freshnessValueTxLength).WillOnce(Return(3));
    EXPECT_CALL(*securedPdu.obj.get(), dataId).WillOnce(Return(4));
    EXPECT_CALL(*securedPdu.obj.get(), freshnessValueId).WillOnce(Return(5));
    EXPECT_CALL(*securedPdu.obj.get(), authenticationBuildAttempts).WillOnce(Return(6));
    EXPECT_CALL(*securedPdu.obj.get(), authenticationRetries).WillOnce(Return(7));

    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SecuredIPdu>> securedIPdus;
    securedIPdus.push_back(std::move(securedPdu));

    flatCfgReader->serviceDefinitions_.push_back({1, 1, 0, 1, true});
    flatCfgReader->serviceDefinitions_[0].eventDefinitions_.push_back(
        {"", 0, 0, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});
    auto eventPtr = &(flatCfgReader->serviceDefinitions_[0].eventDefinitions_[0]);

    std::map<std::string, std::vector<EventDefinition*>> triggeringToEvents;
    triggeringToEvents[triggeringRuleContextKey2].push_back(eventPtr);

    flatCfgReader->collectSecuredIPdus(&securedIPdus, triggeringToEvents);
    EXPECT_EQ(eventPtr->secOcConfig.authInfoTxLength, 1);
    EXPECT_EQ(eventPtr->secOcConfig.freshnessValueLength, 2);
    EXPECT_EQ(eventPtr->secOcConfig.freshnessValueTxLength, 3);
    EXPECT_EQ(eventPtr->secOcConfig.dataID, 4);
    EXPECT_EQ(eventPtr->secOcConfig.freshnessValueId, 5);
    EXPECT_EQ(eventPtr->secOcConfig.authenticationBuildAttempts, 6);
    EXPECT_EQ(eventPtr->secOcConfig.verificationBuildAttempts, 7);
    EXPECT_EQ(eventPtr->secOcConfig.secOCState, static_cast<uint8_t>(SecOCState::kS2SSecOCSet));
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that nullptr check in collectSecuredIPdus() works correctly**
///
/// **Test Steps**
///
///  1. Create one SecuredIPdu with valid data and one with invalid data (null pointer element), and add them to a vector.
///  2. Add a service definition to the FlatCfgReader instance.
///  3. Call collectSecuredIPdus() with the vector and an event definition map referencing the event of the added service
///     definition.
///
/// **Expected Result**
///
///  1. collectSecuredIPdus() returns without causing any undefined behavior.
///  2. The event in the service definition of the FlatCfgReader instance contains one SecOC configuration collected from
///     a valid SecuredIPdu.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, collectSecuredIPdus_checkNullptr)
{
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SecuredIPdu>> securedIPdus;

    // Valid configuration (SecuredIPdu)
    flatbuffers::Offset<COMFlatBuffer::SecuredIPdu> validSecuredPdu;
    COMFlatBuffer::PduTriggering pduTriggering;

    EXPECT_CALL(*validSecuredPdu.obj.get(), authInfoTxLength).WillOnce(Return(1));
    EXPECT_CALL(*validSecuredPdu.obj.get(), freshnessValueLength).WillOnce(Return(2));
    EXPECT_CALL(*validSecuredPdu.obj.get(), freshnessValueTxLength).WillOnce(Return(3));
    EXPECT_CALL(*validSecuredPdu.obj.get(), dataId).WillOnce(Return(4));
    EXPECT_CALL(*validSecuredPdu.obj.get(), freshnessValueId).WillOnce(Return(5));
    EXPECT_CALL(*validSecuredPdu.obj.get(), authenticationBuildAttempts).WillOnce(Return(6));
    EXPECT_CALL(*validSecuredPdu.obj.get(), authenticationRetries).WillOnce(Return(7));
    EXPECT_CALL(*validSecuredPdu.obj.get(), payload()).WillOnce(Return(&pduTriggering));

    // Invalid configuration (SecuredIPdu)
    flatbuffers::Offset<COMFlatBuffer::SecuredIPdu> invalidSecuredPdu;
    EXPECT_CALL(*invalidSecuredPdu.obj.get(), authInfoTxLength).WillOnce(Return(11));
    EXPECT_CALL(*invalidSecuredPdu.obj.get(), freshnessValueLength).WillOnce(Return(12));
    EXPECT_CALL(*invalidSecuredPdu.obj.get(), freshnessValueTxLength).WillOnce(Return(13));
    EXPECT_CALL(*invalidSecuredPdu.obj.get(), dataId).WillOnce(Return(14));
    EXPECT_CALL(*invalidSecuredPdu.obj.get(), freshnessValueId).WillOnce(Return(15));
    EXPECT_CALL(*invalidSecuredPdu.obj.get(), authenticationBuildAttempts).WillOnce(Return(16));
    EXPECT_CALL(*invalidSecuredPdu.obj.get(), authenticationRetries).WillOnce(Return(17));
    EXPECT_CALL(*invalidSecuredPdu.obj.get(), payload()).WillOnce(Return(nullptr));

    securedIPdus.push_back(std::move(invalidSecuredPdu));
    securedIPdus.push_back(std::move(validSecuredPdu));

    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ISignalTriggeringRef>> triggeringRefs;
    EXPECT_CALL(pduTriggering, iSignalTriggeringsRefs()).WillOnce(Return(&triggeringRefs));

    // Valid configuration (ISignalTriggeringRef)
    flatbuffers::Offset<COMFlatBuffer::ISignalTriggeringRef> validTriggering;
    COMFlatBuffer::ISignalTriggering triggering;
    std::string triggeringRuleContextKey = "triggeringRuleContextKey";
    EXPECT_CALL(*validTriggering.obj.get(), iSignalTriggering()).WillOnce(Return(&triggering));
    EXPECT_CALL(triggering, ruleContextKey).WillOnce(Return(&triggeringRuleContextKey));

    // Invalid configuration 1 (ISignalTriggeringRef)
    flatbuffers::Offset<COMFlatBuffer::ISignalTriggeringRef> invalidTriggering1;
    EXPECT_CALL(*invalidTriggering1.obj.get(), iSignalTriggering()).WillOnce(Return(nullptr));

    // Invalid configuration 2 (ISignalTriggeringRef)
    flatbuffers::Offset<COMFlatBuffer::ISignalTriggeringRef> invalidTriggering2;
    COMFlatBuffer::ISignalTriggering triggering2;
    EXPECT_CALL(*invalidTriggering2.obj.get(), iSignalTriggering()).WillOnce(Return(&triggering2));
    EXPECT_CALL(triggering2, ruleContextKey).WillOnce(Return(nullptr));

    triggeringRefs.push_back(std::move(invalidTriggering1));
    triggeringRefs.push_back(std::move(validTriggering));
    triggeringRefs.push_back(std::move(invalidTriggering2));

    flatCfgReader->serviceDefinitions_.push_back({1, 1, 0, 1, true});
    flatCfgReader->serviceDefinitions_[0].eventDefinitions_.push_back(
        {"", 0, 0, 20, 20, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1392, {}});
    auto eventPtr = &(flatCfgReader->serviceDefinitions_[0].eventDefinitions_[0]);

    std::map<std::string, std::vector<EventDefinition*>> triggeringToEvents;
    triggeringToEvents[triggeringRuleContextKey].push_back(eventPtr);

    flatCfgReader->collectSecuredIPdus(&securedIPdus, triggeringToEvents);
    EXPECT_EQ(eventPtr->secOcConfig.authInfoTxLength, 1);
    EXPECT_EQ(eventPtr->secOcConfig.freshnessValueLength, 2);
    EXPECT_EQ(eventPtr->secOcConfig.freshnessValueTxLength, 3);
    EXPECT_EQ(eventPtr->secOcConfig.dataID, 4);
    EXPECT_EQ(eventPtr->secOcConfig.freshnessValueId, 5);
    EXPECT_EQ(eventPtr->secOcConfig.authenticationBuildAttempts, 6);
    EXPECT_EQ(eventPtr->secOcConfig.verificationBuildAttempts, 7);
    EXPECT_EQ(eventPtr->secOcConfig.secOCState, static_cast<uint8_t>(SecOCState::kS2SSecOCSet));
}

/// @addtogroup FlatCfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the getters and setters of the service definition and the
/// equal operators of the event, method and field definitions and the SecOc
/// configuration**
///
/// **Test Steps**
///
///  1. Create a service definition instance with one event, one method and one
///     field definition.
///  2. Call setInstanceSecOcCfgParameters() of the instance with a created
///     SecOc instance.
///  3. Create a new service definition instance without event, method and field
///     definitions.
///
/// **Expected Result**
///
///  1. The getter functions return the values that were specified at instance
///     creation.
///  2. The event, method and field definitions are equal to their stored
///     counterparts in the service definition instance.
///  3. A service definition instance is created with empty event, method and
///     field definition lists.
///
/// @endverbatim
TEST_F(FlatcfgReader_UT, serviceDefinitionSetterGetterTest)
{
    // service test values
    const ara::com::someip::service_t serviceId             = 10U;
    const ara::com::someip::major_version_t majorVersion    = 11U;
    const ara::com::someip::minor_version_t minorVersion    = 12U;
    const ara::com::someip::instance_id_t serviceInstanceId = 1337U;
    const bool isProvided                                   = true;

    ServiceDefinition serviceDefinition1(serviceId, majorVersion, minorVersion, serviceInstanceId, isProvided);

    // event test values
    EventDefinition eventDefinition{"Config_Reader_UT_Event",
                                    11U,
                                    12345U,
                                    20U,
                                    20U,
                                    false,
                                    COMFlatBuffer::TransportLayerProtocolEnum::Tcp,
                                    1392,
                                    {}};

    // method test values
    MethodDefinition methodDefinition{"Config_Reader_UT_Method", 12U, 11223U, 11223U, false, 20U};

    // field test values
    FieldDefinition fieldDefinition{"Config_Reader_UT_Field", 13U, 131U, 132U, 7U, 22233U, 20U, 20U, 20U};

    // secOC events test values
    const uint16_t dataID           = 3;
    const uint16_t freshnessValueId = 10;

    // secOC instance test values
    const std::string authAlgorithm       = "AES-128";
    const uint16_t authInfoTxLength       = 24;
    const uint16_t freshnessValueLength   = 4;
    const uint16_t freshnessValueTxLength = 68;

    InstanceSecOcConfig secocInstance;
    secocInstance.authAlgorithm          = authAlgorithm;
    secocInstance.authInfoTxLength       = authInfoTxLength;
    secocInstance.freshnessValueLength   = freshnessValueLength;
    secocInstance.freshnessValueTxLength = freshnessValueTxLength;

    ElementSecOcConfig eventDefinitionSecOC;
    eventDefinitionSecOC.dataID           = dataID;
    eventDefinitionSecOC.freshnessValueId = freshnessValueId;
    eventDefinitionSecOC.keySlotSpecifier = ara::core::InstanceSpecifier{ara::core::StringView{"my/secoc/specifier"}};
    eventDefinitionSecOC.secOCState       = static_cast<uint8_t>(SecOCState::kSomeipOk);

    EventDefinition expectedEventDefinition = eventDefinition;
    expectedEventDefinition.secOcConfig     = eventDefinitionSecOC;

    serviceDefinition1.getEventDefinitions().push_back(eventDefinition);
    serviceDefinition1.getMethodDefinitions().push_back(methodDefinition);
    serviceDefinition1.getFieldDefinitions().push_back(fieldDefinition);

    serviceDefinition1.setInstanceSecOcCfgParameters(secocInstance, COMFlatBuffer::TransportLayerProtocolEnum::Tcp);

    // check getters
    EXPECT_EQ(serviceDefinition1.getServiceID(), serviceId);
    EXPECT_EQ(serviceDefinition1.getInstanceID(), serviceInstanceId);
    EXPECT_EQ(serviceDefinition1.getIsProvided(), isProvided);
    EXPECT_EQ(serviceDefinition1.getMajorVersion(), majorVersion);
    EXPECT_EQ(serviceDefinition1.getMinorVersion(), minorVersion);

    // check element definitions equal operator
    EXPECT_EQ(serviceDefinition1.getEventDefinitions().at(0), eventDefinition);
    EXPECT_EQ(serviceDefinition1.getMethodDefinitions().at(0), methodDefinition);
    EXPECT_EQ(serviceDefinition1.getFieldDefinitions().at(0), fieldDefinition);

    // check equal operator of InstanceSecOcConfig
    EXPECT_EQ(InstanceSecOcConfig{}, InstanceSecOcConfig{});

    // check const functions
    const ServiceDefinition serviceDefinition2(serviceId, majorVersion, minorVersion, serviceInstanceId, isProvided);
    EXPECT_EQ(serviceDefinition2.getEventDefinitions().size(), 0);
    EXPECT_EQ(serviceDefinition2.getMethodDefinitions().size(), 0);
    EXPECT_EQ(serviceDefinition2.getFieldDefinitions().size(), 0);
}

} // namespace testing
} // namespace someip
} // namespace com
