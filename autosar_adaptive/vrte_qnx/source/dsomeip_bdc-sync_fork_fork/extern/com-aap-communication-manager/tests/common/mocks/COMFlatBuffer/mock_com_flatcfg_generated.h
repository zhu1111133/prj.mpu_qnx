//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef MOCK_FLATBUFFERS_GENERATED_COMFLATCFG_COMFLATBUFFER_H_
#define MOCK_FLATBUFFERS_GENERATED_COMFLATCFG_COMFLATBUFFER_H_
#include "stubs/flatbuffers/flatbuffers.h"

#include <gmock/gmock.h>
#include <stdint.h>
#include <string>

namespace COMFlatBuffer
{
namespace testing
{
enum class Mock_TransportLayerProtocolEnum : int8_t
{
    Udp = 0,
    Tcp = 1
};

class Mock_ServiceInterfaceEvent
{
public:
    MOCK_METHOD0(ruleContextKey, std::string*());
};

class Mock_SomeipEventDeployment
{
public:
    MOCK_METHOD0(event, Mock_ServiceInterfaceEvent*());
    MOCK_METHOD0(eventId, uint32_t());
    MOCK_METHOD0(signalBased, bool());
    MOCK_METHOD0(serializationSize, uint32_t());
    MOCK_METHOD0(publisherSlots, uint32_t());
    MOCK_METHOD0(subscriberSlots, uint32_t());
    MOCK_METHOD0(transportProtocol, Mock_TransportLayerProtocolEnum());
    MOCK_METHOD0(maximumSegmentLength, uint32_t());
    MOCK_METHOD0(shortName, std::string*());
};

class Mock_SomeipMethodDeployment
{
public:
    MOCK_METHOD0(methodId, uint32_t());
    MOCK_METHOD0(isFireAndForget, bool());
    MOCK_METHOD0(requestSerializationSize, uint32_t());
    MOCK_METHOD0(responseSerializationSize, uint32_t());
    MOCK_METHOD0(maxSlots, uint32_t());
    MOCK_METHOD0(shortName, std::string*());
};

class Mock_ServiceInterfaceField
{
public:
    MOCK_METHOD0(hasGetter, bool());
    MOCK_METHOD0(hasNotifier, bool());
    MOCK_METHOD0(hasSetter, bool());
};

class Mock_SomeipFieldDeployment
{
public:
    MOCK_METHOD0(shortName, std::string*());
    MOCK_METHOD0(notifier_eventId, uint32_t());
    MOCK_METHOD0(get_methodId, uint32_t());
    MOCK_METHOD0(set_methodId, uint32_t());
    MOCK_METHOD0(serializationSize, uint32_t());
    MOCK_METHOD0(publisherSlots, uint32_t());
    MOCK_METHOD0(subscriberSlots, uint32_t());
    MOCK_METHOD0(maxSlots, uint32_t());
    MOCK_METHOD0(field, Mock_ServiceInterfaceField*());
};

class Mock_EventGroupId
{
public:
    MOCK_METHOD0(eventId, uint32_t());
};

class Mock_EventGroup
{
public:
    MOCK_METHOD0(groupId, uint32_t());
    MOCK_METHOD0(eventIds, flatbuffers::Vector<flatbuffers::Offset<Mock_EventGroupId>>*());
};

class Mock_ServiceInterfaceElementSecureComConfig
{
public:
    MOCK_METHOD0(ruleContextKey, std::string*());
    MOCK_METHOD0(freshnessValueId, uint32_t());
    MOCK_METHOD0(dataId, uint32_t());
    MOCK_METHOD0(event, Mock_SomeipEventDeployment*());
};

class Mock_ComSecOcToCryptoKeySlotMapping
{
public:
    MOCK_METHOD0(ruleContextKey, std::string*());
    MOCK_METHOD0(serviceElementSecureComConfig, Mock_ServiceInterfaceElementSecureComConfig*());
};

class Mock_SecOcSecureComProps
{
public:
    MOCK_CONST_METHOD0(authAlgorithm, std::string*());
    MOCK_CONST_METHOD0(authInfoTxLength, uint32_t());
    MOCK_CONST_METHOD0(freshnessValueLength, uint32_t());
    MOCK_CONST_METHOD0(freshnessValueTxLength, uint32_t());
    MOCK_CONST_METHOD0(authenticationBuildAttempts, uint32_t());
    MOCK_CONST_METHOD0(authenticationRetries, uint32_t());
};

class Mock_SomeipServiceInterfaceDeployment
{
public:
    MOCK_METHOD0(serviceInterfaceId, uint32_t());
    MOCK_METHOD0(majorVersion, uint32_t());
    MOCK_METHOD0(minorVersion, uint32_t());
    MOCK_METHOD0(eventDeployments, flatbuffers::Vector<flatbuffers::Offset<Mock_SomeipEventDeployment>>*());
    MOCK_METHOD0(methodDeployments, flatbuffers::Vector<flatbuffers::Offset<Mock_SomeipMethodDeployment>>*());
    MOCK_METHOD0(fieldDeployments, flatbuffers::Vector<flatbuffers::Offset<Mock_SomeipFieldDeployment>>*());
    MOCK_METHOD0(shortName, std::string*());
    MOCK_METHOD0(eventGroups, flatbuffers::Vector<flatbuffers::Offset<Mock_EventGroup>>*());
};

class Mock_SomeipServiceVersion
{
public:
    MOCK_METHOD0(ruleContextKey, std::string*());
    MOCK_METHOD0(majorVersion, uint32_t());
    MOCK_METHOD0(minorVersion, uint32_t());
};

class Mock_SomeipServiceInstance
{
public:
    MOCK_METHOD0(ruleContextKey, std::string*());
    MOCK_METHOD0(isProvider, bool());
    MOCK_METHOD0(serviceInstanceId, uint32_t());
    MOCK_METHOD0(requiredMinorVersion, uint32_t());
    MOCK_METHOD0(serviceInterfaceDeployment, Mock_SomeipServiceInterfaceDeployment*());
    MOCK_METHOD0(elementSecOcConfigs,
                 flatbuffers::Vector<flatbuffers::Offset<Mock_ServiceInterfaceElementSecureComConfig>>*());
};

class Mock_ServiceInstanceRef
{
public:
    MOCK_METHOD0(serviceInstance, Mock_SomeipServiceInstance*());
};

class Mock_ISignalTriggering
{
public:
    MOCK_METHOD0(ruleContextKey, std::string*());
};

class Mock_SignalBasedEventElementToISignalTriggeringMapping
{
public:
    MOCK_METHOD0(iSignalTriggering, Mock_ISignalTriggering*());
    MOCK_METHOD0(event, Mock_ServiceInterfaceEvent*());
};

class Mock_ServiceInstanceToSignalMapping
{
public:
    MOCK_METHOD0(serviceInstance, Mock_SomeipServiceInstance*());
    MOCK_METHOD0(signalBasedMappings,
                 flatbuffers::Vector<flatbuffers::Offset<Mock_SignalBasedEventElementToISignalTriggeringMapping>>*());
};

class Mock_SomeipServiceInstanceToMachineMapping
{
public:
    MOCK_METHOD0(secureTcp, Mock_SecOcSecureComProps*());
    MOCK_METHOD0(secureUdp, Mock_SecOcSecureComProps*());
    MOCK_METHOD0(serviceInstances, flatbuffers::Vector<flatbuffers::Offset<Mock_ServiceInstanceRef>>*());
};

class Mock_ISignalTriggeringRef
{
public:
    MOCK_METHOD0(iSignalTriggering, Mock_ISignalTriggering*());
};

class Mock_PduTriggering
{
public:
    MOCK_METHOD0(iSignalTriggeringsRefs, flatbuffers::Vector<flatbuffers::Offset<Mock_ISignalTriggeringRef>>*());
};

class Mock_SecuredIPdu
{
public:
    MOCK_METHOD0(authInfoTxLength, uint32_t());
    MOCK_METHOD0(freshnessValueLength, uint32_t());
    MOCK_METHOD0(freshnessValueTxLength, uint32_t());
    MOCK_METHOD0(dataId, uint32_t());
    MOCK_METHOD0(freshnessValueId, uint32_t());
    MOCK_METHOD0(authenticationBuildAttempts, uint32_t());
    MOCK_METHOD0(authenticationRetries, uint32_t());
    MOCK_METHOD0(payload, Mock_PduTriggering*());
};

class Mock_COMEcuCfg
{
public:
    MOCK_CONST_METHOD0(ComSecOcToCryptoKeySlotMappings,
                       flatbuffers::Vector<flatbuffers::Offset<Mock_ComSecOcToCryptoKeySlotMapping>>*());
    MOCK_CONST_METHOD0(SomeipServiceInstances, flatbuffers::Vector<flatbuffers::Offset<Mock_SomeipServiceInstance>>*());
    MOCK_CONST_METHOD0(SomeipServiceInstanceToMachineMappings,
                       flatbuffers::Vector<flatbuffers::Offset<Mock_SomeipServiceInstanceToMachineMapping>>*());
    MOCK_CONST_METHOD0(ServiceInstanceToSignalMappings,
                       flatbuffers::Vector<flatbuffers::Offset<Mock_ServiceInstanceToSignalMapping>>*());
    MOCK_CONST_METHOD0(SecuredIPdus, flatbuffers::Vector<flatbuffers::Offset<Mock_SecuredIPdu>>*());
};

} // namespace testing
} // namespace COMFlatBuffer

#endif // MOCK_FLATBUFFERS_GENERATED_COMFLATCFG_COMFLATBUFFER_H_
