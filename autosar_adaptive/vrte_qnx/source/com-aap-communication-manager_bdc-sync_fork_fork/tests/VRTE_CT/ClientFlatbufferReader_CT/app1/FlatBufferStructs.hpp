//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// © 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef FLAT_BUFFER_STRUCTS_HPP
#define FLAT_BUFFER_STRUCTS_HPP

#include "COMClientFlatBuffer/comclient_flatcfg_generated.h"

#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#define CHECK_1(MEMBER) (MEMBER == other.MEMBER())
#define CHECK_2(MEMBER, ...) CHECK_1(MEMBER) && CHECK_1(__VA_ARGS__)
#define CHECK_3(MEMBER, ...) CHECK_1(MEMBER) && CHECK_2(__VA_ARGS__)
#define CHECK_4(MEMBER, ...) CHECK_1(MEMBER) && CHECK_3(__VA_ARGS__)

static constexpr bool DEBUG_ON = false;

#define DEBUG_1(MEMBER)                                                                                           \
    if (DEBUG_ON)                                                                                                 \
    {                                                                                                             \
        std::cout << " > " << other.ruleContextKey()->str() << " " #MEMBER " " << static_cast<int>(MEMBER) << " " \
                  << static_cast<int>(other.MEMBER()) << " is same: " << (MEMBER == other.MEMBER()) << std::endl; \
    }

#define DEBUG_2(MEMBER, ...) DEBUG_1(MEMBER) DEBUG_1(__VA_ARGS__)
#define DEBUG_3(MEMBER, ...) DEBUG_1(MEMBER) DEBUG_2(__VA_ARGS__)
#define DEBUG_4(MEMBER, ...) DEBUG_1(MEMBER) DEBUG_3(__VA_ARGS__)

template<typename ExpectedT, typename FlatbufferT, typename Comparator>
bool compare(const ExpectedT& expectedContainer, const FlatbufferT& flatContainer, Comparator comp)
{
    uint32_t expectedCount = 0;
    if (flatContainer)
    {
        for (const auto& flatValue : *flatContainer)
        {
            bool found = false;
            for (const auto& expectedValue : expectedContainer)
            {
                if (comp(expectedValue, *flatValue))
                {
                    found = true;
                    expectedCount++;
                    break;
                }
            }
            if (!found)
            {
                return false;
            }
        }
    }
    return expectedCount == expectedContainer.size();
}

auto componentCompare = [](auto& expectedValue, auto& flatValue) {
    return expectedValue.name == flatValue.name()->str() && expectedValue == flatValue;
};

auto e2eCompare = [](auto& expectedValue, auto& flatValue) {
    return expectedValue.componentId == flatValue.componentId() && expectedValue == flatValue;
};

auto blackListCompare = [](auto& expectedValue, auto& flatValue) { return expectedValue == flatValue.minorVersion(); };

auto iSignalCompare = [](auto& expectedValue, auto& flatValue) {
    return expectedValue.name == flatValue.iSignal()->name()->str() && expectedValue == *(flatValue.iSignal());
};

auto triggerCompare = [](auto& expectedValue, auto& flatValue) {
    return expectedValue.ruleContextKey == flatValue.ruleContextKey()->str() && expectedValue == flatValue;
};

struct SomeipEvent
{
    std::string name;
    uint16_t id;
    uint32_t maxSerializationSize;
    uint32_t maxPublisherSlots;
    uint32_t maxSubscriberSlots;
    COMCLIENTFlatBuffer::TransportLayerProtocolEnum transportProtocol;
    uint32_t segmentLength;
    bool sessionHandling;
    bool signalBased;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        DEBUG_4(id, maxSerializationSize, maxPublisherSlots, maxSubscriberSlots);
        DEBUG_4(transportProtocol, segmentLength, sessionHandling, signalBased);
        return name == other.name()->str() && CHECK_4(id, maxSerializationSize, maxPublisherSlots, maxSubscriberSlots)
               && CHECK_4(transportProtocol, segmentLength, sessionHandling, signalBased);
    }
};

struct IpcEvent
{
    std::string name;
    uint16_t id;
    uint32_t maxSerializationSize;
    uint32_t maxPublisherSlots;
    uint32_t maxSubscriberSlots;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        DEBUG_4(id, maxSerializationSize, maxPublisherSlots, maxSubscriberSlots);
        return name == other.name()->str() && CHECK_4(id, maxSerializationSize, maxPublisherSlots, maxSubscriberSlots);
    }
};

struct SomeipMethod
{
    std::string name;
    uint16_t id;
    uint32_t requestMaxSerializationSize;
    uint32_t responseMaxSerializationSize;
    uint32_t maxSlots;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        DEBUG_4(id, requestMaxSerializationSize, responseMaxSerializationSize, maxSlots);
        return name == other.name()->str()
               && CHECK_4(id, requestMaxSerializationSize, responseMaxSerializationSize, maxSlots);
    }
};

using IpcMethod = SomeipMethod;

struct SomeipField
{
    std::string name;
    bool hasNotifier;
    bool hasGetter;
    bool hasSetter;

    SomeipEvent notifier;
    SomeipMethod setter;
    SomeipMethod getter;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        DEBUG_3(hasNotifier, hasGetter, hasSetter);
        bool isSame = name == other.name()->str() && CHECK_3(hasNotifier, hasGetter, hasSetter);
        if (!isSame)
        {
            return false;
        }
        if (hasNotifier)
        {
            isSame = isSame && (notifier == *(other.notifier()));
        }
        if (hasGetter)
        {
            isSame = isSame && (getter == *(other.getter()));
        }
        if (hasSetter)
        {
            isSame = isSame && (setter == *(other.setter()));
        }
        return isSame;
    }
};

struct IpcField
{
    std::string name;
    bool hasNotifier;
    bool hasGetter;
    bool hasSetter;

    IpcEvent notifier;
    IpcMethod setter;
    IpcMethod getter;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        DEBUG_3(hasNotifier, hasGetter, hasSetter);
        bool isSame = name == other.name()->str() && CHECK_3(hasNotifier, hasGetter, hasSetter);
        if (!isSame)
        {
            return false;
        }
        if (hasNotifier)
        {
            isSame = isSame && (notifier == *(other.notifier()));
        }
        if (hasGetter)
        {
            isSame = isSame && (getter == *(other.getter()));
        }
        if (hasSetter)
        {
            isSame = isSame && (setter == *(other.setter()));
        }
        return isSame;
    }
};

struct SomeipDeployment
{
    uint16_t serviceId;
    uint8_t majorVersion;
    uint32_t minorVersion;

    std::vector<SomeipEvent> events;
    std::vector<SomeipMethod> methods;
    std::vector<SomeipField> fields;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        return CHECK_3(serviceId, majorVersion, minorVersion) && compare(events, other.events(), componentCompare)
               && compare(methods, other.methods(), componentCompare)
               && compare(fields, other.fields(), componentCompare);
    }
};

struct IpcDeployment
{
    uint16_t serviceId;
    uint8_t majorVersion;
    uint32_t minorVersion;

    std::vector<IpcEvent> events;
    std::vector<IpcMethod> methods;
    std::vector<IpcField> fields;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other)
    {
        return CHECK_3(serviceId, majorVersion, minorVersion) && compare(events, other.events(), componentCompare)
               && compare(methods, other.methods(), componentCompare)
               && compare(fields, other.fields(), componentCompare);
    }
};

struct E2EProfileConfig
{
    std::string profileName;
    bool clearFromValidToInvalid;
    uint32_t maxDeltaCounter;
    COMCLIENTFlatBuffer::DataIdModeEnum dataIdMode;
    uint8_t maxErrorStateInit;
    uint8_t maxErrorStateInvalid;
    uint8_t maxErrorStateValid;
    uint8_t minOkStateInit;
    uint8_t minOkStateInvalid;
    uint8_t minOkStateValid;
    uint8_t windowSizeInit;
    uint8_t windowSizeInvalid;
    uint8_t windowSizeValid;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        DEBUG_4(clearFromValidToInvalid, maxDeltaCounter, dataIdMode, maxErrorStateInit);
        DEBUG_4(maxErrorStateInvalid, maxErrorStateValid, minOkStateInit, minOkStateInvalid);
        DEBUG_4(minOkStateValid, windowSizeInit, windowSizeInvalid, windowSizeValid);
        return profileName == other.profileName()->str()
               && CHECK_4(clearFromValidToInvalid, maxDeltaCounter, dataIdMode, maxErrorStateInit)
               && CHECK_4(maxErrorStateInvalid, maxErrorStateValid, minOkStateInit, minOkStateInvalid)
               && CHECK_4(minOkStateValid, windowSizeInit, windowSizeInvalid, windowSizeValid);
    }
};

struct E2EProtectionProps
{
    uint16_t componentId;
    uint32_t dataId;
    uint32_t minDataLength;
    uint32_t maxDataLength;
    uint32_t dataLength;
    uint32_t sourceId;
    E2EProfileConfig profileConfig;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        DEBUG_4(dataId, minDataLength, maxDataLength, dataLength);
        DEBUG_2(sourceId, componentId);
        return profileConfig == *other.profileConfig() && CHECK_4(dataId, minDataLength, maxDataLength, dataLength)
               && CHECK_2(sourceId, componentId);
    }
};

struct ISignalIPdu
{
    uint32_t length;
    uint8_t unusedBitPattern;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        DEBUG_2(length, unusedBitPattern);
        return CHECK_2(length, unusedBitPattern);
    }
};

struct ISignalIPduMapping
{
    COMCLIENTFlatBuffer::ByteOrderEnum packingByteOrder;
    uint32_t startPosition;
    ISignalIPdu iSignalIPdu;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        DEBUG_2(packingByteOrder, startPosition);
        return CHECK_2(packingByteOrder, startPosition) && iSignalIPdu == *other.iSignalIPdu();
    }
};

struct ISignal
{
    std::string name;
    COMCLIENTFlatBuffer::ISignalTypeEnum type;
    uint32_t length;
    ISignalIPduMapping iSignalIPduMapping;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        DEBUG_2(type, length);
        return CHECK_2(type, length) && name == other.name()->str()
               && iSignalIPduMapping == *other.iSignalIPduMapping();
    }
};

struct ISignalGroup
{
    std::vector<ISignal> iSignals;
    std::vector<E2EProtectionProps> s2sProtectionProps;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        return compare(iSignals, other.iSignals(), iSignalCompare)
               && compare(s2sProtectionProps, other.s2sProtectionProps(), e2eCompare);
    }
};

struct ISignalTriggering
{
    bool hasISignal;
    bool hasISignalGroup;
    ISignal iSignal;
    ISignalGroup iSignalGroup;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        if (hasISignal != (other.iSignal() != nullptr))
        {
            return false;
        }
        if (hasISignalGroup != (other.iSignalGroup() != nullptr))
        {
            return false;
        }
        if (other.iSignal() && !(iSignal == *other.iSignal()))
        {
            return false;
        }
        if (other.iSignalGroup() && !(iSignalGroup == *other.iSignalGroup()))
        {
            return false;
        }

        return true;
    }
};

struct SignalTriggeringToEventMap
{
    std::string ruleContextKey;
    std::string eventName;
    ISignalTriggering iSignalTrigerring;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        return eventName == other.eventName()->str() && iSignalTrigerring == *other.iSignalTrigerring();
    }
};

struct ProvidedSomeipInstance
{
    std::string name;
    uint16_t instanceId;
    SomeipDeployment deployment;
    std::vector<E2EProtectionProps> eventProtectionProps;
    std::vector<E2EProtectionProps> methodProtectionProps;
    std::vector<SignalTriggeringToEventMap> signalTriggeringToEventMap;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        return name == other.name()->str() && instanceId == other.instanceId() && deployment == *other.deployment()
               && compare(eventProtectionProps, other.eventProtectionProps(), e2eCompare)
               && compare(methodProtectionProps, other.methodProtectionProps(), e2eCompare)
               && compare(signalTriggeringToEventMap, other.signalTriggeringToEventMap(), triggerCompare);
    }
};

struct ProvidedIpcInstance
{
    std::string name;
    uint16_t instanceId;
    IpcDeployment deployment;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other)
    {
        return name == other.name()->str() && instanceId == other.instanceId() && deployment == *other.deployment();
    }
};

struct RequiredSomeipInstance
{
    std::string name;
    uint16_t instanceId;
    uint32_t requiredMinVersion;
    bool minimumMinorVersionFlag;
    SomeipDeployment deployment;
    std::vector<uint32_t> blacklistVersions;
    std::vector<E2EProtectionProps> eventProtectionProps;
    std::vector<E2EProtectionProps> methodProtectionProps;
    std::vector<SignalTriggeringToEventMap> signalTriggeringToEventMap;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other) const
    {
        return name == other.name()->str() && CHECK_3(instanceId, requiredMinVersion, minimumMinorVersionFlag)
               && deployment == *other.deployment()
               && compare(blacklistVersions, other.blacklistVersions(), blackListCompare)
               && compare(eventProtectionProps, other.eventProtectionProps(), e2eCompare)
               && compare(methodProtectionProps, other.methodProtectionProps(), e2eCompare)
               && compare(signalTriggeringToEventMap, other.signalTriggeringToEventMap(), triggerCompare);
    }
};

struct RequiredIpcInstance
{
    std::string name;
    uint16_t instanceId;
    uint32_t requiredMinVersion;
    bool minimumMinorVersionFlag;
    IpcDeployment deployment;
    std::vector<uint32_t> blacklistVersions;

    template<typename FlatbufferT>
    bool operator==(const FlatbufferT& other)
    {
        return name == other.name()->str() && CHECK_3(instanceId, requiredMinVersion, minimumMinorVersionFlag)
               && deployment == *other.deployment()
               && compare(blacklistVersions, other.blacklistVersions(), blackListCompare);
    }
};

#endif
