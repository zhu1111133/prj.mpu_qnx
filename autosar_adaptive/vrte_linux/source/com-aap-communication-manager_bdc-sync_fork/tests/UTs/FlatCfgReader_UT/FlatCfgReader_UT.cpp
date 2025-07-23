/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
class FlatcfgReader_UT : public ::testing::Test
{
public:
    void SetUp(void) override
    {
        flatCfgReader = std::make_unique<FlatCfgReader>();
    }

    /** @brief Unit under test. */
    std::unique_ptr<FlatCfgReader> flatCfgReader;
    ServiceDefinition serviceDefinition{1, 1, 0, 1, true};
};

/**
 * @test Construction of a FlatCfgReader instance.
 */
TEST_F(FlatcfgReader_UT, FlatCfgReaderSimpleAllocationTest)
{
    EXPECT_NE(nullptr, flatCfgReader);
}

/**
 * @test Check collectEvents.
 */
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
    std::string contextKey1 = "/ara/com/event1";
    EXPECT_CALL(eventInterface1, ruleContextKey()).WillOnce(Return(&contextKey1));
    EXPECT_CALL(*vector1[0].obj.get(), event()).WillOnce(Return(&eventInterface1));
    EXPECT_CALL(*vector1[0].obj.get(), transportProtocol())
        .WillOnce(Return(COMFlatBuffer::TransportLayerProtocolEnum_Tcp));
    EXPECT_CALL(*vector1[0].obj.get(), maximumSegmentLength()).WillOnce(Return(1392));

    EXPECT_CALL(*vector1[1].obj.get(), eventId()).WillOnce(Return(2));
    EXPECT_CALL(*vector1[1].obj.get(), signalBased()).WillOnce(Return(false));
    EXPECT_CALL(*vector1[1].obj.get(), serializationSize()).WillOnce(Return(16));
    std::string contextKey2 = "/ara/com/event2";
    EXPECT_CALL(eventInterface2, ruleContextKey()).WillOnce(Return(&contextKey2));
    EXPECT_CALL(*vector1[1].obj.get(), event()).WillOnce(Return(&eventInterface2));
    EXPECT_CALL(*vector1[1].obj.get(), transportProtocol())
        .WillOnce(Return(COMFlatBuffer::TransportLayerProtocolEnum_Udp));
    EXPECT_CALL(*vector1[1].obj.get(), maximumSegmentLength()).WillOnce(Return(1360));

    flatCfgReader->collectEvents(&vector1, serviceDefinition);

    // check if the event definitions obtained are as expected
    auto eventDefinitions = serviceDefinition.getEventDefinitions();
    ASSERT_EQ(eventDefinitions.size(), 2);

    auto event1def = eventDefinitions.at(0);
    EXPECT_EQ(event1def.eventInterface, contextKey1);
    EXPECT_EQ(event1def.eventId, 1);
    EXPECT_EQ(event1def.serializationSize, 32);
    EXPECT_EQ(event1def.isSignalBased, true);
    EXPECT_EQ(event1def.transportProtocol, COMFlatBuffer::TransportLayerProtocolEnum_Tcp);
    EXPECT_EQ(event1def.maximumSegmentLength, 1392);

    auto event2def = eventDefinitions.at(1);
    EXPECT_EQ(event2def.eventInterface, contextKey2);
    EXPECT_EQ(event2def.eventId, 2);
    EXPECT_EQ(event2def.serializationSize, 16);
    EXPECT_EQ(event2def.isSignalBased, false);
    EXPECT_EQ(event2def.transportProtocol, COMFlatBuffer::TransportLayerProtocolEnum_Udp);
    EXPECT_EQ(event2def.maximumSegmentLength, 1360);
}

/**
 * @test Check collectFields.
 */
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
    EXPECT_EQ(field1def.fieldHasNotifierGetterSetter, 0);

    auto field2def = fieldDefinitions.at(1);
    EXPECT_EQ(field2def.fieldName, shortname2);
    EXPECT_EQ(field2def.fieldNotifierId, 21);
    EXPECT_EQ(field2def.fieldSetterId, 22);
    EXPECT_EQ(field2def.fieldGetterId, 23);
    EXPECT_EQ(field2def.serializationSize, 32);
    EXPECT_TRUE(field2def.hasNotifier());
    EXPECT_TRUE(field2def.hasGetter());
    EXPECT_TRUE(field2def.hasSetter());
}

/**
 * @test Check collectMethods.
 */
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
    EXPECT_CALL(*vector1[0].obj.get(), serializationSize()).WillOnce(Return(32));
    std::string shortname1 = "method1";
    EXPECT_CALL(*vector1[0].obj.get(), shortName()).WillOnce(Return(&shortname1));

    EXPECT_CALL(*vector1[1].obj.get(), methodId()).WillOnce(Return(2));
    EXPECT_CALL(*vector1[1].obj.get(), isFireAndForget()).WillOnce(Return(false));
    EXPECT_CALL(*vector1[1].obj.get(), serializationSize()).WillOnce(Return(16));
    std::string shortname2 = "method2";
    EXPECT_CALL(*vector1[1].obj.get(), shortName()).WillOnce(Return(&shortname2));

    flatCfgReader->collectMethods(&vector1, serviceDefinition);

    // check if the method definitions obtained are as expected
    auto methodDefinitions = serviceDefinition.getMethodDefinitions();
    ASSERT_EQ(methodDefinitions.size(), 2);

    auto method1def = methodDefinitions.at(0);
    EXPECT_EQ(method1def.methodName, shortname1);
    EXPECT_EQ(method1def.methodId, 1);
    EXPECT_EQ(method1def.serializationSize, 32);
    EXPECT_EQ(method1def.isFireAndForget, true);

    auto method2def = methodDefinitions.at(1);
    EXPECT_EQ(method2def.methodName, shortname2);
    EXPECT_EQ(method2def.methodId, 2);
    EXPECT_EQ(method2def.serializationSize, 16);
    EXPECT_EQ(method2def.isFireAndForget, false);
}

/**
 * @test Check collectCryptoKeySlotMapping.
 */
TEST_F(FlatcfgReader_UT, collectCryptoKeySlotMapping)
{
    // create a flatbuffer vector with 2 ComSecOcToCryptoKeySlotMappings
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping>> vector1;
    flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping> element1;
    flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping> element2;
    vector1.push_back(std::move(element1));
    vector1.push_back(std::move(element2));

    std::map<std::string, ElementSecOcConfig> elementSecureComConfigs;
    std::string cryptoProvider1 = "cryptoProvider1";
    std::string keySlot1        = "keySlot1";
    EXPECT_CALL(*vector1[0].obj.get(), crypto_provider()).WillOnce(Return(&cryptoProvider1));
    EXPECT_CALL(*vector1[0].obj.get(), key_slot()).WillOnce(Return(&keySlot1));
    COMFlatBuffer::ServiceInterfaceElementSecureComConfig elementSecureComConfig1;
    std::string elementSecureComConfigContextKey1 = "contextKey1";
    EXPECT_CALL(*vector1[0].obj.get(), serviceElementSecureComConfig()).WillOnce(Return(&elementSecureComConfig1));
    EXPECT_CALL(elementSecureComConfig1, ruleContextKey()).WillOnce(Return(&elementSecureComConfigContextKey1));

    // second element from the ComSecOcToCryptoKeySlotMappings vector contains the same ElementSecureComConfig like the
    // first one, should not be added in the elementSecureComConfigs map
    std::string cryptoProvider2 = "cryptoProvider2";
    std::string keySlot2        = "keySlot2";
    EXPECT_CALL(*vector1[1].obj.get(), crypto_provider()).WillOnce(Return(&cryptoProvider2));
    EXPECT_CALL(*vector1[1].obj.get(), key_slot()).WillOnce(Return(&keySlot2));
    COMFlatBuffer::ServiceInterfaceElementSecureComConfig elementSecureComConfig2;
    EXPECT_CALL(*vector1[1].obj.get(), serviceElementSecureComConfig()).WillOnce(Return(&elementSecureComConfig2));
    EXPECT_CALL(elementSecureComConfig2, ruleContextKey()).WillOnce(Return(&elementSecureComConfigContextKey1));

    flatCfgReader->collectCryptoKeySlotMapping(&vector1, elementSecureComConfigs);
    EXPECT_EQ(elementSecureComConfigs.size(), 1);
}

/**
 * @test Check collectSecOCElementConfig.
 */
TEST_F(FlatcfgReader_UT, collectSecOCElementConfig)
{
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInterfaceElementSecureComConfig>>
        elementSecureComConfig;
    flatbuffers::Offset<COMFlatBuffer::ServiceInterfaceElementSecureComConfig> element1;
    elementSecureComConfig.push_back(std::move(element1));

    std::map<std::string, ElementSecOcConfig> elementSecureComConfigs;
    ElementSecOcConfig securedElement1;
    elementSecureComConfigs.emplace("contextKey1", securedElement1);

    // add an event in service definition
    EventDefinition eventDefinition;
    eventDefinition.eventId = 1;
    serviceDefinition.eventDefinitions_.emplace_back(std::move(eventDefinition));

    std::string element1_ruleContextKey = "contextKey1";
    COMFlatBuffer::SomeipEventDeployment element1_eventDeployment;
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), ruleContextKey()).WillOnce(Return(&element1_ruleContextKey));
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), event()).Times(2).WillRepeatedly(Return(&element1_eventDeployment));
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), freshnessValueId()).WillOnce(Return(123));
    EXPECT_CALL(*elementSecureComConfig[0].obj.get(), dataId()).WillOnce(Return(321));
    EXPECT_CALL(element1_eventDeployment, eventId()).WillOnce(Return(1));

    flatCfgReader->collectSecOCElementConfig(&elementSecureComConfig, serviceDefinition, elementSecureComConfigs);

    // check if secOcConfig was set correctly in event
    EXPECT_EQ(serviceDefinition.eventDefinitions_[0].secOcConfig.dataID, 321);
    EXPECT_EQ(serviceDefinition.eventDefinitions_[0].secOcConfig.freshnessValueId, 123);
    EXPECT_EQ(serviceDefinition.eventDefinitions_[0].secOcConfig.secOCState, SecOCState::kElementSecOCSet);
}

/**
 * @test Check collectSecOCInstanceConfig.
 */
TEST_F(FlatcfgReader_UT, collectSecOCInstanceConfig)
{
    flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstanceToMachineMapping>> instanceMappings;
    flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstanceToMachineMapping> instanceMapping1;
    flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstanceToMachineMapping> instanceMapping2;
    instanceMappings.push_back(std::move(instanceMapping1));
    instanceMappings.push_back(std::move(instanceMapping2));

    // create 2 instances, add them in service definition and in servicetoIndex
    std::map<std::string, size_t> serviceToIndex;
    std::string ruleContextKey1 = "ruleContextKey1";
    ServiceDefinition serviceDefinition1(1, 1, 0, 1, true);
    serviceDefinition1.getEventDefinitions().push_back(
        {"event1",
         3,
         10240,
         true,
         COMFlatBuffer::TransportLayerProtocolEnum_Tcp,
         1392,
         {"", "", "", 0, 0, 0, 0, 0, 0, 0, SecOCState::kCryptoKeySlotSet}});
    flatCfgReader->serviceDefinitions_.emplace_back(std::move(serviceDefinition1));
    serviceToIndex[ruleContextKey1] = 0;

    std::string ruleContextKey2 = "ruleContextKey2";
    ServiceDefinition serviceDefinition2(2, 1, 0, 2, false);
    serviceDefinition2.getEventDefinitions().push_back(
        {"event1",
         3,
         10240,
         true,
         COMFlatBuffer::TransportLayerProtocolEnum_Udp,
         1392,
         {"", "", "", 0, 0, 0, 0, 0, 0, 0, SecOCState::kCryptoKeySlotSet}});
    flatCfgReader->serviceDefinitions_.emplace_back(std::move(serviceDefinition2));
    serviceToIndex[ruleContextKey2] = 1;

    // set expected calls for secured com props
    COMFlatBuffer::SecOcSecureComProps secureProps1;
    std::string authAlgorihm1 = "algorithm1";
    EXPECT_CALL(*instanceMappings[0].obj.get(), secureTcp()).WillOnce(Return(&secureProps1));
    EXPECT_CALL(*instanceMappings[0].obj.get(), secureUdp()).WillOnce(Return(nullptr));
    EXPECT_CALL(secureProps1, authAlgorithm()).WillRepeatedly(Return(&authAlgorihm1));
    EXPECT_CALL(secureProps1, authInfoTxLength()).WillRepeatedly(Return(32));
    EXPECT_CALL(secureProps1, freshnessValueLength()).WillRepeatedly(Return(32));
    EXPECT_CALL(secureProps1, freshnessValueTxLength()).WillRepeatedly(Return(32));
    EXPECT_CALL(secureProps1, authenticationBuildAttempts()).WillRepeatedly(Return(2));
    EXPECT_CALL(secureProps1, authenticationRetries()).WillRepeatedly(Return(3));

    COMFlatBuffer::SecOcSecureComProps secureProps2;
    std::string authAlgorihm2 = "algorithm2";
    EXPECT_CALL(*instanceMappings[1].obj.get(), secureTcp()).WillOnce(Return(nullptr));
    EXPECT_CALL(*instanceMappings[1].obj.get(), secureUdp()).WillOnce(Return(&secureProps2));
    EXPECT_CALL(secureProps2, authAlgorithm()).WillRepeatedly(Return(&authAlgorihm2));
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
    EXPECT_EQ(eventSecOC0.authAlgorithm, authAlgorihm1);
    EXPECT_EQ(eventSecOC0.authenticationBuildAttempts, 2);
    EXPECT_EQ(eventSecOC0.verificationBuildAttempts, 3);

    EXPECT_EQ(eventSecOC1.authInfoTxLength, 16);
    EXPECT_EQ(eventSecOC1.freshnessValueLength, 16);
    EXPECT_EQ(eventSecOC1.freshnessValueTxLength, 16);
    EXPECT_EQ(eventSecOC1.authAlgorithm, authAlgorihm2);
    EXPECT_EQ(eventSecOC1.authenticationBuildAttempts, 4);
    EXPECT_EQ(eventSecOC1.verificationBuildAttempts, 5);
}

/**
 * @test Check prepareServiceInstances, could not get cluster list.
 */
TEST_F(FlatcfgReader_UT, prepareServiceInstances_getSwClusterListError)
{
    flatcfg::testing::Mock_Flatcfg mockFlatCfg;
    ::flatcfg::FlatCfg::global_mockFlatcfg = &mockFlatCfg;

    EXPECT_CALL(mockFlatCfg, getSwClusterList)
        .WillOnce(Return(Result<Vector<String>>::FromError(flatcfg::FlatCfgErrorCode::kUnknown)));
    EXPECT_EQ(flatCfgReader->prepareServiceInstances(), false);
}

/**
 * @test Check prepareServiceInstances, cluster list empty.
 */
TEST_F(FlatcfgReader_UT, prepareServiceInstances_clusterListEmpty)
{
    flatcfg::testing::Mock_Flatcfg mockFlatCfg;
    ::flatcfg::FlatCfg::global_mockFlatcfg = &mockFlatCfg;

    EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue({})));
    EXPECT_EQ(flatCfgReader->prepareServiceInstances(), false);
}

/**
 * @test Check prepareServiceInstances, error loading cluster.
 */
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

/**
 * @test Check prepareServiceInstances, ok case.
 */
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

/**
 * @test Check collectConfig.
 */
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

/**
 * @test Check collectISignalMappings.
 */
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
        {"eventRuleContextKey1", 0, 0, false, COMFlatBuffer::TransportLayerProtocolEnum_Udp, 1392, {}});
    serviceDefinition1.eventDefinitions_.push_back(
        {"eventRuleContextKey2", 0, 0, false, COMFlatBuffer::TransportLayerProtocolEnum_Udp, 1392, {}});
    serviceDefinition1.eventDefinitions_.push_back({});
    ServiceDefinition serviceDefinition2(2, 1, 0, 2, false);
    serviceDefinition2.eventDefinitions_.push_back(
        {"eventRuleContextKey1", 0, 0, false, COMFlatBuffer::TransportLayerProtocolEnum_Udp, 1392, {}});
    serviceDefinition2.eventDefinitions_.push_back(
        {"eventRuleContextKey2", 0, 0, false, COMFlatBuffer::TransportLayerProtocolEnum_Udp, 1392, {}});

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

/**
 * @test Check collectSecuredIPdus.
 */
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
        {"", 0, 0, false, COMFlatBuffer::TransportLayerProtocolEnum_Udp, 1392, {}});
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
    EXPECT_EQ(eventPtr->secOcConfig.secOCState, kS2SSecOCSet);
}

/**
 * @test ServiceDefinition Setter and Getter test.
 */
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
                                    false,
                                    COMFlatBuffer::TransportLayerProtocolEnum_Tcp,
                                    1392,
                                    {}};

    // method test values
    MethodDefinition methodDefinition{"Config_Reader_UT_Method", 12U, 11223U, false};

    // field test values
    FieldDefinition fieldDefinition{"Config_Reader_UT_Field", 13U, 131U, 132U, 7U, 22233U};

    // secOC events test values
    const uint16_t dataID            = 3;
    const uint16_t freshnessValueId  = 10;
    const std::string cryptoProvider = "Wolfssl";
    const std::string keySlot        = "CryptoKey";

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
    eventDefinitionSecOC.cryptoProvider   = cryptoProvider;
    eventDefinitionSecOC.keySlot          = keySlot;
    eventDefinitionSecOC.secOCState       = kSomeipOk;

    EventDefinition expectedEventDefinition = eventDefinition;
    expectedEventDefinition.secOcConfig     = eventDefinitionSecOC;

    serviceDefinition1.getEventDefinitions().push_back(eventDefinition);
    serviceDefinition1.getMethodDefinitions().push_back(methodDefinition);
    serviceDefinition1.getFieldDefinitions().push_back(fieldDefinition);

    serviceDefinition1.setInstanceSecOcCfgParameters(secocInstance, COMFlatBuffer::TransportLayerProtocolEnum_Tcp);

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
