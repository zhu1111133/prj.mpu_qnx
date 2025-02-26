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
#ifndef MOCK_FLATBUFFERS_GENERATED_COMCLIENTFLATCFG_COMCLIENTFLATBUFFER_H_
#define MOCK_FLATBUFFERS_GENERATED_COMCLIENTFLATCFG_COMCLIENTFLATBUFFER_H_
#include "stubs/flatbuffers/flatbuffers.h"

#include <cstdint>
#include <gmock/gmock.h>
#include <stdint.h>

namespace COMCLIENTFlatBuffer
{
namespace testing
{
class Mock_COMCLIENTEcuCfg;
class Mock_SomeipDeployment;
class Mock_IpcDeployment;
class Mock_ProvidedSomeipInstance;
class Mock_ProvidedIpcInstance;
class Mock_RequiredSomeipInstance;
class Mock_RequiredIpcInstance;
class Mock_SomeipEvent;
class Mock_IpcEvent;
class Mock_SomeipMethod;
class Mock_IpcMethod;
class Mock_SomeipField;
class Mock_IpcField;
class Mock_BlacklistVersion;
class Mock_E2EProtectionProps;
class Mock_E2EProfileConfig;
class Mock_SignalTriggeringToEventMap;
class Mock_ISignalTriggering;
class Mock_ISignal;
class Mock_ISignalRefs;
class Mock_ISignalGroup;
class Mock_ISignalIPdu;
class Mock_ISignalIPduMapping;
class Mock_InstanceSpecifier;

enum class Mock_TransportLayerProtocolEnum : int8_t
{
    Udp = 0,
    Tcp = 1
};

enum class Mock_DataIdModeEnum : int8_t
{
    All16Bit        = 0,
    Alternating8Bit = 1,
    Lower8Bit       = 2,
    Lower12Bit      = 3
};

enum class Mock_ISignalTypeEnum : int8_t
{
    Primitive = 0,
    Array     = 1
};

enum class Mock_ByteOrderEnum : int8_t
{
    MostSignificantByteFirst = 0,
    MostSignificantByteLast  = 1,
    Opaque                   = 2
};

enum class Mock_DeploymentType : int8_t
{
    IPC    = 0,
    SOMEIP = 1
};

class Mock_COMCLIENTEcuCfg
{
public:
    MOCK_METHOD(flatbuffers::String*, functionCluster, (), (const));
    MOCK_METHOD(int32_t, versionMajor, (), (const));
    MOCK_METHOD(int32_t, versionMinor, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_SomeipDeployment>>*, someipDeployments, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_IpcDeployment>>*, ipcDeployments, (), (const));
    MOCK_METHOD(const flatbuffers::Vector<flatbuffers::Offset<Mock_ProvidedSomeipInstance>>*,
                providedSomeipInstances,
                (),
                (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_ProvidedIpcInstance>>*, providedIpcInstances, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_RequiredSomeipInstance>>*,
                requiredSomeipInstances,
                (),
                (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_RequiredIpcInstance>>*, requiredIpcInstances, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_SomeipEvent>>*, fieldSomeipNotifiers, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_IpcEvent>>*, fieldIpcNotifiers, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_SomeipMethod>>*, fieldSomeipMethods, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_IpcMethod>>*, fieldIpcMethods, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_E2EProfileConfig>>*, e2eProfileConfigs, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_ISignalTriggering>>*, iSignalTriggerings, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_ISignal>>*, iSignals, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_ISignalGroup>>*, iSignalGroups, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_ISignalIPdu>>*, iSignalIPdus, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_ISignalIPduMapping>>*, iSignalIPduMappings, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_InstanceSpecifier>>*, instanceSpecifiers, (), (const));
    MOCK_METHOD(uint8_t, threadPoolSize, (), (const));
};

class Mock_SomeipDeployment
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, serviceInterfaceName, (), (const));
    MOCK_METHOD(uint16_t, serviceId, (), (const));
    MOCK_METHOD(uint8_t, majorVersion, (), (const));
    MOCK_METHOD(uint32_t, minorVersion, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_SomeipEvent>>*, events, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_SomeipMethod>>*, methods, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_SomeipField>>*, fields, (), (const));
};

class Mock_IpcDeployment
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, serviceInterfaceName, (), (const));
    MOCK_METHOD(uint16_t, serviceId, (), (const));
    MOCK_METHOD(uint8_t, majorVersion, (), (const));
    MOCK_METHOD(uint32_t, minorVersion, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_IpcEvent>>*, events, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_IpcMethod>>*, methods, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_IpcField>>*, fields, (), (const));
};

class Mock_ProvidedSomeipInstance
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, name, (), (const));
    MOCK_METHOD(uint32_t, instanceId, (), (const));
    MOCK_METHOD(Mock_SomeipDeployment*, deployment, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_E2EProtectionProps>>*, eventProtectionProps, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_E2EProtectionProps>>*, methodProtectionProps, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_SignalTriggeringToEventMap>>*,
                signalTriggeringToEventMap,
                (),
                (const));
};

class Mock_ProvidedIpcInstance
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, name, (), (const));
    MOCK_METHOD(uint32_t, instanceId, (), (const));
    MOCK_METHOD(Mock_IpcDeployment*, deployment, (), (const));
};

class Mock_RequiredSomeipInstance
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, name, (), (const));
    MOCK_METHOD(uint32_t, instanceId, (), (const));
    MOCK_METHOD(uint32_t, requiredMinVersion, (), (const));
    MOCK_METHOD(bool, minimumMinorVersionFlag, (), (const));
    MOCK_METHOD(Mock_SomeipDeployment*, deployment, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_BlacklistVersion>>*, blacklistVersions, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_E2EProtectionProps>>*, eventProtectionProps, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_E2EProtectionProps>>*, methodProtectionProps, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_SignalTriggeringToEventMap>>*,
                signalTriggeringToEventMap,
                (),
                (const));
};

class Mock_RequiredIpcInstance
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, name, (), (const));
    MOCK_METHOD(uint32_t, instanceId, (), (const));
    MOCK_METHOD(uint32_t, requiredMinVersion, (), (const));
    MOCK_METHOD(bool, minimumMinorVersionFlag, (), (const));
    MOCK_METHOD(Mock_IpcDeployment*, deployment, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_BlacklistVersion>>*, blacklistVersions, (), (const));
};

class Mock_SomeipEvent
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, name, (), (const));
    MOCK_METHOD(uint16_t, id, (), (const));
    MOCK_METHOD(uint32_t, maxSerializationSize, (), (const));
    MOCK_METHOD(uint32_t, maxPublisherSlots, (), (const));
    MOCK_METHOD(uint32_t, maxSubscriberSlots, (), (const));
    MOCK_METHOD(Mock_TransportLayerProtocolEnum, transportProtocol, (), (const));
    MOCK_METHOD(uint32_t, segmentLength, (), (const));
    MOCK_METHOD(bool, sessionHandling, (), (const));
    MOCK_METHOD(bool, signalBased, (), (const));
};

class Mock_IpcEvent
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, name, (), (const));
    MOCK_METHOD(uint16_t, id, (), (const));
    MOCK_METHOD(uint32_t, maxSerializationSize, (), (const));
    MOCK_METHOD(uint32_t, maxPublisherSlots, (), (const));
    MOCK_METHOD(uint32_t, maxSubscriberSlots, (), (const));
};

class Mock_SomeipMethod
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, name, (), (const));
    MOCK_METHOD(uint16_t, id, (), (const));
    MOCK_METHOD(uint32_t, requestMaxSerializationSize, (), (const));
    MOCK_METHOD(uint32_t, responseMaxSerializationSize, (), (const));
    MOCK_METHOD(uint32_t, maxSlots, (), (const));
};

class Mock_IpcMethod
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, name, (), (const));
    MOCK_METHOD(uint16_t, id, (), (const));
    MOCK_METHOD(uint32_t, requestMaxSerializationSize, (), (const));
    MOCK_METHOD(uint32_t, responseMaxSerializationSize, (), (const));
    MOCK_METHOD(uint32_t, maxSlots, (), (const));
};

class Mock_SomeipField
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, name, (), (const));
    MOCK_METHOD(bool, hasNotifier, (), (const));
    MOCK_METHOD(bool, hasGetter, (), (const));
    MOCK_METHOD(bool, hasSetter, (), (const));
    MOCK_METHOD(Mock_SomeipEvent*, notifier, (), (const));
    MOCK_METHOD(Mock_SomeipMethod*, setter, (), (const));
    MOCK_METHOD(Mock_SomeipMethod*, getter, (), (const));
};

class Mock_IpcField
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, name, (), (const));
    MOCK_METHOD(bool, hasNotifier, (), (const));
    MOCK_METHOD(bool, hasGetter, (), (const));
    MOCK_METHOD(bool, hasSetter, (), (const));
    MOCK_METHOD(Mock_IpcEvent*, notifier, (), (const));
    MOCK_METHOD(Mock_IpcMethod*, setter, (), (const));
    MOCK_METHOD(Mock_IpcMethod*, getter, (), (const));
};

class Mock_BlacklistVersion
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(uint32_t, minorVersion, (), (const));
};

class Mock_E2EProtectionProps
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(uint32_t, dataId, (), (const));
    MOCK_METHOD(uint32_t, minDataLength, (), (const));
    MOCK_METHOD(uint32_t, maxDataLength, (), (const));
    MOCK_METHOD(uint32_t, dataLength, (), (const));
    MOCK_METHOD(uint32_t, sourceId, (), (const));
    MOCK_METHOD(Mock_E2EProfileConfig*, profileConfig, (), (const));
    MOCK_METHOD(uint16_t, componentId, (), (const));
};

class Mock_E2EProfileConfig
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, profileName, (), (const));
    MOCK_METHOD(bool, clearFromValidToInvalid, (), (const));
    MOCK_METHOD(uint32_t, maxDeltaCounter, (), (const));
    MOCK_METHOD(Mock_DataIdModeEnum, dataIdMode, (), (const));
    MOCK_METHOD(uint8_t, maxErrorStateInit, (), (const));
    MOCK_METHOD(uint8_t, maxErrorStateInvalid, (), (const));
    MOCK_METHOD(uint8_t, maxErrorStateValid, (), (const));
    MOCK_METHOD(uint8_t, minOkStateInit, (), (const));
    MOCK_METHOD(uint8_t, minOkStateInvalid, (), (const));
    MOCK_METHOD(uint8_t, minOkStateValid, (), (const));
    MOCK_METHOD(uint8_t, windowSizeInit, (), (const));
    MOCK_METHOD(uint8_t, windowSizeInvalid, (), (const));
    MOCK_METHOD(uint8_t, windowSizeValid, (), (const));
};

class Mock_SignalTriggeringToEventMap
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(Mock_ISignalTriggering*, iSignalTrigerring, (), (const));
    MOCK_METHOD(flatbuffers::String*, eventName, (), (const));
};

class Mock_ISignalTriggering
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(Mock_ISignal*, iSignal, (), (const));
    MOCK_METHOD(Mock_ISignalGroup*, iSignalGroup, (), (const));
};

class Mock_ISignal
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::String*, name, (), (const));
    MOCK_METHOD(Mock_ISignalTypeEnum, type, (), (const));
    MOCK_METHOD(uint32_t, length, (), (const));
    MOCK_METHOD(Mock_ISignalIPduMapping*, iSignalIPduMapping, (), (const));
    MOCK_METHOD(Mock_ISignal*, iSignal, (), (const));
};

class Mock_ISignalRefs
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(Mock_ISignal*, iSignal, (), (const));
};

class Mock_ISignalGroup
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_ISignalRefs>>*, iSignals, (), (const));
    MOCK_METHOD(flatbuffers::Vector<flatbuffers::Offset<Mock_E2EProtectionProps>>*, s2sProtectionProps, (), (const));
    MOCK_METHOD(uint32_t, length, (), (const));
};

class Mock_ISignalIPdu
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(uint32_t, length, (), (const));
    MOCK_METHOD(uint8_t, unusedBitPattern, (), (const));
};

class Mock_ISignalIPduMapping
{
public:
    MOCK_METHOD(flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(Mock_ByteOrderEnum, packingByteOrder, (), (const));
    MOCK_METHOD(uint32_t, startPosition, (), (const));
    MOCK_METHOD(Mock_ISignalIPdu*, iSignalIPdu, (), (const));
};

class Mock_InstanceSpecifier
{
public:
    MOCK_METHOD(const flatbuffers::String*, ruleContextKey, (), (const));
    MOCK_METHOD(const flatbuffers::String*, name, (), (const));
    MOCK_METHOD(uint32_t, instanceId, (), (const));
    MOCK_METHOD(uint16_t, serviceId, (), (const));
    MOCK_METHOD(Mock_DeploymentType, deploymentType, (), (const));
};

} // namespace testing
} // namespace COMCLIENTFlatBuffer

#endif // MOCK_FLATBUFFERS_GENERATED_COMCLIENTFLATCFG_COMCLIENTFLATBUFFER_H_
