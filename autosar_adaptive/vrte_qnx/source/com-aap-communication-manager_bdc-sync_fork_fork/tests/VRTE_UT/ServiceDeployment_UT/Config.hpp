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
#ifndef COM_SERVICE_DEPLOYMENT_UT_CONFIG_HPP
#define COM_SERVICE_DEPLOYMENT_UT_CONFIG_HPP

#include "config/Service.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com::config;

static flatbuffers::String defaultName = "defaultName";
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::BlacklistVersion>> defaultBlacklist(0);

static ProvidedInstance providedIpcInstance;
static RequiredInstance requiredIpcInstance;
static ipc::ProvidedServiceInstance providedIpcServiceInstance;
static ipc::RequiredServiceInstance requiredIpcServiceInstance;
static COMCLIENTFlatBuffer::IpcDeployment ipcDeployment;
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::IpcEvent>> ipcEvents(2);
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::IpcMethod>> ipcMethods(2);
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::IpcField>> ipcFields(5);

static ProvidedInstance providedImplicitInstance;
static RequiredInstance requiredImplicitInstance;
static ProvidedInstance providedImplicitInstance32b;
static RequiredInstance requiredImplicitInstance32b;

// clang-format off
static implicit::Event implicitEvents[]
{
    {
        "MyEvent",
        0U,
        1234U,
        20U,
        20U
    },
    {
        "MyEventSerialized",
        0U,
        1234U,
        20U,
        20U
    }
};

static implicit::Method implicitMethods[]
{
    {
        "MyMethod",
        1U,
        1234U,
        5678U,
        20U,
    },
    {
        "MyMethodFireForget",
        1U,
        1234U,
        5678U,
        20U,
    },
};

static implicit::Field implicitFields[]
{
    {
        "MyField",
        true,
        true,
        true,
        {"MyGetter", 2, 1024, 1024, 20},
        {"MySetter", 3, 1024, 1024, 20},
        {"MyNotifier", 1, 1234, 20, 20}
    },
    {
        "MyFieldNoSetter",
        true,
        false,
        true,
        {"MyGetter", 2, 1024, 1024, 20},
        {},
        {"MyNotifier", 1, 1234, 20, 20}
    },
    {
        "MyFieldNoGetter",
        false,
        true,
        true,
        {},
        {"MySetter", 3, 1024, 1024, 20},
        {"MyNotifier", 1, 1234, 20, 20}
    },
    {
        "MyFieldJustNotifier",
        false,
        false,
        true,
        {},
        {},
        {"MyNotifier", 1, 1234, 20, 20}
    },
    {
        "MyFieldNone",
        false,
        false,
        false,
        {},
        {},
        {}
    }
};

static implicit::Deployment implicitDeployment
{
    "implicitDeployment",
    11U,
    implicitEvents,
    implicitMethods,
    implicitFields
};

static implicit::ProvidedServiceInstance providedImplicitServiceInstance
{
    &implicitDeployment,
    3U
};

static implicit::RequiredServiceInstance requiredImplicitServiceInstance
{
    &implicitDeployment,
    3U
};

static implicit::ProvidedServiceInstance providedImplicitServiceInstance32b
{
    &implicitDeployment,
    65536U
};

static implicit::RequiredServiceInstance requiredImplicitServiceInstance32b
{
    &implicitDeployment,
    65536U
};
// clang-format on

static ProvidedInstance providedSomeipInstance;
static RequiredInstance requiredSomeipInstance;
static someip::ProvidedServiceInstance providedSomeipServiceInstance;
static someip::RequiredServiceInstance requiredSomeipServiceInstance;
static COMCLIENTFlatBuffer::SomeipDeployment someipDeployment;
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::E2EProtectionProps>> eventProtectionProps(0);
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::E2EProtectionProps>> methodProtectionProps(0);
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SignalTriggeringToEventMap>> signalTriggeringToEventMap(0);
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SomeipEvent>> someipEvents(2);
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SomeipMethod>> someipMethods(2);
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SomeipField>> someipFields(5);

static inline void commonExpects()
{
    // IPC deployment
    {
        EXPECT_CALL(ipcDeployment, serviceInterfaceName).Times(AnyNumber()).WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(ipcDeployment, serviceId).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(ipcDeployment, majorVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
        EXPECT_CALL(ipcDeployment, minorVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(ipcDeployment, events).Times(AnyNumber()).WillRepeatedly(Return(&ipcEvents));
        EXPECT_CALL(ipcDeployment, methods).Times(AnyNumber()).WillRepeatedly(Return(&ipcMethods));
        EXPECT_CALL(ipcDeployment, fields).Times(AnyNumber()).WillRepeatedly(Return(&ipcFields));
    }

    // Provided IPC
    {
        providedIpcInstance.emplace<const ipc::ProvidedServiceInstance*>(&providedIpcServiceInstance);

        EXPECT_CALL(providedIpcServiceInstance, name).Times(AnyNumber()).WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(providedIpcServiceInstance, instanceId).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(providedIpcServiceInstance, deployment).Times(AnyNumber()).WillRepeatedly(Return(&ipcDeployment));
    }

    // Required IPC
    {
        requiredIpcInstance.emplace<const ipc::RequiredServiceInstance*>(&requiredIpcServiceInstance);

        EXPECT_CALL(requiredIpcServiceInstance, name).Times(AnyNumber()).WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(requiredIpcServiceInstance, instanceId).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(requiredIpcServiceInstance, requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(requiredIpcServiceInstance, minimumMinorVersionFlag).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(requiredIpcServiceInstance, deployment).Times(AnyNumber()).WillRepeatedly(Return(&ipcDeployment));
        EXPECT_CALL(requiredIpcServiceInstance, blacklistVersions)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&defaultBlacklist));
    }

    // IPC Events
    {
        static flatbuffers::String event0Name = "MyEvent";
        EXPECT_CALL(*ipcEvents[0], name).Times(AnyNumber()).WillRepeatedly(Return(&event0Name));
        EXPECT_CALL(*ipcEvents[0], id).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(*ipcEvents[0], maxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(1234));
        EXPECT_CALL(*ipcEvents[0], maxPublisherSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
        EXPECT_CALL(*ipcEvents[0], maxSubscriberSlots).Times(AnyNumber()).WillRepeatedly(Return(20));

        static flatbuffers::String event1Name = "MyEventSerialized";
        EXPECT_CALL(*ipcEvents[1], name).Times(AnyNumber()).WillRepeatedly(Return(&event1Name));
        EXPECT_CALL(*ipcEvents[1], id).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(*ipcEvents[1], maxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(1234));
        EXPECT_CALL(*ipcEvents[1], maxPublisherSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
        EXPECT_CALL(*ipcEvents[1], maxSubscriberSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
    }

    // IPC Methods
    {
        static flatbuffers::String method0Name = "MyMethod";
        EXPECT_CALL(*ipcMethods[0], name).Times(AnyNumber()).WillRepeatedly(Return(&method0Name));
        EXPECT_CALL(*ipcMethods[0], id).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(*ipcMethods[0], requestMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(1234));
        EXPECT_CALL(*ipcMethods[0], responseMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(5678));
        EXPECT_CALL(*ipcMethods[0], maxSlots).Times(AnyNumber()).WillRepeatedly(Return(20));

        static flatbuffers::String method1Name = "MyMethodFireForget";
        EXPECT_CALL(*ipcMethods[1], name).Times(AnyNumber()).WillRepeatedly(Return(&method1Name));
        EXPECT_CALL(*ipcMethods[1], id).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(*ipcMethods[1], requestMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(1234));
        EXPECT_CALL(*ipcMethods[1], responseMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(5678));
        EXPECT_CALL(*ipcMethods[1], maxSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
    }

    // IPC Fields
    {
        static flatbuffers::String field0Name = "MyField";
        EXPECT_CALL(*ipcFields[0], name).Times(AnyNumber()).WillRepeatedly(Return(&field0Name));
        EXPECT_CALL(*ipcFields[0], hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*ipcFields[0], hasGetter).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*ipcFields[0], hasSetter).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*ipcFields[0], notifier).Times(AnyNumber()).WillRepeatedly(Return(ipcEvents[0]));
        EXPECT_CALL(*ipcFields[0], setter).Times(AnyNumber()).WillRepeatedly(Return(ipcMethods[0]));
        EXPECT_CALL(*ipcFields[0], getter).Times(AnyNumber()).WillRepeatedly(Return(ipcMethods[1]));

        static flatbuffers::String field1Name = "MyFieldNoSetter";
        EXPECT_CALL(*ipcFields[1], name).Times(AnyNumber()).WillRepeatedly(Return(&field1Name));
        EXPECT_CALL(*ipcFields[1], hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*ipcFields[1], hasGetter).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*ipcFields[1], hasSetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*ipcFields[1], notifier).Times(AnyNumber()).WillRepeatedly(Return(ipcEvents[0]));
        EXPECT_CALL(*ipcFields[1], setter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(*ipcFields[1], getter).Times(AnyNumber()).WillRepeatedly(Return(ipcMethods[1]));

        static flatbuffers::String field2Name = "MyFieldNoGetter";
        EXPECT_CALL(*ipcFields[2], name).Times(AnyNumber()).WillRepeatedly(Return(&field2Name));
        EXPECT_CALL(*ipcFields[2], hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*ipcFields[2], hasGetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*ipcFields[2], hasSetter).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*ipcFields[2], notifier).Times(AnyNumber()).WillRepeatedly(Return(ipcEvents[0]));
        EXPECT_CALL(*ipcFields[2], setter).Times(AnyNumber()).WillRepeatedly(Return(ipcMethods[0]));
        EXPECT_CALL(*ipcFields[2], getter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));

        static flatbuffers::String field3Name = "MyFieldJustNotifier";
        EXPECT_CALL(*ipcFields[3], name).Times(AnyNumber()).WillRepeatedly(Return(&field3Name));
        EXPECT_CALL(*ipcFields[3], hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*ipcFields[3], hasGetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*ipcFields[3], hasSetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*ipcFields[3], notifier).Times(AnyNumber()).WillRepeatedly(Return(ipcEvents[0]));
        EXPECT_CALL(*ipcFields[3], setter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(*ipcFields[3], getter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));

        static flatbuffers::String field4Name = "MyFieldNone";
        EXPECT_CALL(*ipcFields[4], name).Times(AnyNumber()).WillRepeatedly(Return(&field4Name));
        EXPECT_CALL(*ipcFields[4], hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*ipcFields[4], hasGetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*ipcFields[4], hasSetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*ipcFields[4], notifier).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(*ipcFields[4], setter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(*ipcFields[4], getter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    }

    // SOMEIP deployment
    {
        EXPECT_CALL(someipDeployment, serviceInterfaceName).Times(AnyNumber()).WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(someipDeployment, serviceId).Times(AnyNumber()).WillRepeatedly(Return(10));
        EXPECT_CALL(someipDeployment, majorVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
        EXPECT_CALL(someipDeployment, minorVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(someipDeployment, events).Times(AnyNumber()).WillRepeatedly(Return(&someipEvents));
        EXPECT_CALL(someipDeployment, methods).Times(AnyNumber()).WillRepeatedly(Return(&someipMethods));
        EXPECT_CALL(someipDeployment, fields).Times(AnyNumber()).WillRepeatedly(Return(&someipFields));
    }

    // Provided SOMEIP
    {
        providedSomeipInstance.emplace<const someip::ProvidedServiceInstance*>(&providedSomeipServiceInstance);

        EXPECT_CALL(providedSomeipServiceInstance, name).Times(AnyNumber()).WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(providedSomeipServiceInstance, instanceId).Times(AnyNumber()).WillRepeatedly(Return(2));
        EXPECT_CALL(providedSomeipServiceInstance, deployment)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&someipDeployment));
        EXPECT_CALL(providedSomeipServiceInstance, eventProtectionProps)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&eventProtectionProps));
        EXPECT_CALL(providedSomeipServiceInstance, methodProtectionProps)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&methodProtectionProps));
        EXPECT_CALL(providedSomeipServiceInstance, signalTriggeringToEventMap)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&signalTriggeringToEventMap));
    }

    // Required SOMEIP
    {
        requiredSomeipInstance.emplace<const someip::RequiredServiceInstance*>(&requiredSomeipServiceInstance);

        EXPECT_CALL(requiredSomeipServiceInstance, name).Times(AnyNumber()).WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(requiredSomeipServiceInstance, instanceId).Times(AnyNumber()).WillRepeatedly(Return(2));
        EXPECT_CALL(requiredSomeipServiceInstance, requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(requiredSomeipServiceInstance, minimumMinorVersionFlag)
            .Times(AnyNumber())
            .WillRepeatedly(Return(false));
        EXPECT_CALL(requiredSomeipServiceInstance, deployment)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&someipDeployment));
        EXPECT_CALL(requiredSomeipServiceInstance, blacklistVersions)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&defaultBlacklist));
        EXPECT_CALL(requiredSomeipServiceInstance, eventProtectionProps)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&eventProtectionProps));
        EXPECT_CALL(requiredSomeipServiceInstance, methodProtectionProps)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&methodProtectionProps));
        EXPECT_CALL(requiredSomeipServiceInstance, signalTriggeringToEventMap)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&signalTriggeringToEventMap));
    }

    // SOMEIP Events
    {
        static flatbuffers::String event0Name = "MyEvent";
        EXPECT_CALL(*someipEvents[0], name).Times(AnyNumber()).WillRepeatedly(Return(&event0Name));
        EXPECT_CALL(*someipEvents[0], id).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(*someipEvents[0], maxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(1234));
        EXPECT_CALL(*someipEvents[0], maxPublisherSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
        EXPECT_CALL(*someipEvents[0], maxSubscriberSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
        EXPECT_CALL(*someipEvents[0], transportProtocol)
            .Times(AnyNumber())
            .WillRepeatedly(Return(COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Tcp));
        EXPECT_CALL(*someipEvents[0], segmentLength).Times(AnyNumber()).WillRepeatedly(Return(1337));
        EXPECT_CALL(*someipEvents[0], sessionHandling).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*someipEvents[0], signalBased).Times(AnyNumber()).WillRepeatedly(Return(false));

        static flatbuffers::String event1Name = "MyS2SEvent";
        EXPECT_CALL(*someipEvents[1], name).Times(AnyNumber()).WillRepeatedly(Return(&event1Name));
        EXPECT_CALL(*someipEvents[1], id).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(*someipEvents[1], maxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(1234));
        EXPECT_CALL(*someipEvents[1], maxPublisherSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
        EXPECT_CALL(*someipEvents[1], maxSubscriberSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
        EXPECT_CALL(*someipEvents[1], transportProtocol)
            .Times(AnyNumber())
            .WillRepeatedly(Return(COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Tcp));
        EXPECT_CALL(*someipEvents[1], segmentLength).Times(AnyNumber()).WillRepeatedly(Return(1337));
        EXPECT_CALL(*someipEvents[1], sessionHandling).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*someipEvents[1], signalBased).Times(AnyNumber()).WillRepeatedly(Return(true));
    }

    // SOMEIP Methods
    {
        static flatbuffers::String method0Name = "MyMethod";
        EXPECT_CALL(*someipMethods[0], name).Times(AnyNumber()).WillRepeatedly(Return(&method0Name));
        EXPECT_CALL(*someipMethods[0], id).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(*someipMethods[0], requestMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(1234));
        EXPECT_CALL(*someipMethods[0], responseMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(5678));
        EXPECT_CALL(*someipMethods[0], maxSlots).Times(AnyNumber()).WillRepeatedly(Return(20));

        static flatbuffers::String method1Name = "MyMethodFireForget";
        EXPECT_CALL(*someipMethods[1], name).Times(AnyNumber()).WillRepeatedly(Return(&method1Name));
        EXPECT_CALL(*someipMethods[1], id).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(*someipMethods[1], requestMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(1234));
        EXPECT_CALL(*someipMethods[1], responseMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(5678));
        EXPECT_CALL(*someipMethods[1], maxSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
    }

    // SOMEIP Fields
    {
        static flatbuffers::String field0Name = "MyField";
        EXPECT_CALL(*someipFields[0], name).Times(AnyNumber()).WillRepeatedly(Return(&field0Name));
        EXPECT_CALL(*someipFields[0], hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*someipFields[0], hasGetter).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*someipFields[0], hasSetter).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*someipFields[0], notifier).Times(AnyNumber()).WillRepeatedly(Return(someipEvents[0]));
        EXPECT_CALL(*someipFields[0], setter).Times(AnyNumber()).WillRepeatedly(Return(someipMethods[0]));
        EXPECT_CALL(*someipFields[0], getter).Times(AnyNumber()).WillRepeatedly(Return(someipMethods[1]));

        static flatbuffers::String field1Name = "MyFieldNoSetter";
        EXPECT_CALL(*someipFields[1], name).Times(AnyNumber()).WillRepeatedly(Return(&field1Name));
        EXPECT_CALL(*someipFields[1], hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*someipFields[1], hasGetter).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*someipFields[1], hasSetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*someipFields[1], notifier).Times(AnyNumber()).WillRepeatedly(Return(someipEvents[0]));
        EXPECT_CALL(*someipFields[1], setter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(*someipFields[1], getter).Times(AnyNumber()).WillRepeatedly(Return(someipMethods[1]));

        static flatbuffers::String field2Name = "MyFieldNoGetter";
        EXPECT_CALL(*someipFields[2], name).Times(AnyNumber()).WillRepeatedly(Return(&field2Name));
        EXPECT_CALL(*someipFields[2], hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*someipFields[2], hasGetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*someipFields[2], hasSetter).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*someipFields[2], notifier).Times(AnyNumber()).WillRepeatedly(Return(someipEvents[0]));
        EXPECT_CALL(*someipFields[2], setter).Times(AnyNumber()).WillRepeatedly(Return(someipMethods[0]));
        EXPECT_CALL(*someipFields[2], getter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));

        static flatbuffers::String field3Name = "MyFieldJustNotifier";
        EXPECT_CALL(*someipFields[3], name).Times(AnyNumber()).WillRepeatedly(Return(&field3Name));
        EXPECT_CALL(*someipFields[3], hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(*someipFields[3], hasGetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*someipFields[3], hasSetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*someipFields[3], notifier).Times(AnyNumber()).WillRepeatedly(Return(someipEvents[0]));
        EXPECT_CALL(*someipFields[3], setter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(*someipFields[3], getter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));

        static flatbuffers::String field4Name = "MyFieldNone";
        EXPECT_CALL(*someipFields[4], name).Times(AnyNumber()).WillRepeatedly(Return(&field4Name));
        EXPECT_CALL(*someipFields[4], hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*someipFields[4], hasGetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*someipFields[4], hasSetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*someipFields[4], notifier).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(*someipFields[4], setter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(*someipFields[4], getter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    }

    // Implicit
    {
        providedImplicitInstance.emplace<const implicit::ProvidedServiceInstance*>(&providedImplicitServiceInstance);
        requiredImplicitInstance.emplace<const implicit::RequiredServiceInstance*>(&requiredImplicitServiceInstance);
        providedImplicitInstance32b.emplace<const implicit::ProvidedServiceInstance*>(
            &providedImplicitServiceInstance32b);
        requiredImplicitInstance32b.emplace<const implicit::RequiredServiceInstance*>(
            &requiredImplicitServiceInstance32b);
    }
}

#endif // COM_SERVICE_DEPLOYMENT_UT_CONFIG_HPP
