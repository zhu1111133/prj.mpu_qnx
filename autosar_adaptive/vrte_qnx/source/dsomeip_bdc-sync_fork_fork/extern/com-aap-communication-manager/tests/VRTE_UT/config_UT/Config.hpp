/// @copyright : 2023-2024 Robert Bosch GmbH. All rights reserved.

#ifndef COM_CONFIG_UT_CONFIG_HPP
#define COM_CONFIG_UT_CONFIG_HPP

// Mockins
#include "mockins/pipc/sd/Runtime.hpp"

// stub client flatcfg
#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"
#include "stubs/flatcfg/flatcfg.h"
#include "stubs/flatcfg/flatcfg_error.h"

//
#define private public
#define protected public
#include "config/ClientFlatConfig.hpp"
#include "config/Service.hpp"
#undef protected
#undef private

using namespace com::config;
using namespace ::testing;

static flatcfg::testing::Mock_Flatcfg mockFlatCfg;
static ClientFlatConfig* clientFlatConfig = nullptr;

static flatbuffers::String defaultName = "defaultName";
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::BlacklistVersion>> defaultBlacklist(0);

static flatbuffers::Vector<flatbuffers::Offset<ipc::ProvidedServiceInstance>> providedIpcServiceInstances(1);
static flatbuffers::Vector<flatbuffers::Offset<ipc::RequiredServiceInstance>> requiredIpcServiceInstances(1);
static COMCLIENTFlatBuffer::IpcDeployment ipcDeployment;

static implicit::Deployment implicitDeployment __attribute__((unused)){"defaultName", 11U, nullptr, nullptr, nullptr};
static implicit::ProvidedServiceInstance providedImplicitServiceInstance
    __attribute__((unused)){&implicitDeployment, 3U};
static implicit::RequiredServiceInstance requiredImplicitServiceInstance
    __attribute__((unused)){&implicitDeployment, 3U};

static flatbuffers::Vector<flatbuffers::Offset<someip::ProvidedServiceInstance>> providedSomeipServiceInstances(1);
static flatbuffers::Vector<flatbuffers::Offset<someip::RequiredServiceInstance>> requiredSomeipServiceInstances(1);
static COMCLIENTFlatBuffer::SomeipDeployment someipDeployment;
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::E2EProtectionProps>> eventProtectionProps(0);
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::E2EProtectionProps>> methodProtectionProps(0);
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SignalTriggeringToEventMap>> signalTriggeringToEventMap(0);
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SomeipEvent>> someipEvents(1);
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SomeipMethod>> someipMethods(1);
static std::vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SomeipField>> someipFields(2);

static inline void commonExpects()
{
    // IPC deployment
    {
        EXPECT_CALL(ipcDeployment, serviceInterfaceName).Times(AnyNumber()).WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(ipcDeployment, serviceId).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(ipcDeployment, majorVersion).Times(AnyNumber()).WillRepeatedly(Return(2));
        EXPECT_CALL(ipcDeployment, minorVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(ipcDeployment, events).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(ipcDeployment, methods).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(ipcDeployment, fields).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    }

    // Provided IPC
    {
        EXPECT_CALL(*providedIpcServiceInstances[0], ruleContextKey)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(*providedIpcServiceInstances[0], name).Times(AnyNumber()).WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(*providedIpcServiceInstances[0], instanceId).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(*providedIpcServiceInstances[0], deployment)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&ipcDeployment));
    }

    // Required IPC
    {
        EXPECT_CALL(*requiredIpcServiceInstances[0], ruleContextKey)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(*requiredIpcServiceInstances[0], name).Times(AnyNumber()).WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(*requiredIpcServiceInstances[0], instanceId).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(*requiredIpcServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(*requiredIpcServiceInstances[0], minimumMinorVersionFlag)
            .Times(AnyNumber())
            .WillRepeatedly(Return(false));
        EXPECT_CALL(*requiredIpcServiceInstances[0], deployment)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&ipcDeployment));
        EXPECT_CALL(*requiredIpcServiceInstances[0], blacklistVersions)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&defaultBlacklist));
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
        EXPECT_CALL(*providedSomeipServiceInstances[0], ruleContextKey)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(*providedSomeipServiceInstances[0], name).Times(AnyNumber()).WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(*providedSomeipServiceInstances[0], instanceId).Times(AnyNumber()).WillRepeatedly(Return(2));
        EXPECT_CALL(*providedSomeipServiceInstances[0], deployment)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&someipDeployment));
        EXPECT_CALL(*providedSomeipServiceInstances[0], eventProtectionProps)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&eventProtectionProps));
        EXPECT_CALL(*providedSomeipServiceInstances[0], methodProtectionProps)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&methodProtectionProps));
        EXPECT_CALL(*providedSomeipServiceInstances[0], signalTriggeringToEventMap)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&signalTriggeringToEventMap));
    }

    // Required SOMEIP
    {
        EXPECT_CALL(*requiredSomeipServiceInstances[0], ruleContextKey)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(*requiredSomeipServiceInstances[0], name).Times(AnyNumber()).WillRepeatedly(Return(&defaultName));
        EXPECT_CALL(*requiredSomeipServiceInstances[0], instanceId).Times(AnyNumber()).WillRepeatedly(Return(2));
        EXPECT_CALL(*requiredSomeipServiceInstances[0], requiredMinVersion).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(*requiredSomeipServiceInstances[0], minimumMinorVersionFlag)
            .Times(AnyNumber())
            .WillRepeatedly(Return(false));
        EXPECT_CALL(*requiredSomeipServiceInstances[0], deployment)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&someipDeployment));
        EXPECT_CALL(*requiredSomeipServiceInstances[0], blacklistVersions)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&defaultBlacklist));
        EXPECT_CALL(*requiredSomeipServiceInstances[0], eventProtectionProps)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&eventProtectionProps));
        EXPECT_CALL(*requiredSomeipServiceInstances[0], methodProtectionProps)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&methodProtectionProps));
        EXPECT_CALL(*requiredSomeipServiceInstances[0], signalTriggeringToEventMap)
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
    }

    // SOMEIP Method
    {
        static flatbuffers::String method0Name = "MyMethod";
        EXPECT_CALL(*someipMethods[0], name).Times(AnyNumber()).WillRepeatedly(Return(&method0Name));
        EXPECT_CALL(*someipMethods[0], id).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(*someipMethods[0], requestMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(1234));
        EXPECT_CALL(*someipMethods[0], responseMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(5678));
        EXPECT_CALL(*someipMethods[0], maxSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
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
        EXPECT_CALL(*someipFields[0], getter).Times(AnyNumber()).WillRepeatedly(Return(someipMethods[0]));

        static flatbuffers::String field4Name = "MyFieldNone";
        EXPECT_CALL(*someipFields[1], name).Times(AnyNumber()).WillRepeatedly(Return(&field4Name));
        EXPECT_CALL(*someipFields[1], hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*someipFields[1], hasGetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*someipFields[1], hasSetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(*someipFields[1], notifier).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(*someipFields[1], setter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(*someipFields[1], getter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    }

    // Initialize only once as ClientFlatConfig is singleton
    if (!clientFlatConfig)
    {
        Vector<String> fileList = {"swCluster1"};
        EXPECT_CALL(mockFlatCfg, getSwClusterList)
            .Times(AnyNumber())
            .WillRepeatedly(Return(Result<Vector<String>>::FromValue(fileList)));

        std::shared_ptr<COMCLIENTFlatBuffer::COMCLIENTEcuCfg> mock_COMCLIENTEcuCfg
            = std::make_shared<COMCLIENTFlatBuffer::COMCLIENTEcuCfg>();
        std::shared_ptr<void> voidp_mock_COMCLIENTEcuCfg(mock_COMCLIENTEcuCfg);

        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), setConnectionThreadPoolSize).Times(AnyNumber());

        EXPECT_CALL(*mock_COMCLIENTEcuCfg.get(), providedSomeipInstances)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&providedSomeipServiceInstances));
        EXPECT_CALL(*mock_COMCLIENTEcuCfg.get(), requiredSomeipInstances)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&requiredSomeipServiceInstances));
        EXPECT_CALL(*mock_COMCLIENTEcuCfg.get(), providedIpcInstances)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&providedIpcServiceInstances));
        EXPECT_CALL(*mock_COMCLIENTEcuCfg.get(), requiredIpcInstances)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&requiredIpcServiceInstances));
        EXPECT_CALL(*mock_COMCLIENTEcuCfg.get(), threadPoolSize).Times(AnyNumber()).WillRepeatedly(Return(64U));
        EXPECT_CALL(mockFlatCfg, load)
            .Times(AnyNumber())
            .WillRepeatedly(Return(Result<std::shared_ptr<void>>::FromValue(voidp_mock_COMCLIENTEcuCfg)));

        clientFlatConfig = &ClientFlatConfig::GetInstance();
    }
}

#endif // COM_CONFIG_UT_CONFIG_HPP
