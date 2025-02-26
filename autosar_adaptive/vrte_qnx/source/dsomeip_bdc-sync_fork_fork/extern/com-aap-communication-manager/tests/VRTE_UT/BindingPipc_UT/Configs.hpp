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
#ifndef COM_BINDING_PIPC_UT_CONFIGS_HPP
#define COM_BINDING_PIPC_UT_CONFIGS_HPP

// Stub first
#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"
// Config second
#include "config/Service.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com::config;

static DeploymentContext contextIpc __attribute__((unused)){"testServiceIPC", 2, 2, 1};
static ipc::Event eventCfgIpc;
static ipc::Method methodCfgIpc;
static ipc::Field fieldCfgIpcAllConfigured;
static ipc::Field fieldCfgIpcNoneConfigured;

static DeploymentContext contextImplicit __attribute__((unused)){"testServiceIMPLICIT", 2, 3, 5};

static implicit::Event eventCfgImplicit __attribute__((unused)){"MyEvent", 0U, 1024U, 20U, 20U};

static implicit::Method methodCfgImplicit __attribute__((unused)){"TestMethod", 1U, 10000U, 10000U, 20U};

static implicit::Field fieldCfgImplicitAllConfigured __attribute__((unused)){"TestField",
                                                                             true,
                                                                             true,
                                                                             true,
                                                                             {"TestGetter", 1, 123, 456, 20},
                                                                             {"TestSetter", 1, 123, 456, 20},
                                                                             {"TestNotifier", 0, 123, 20, 20}};

static implicit::Field fieldCfgImplicitNoneConfigured
    __attribute__((unused)){"TestField", false, false, false, {}, {}, {}};

static DeploymentContext contextSomeIp __attribute__((unused)){"testServiceSOMEIP", 2, 1, 4};
static someip::Event eventCfgSomeIp;
static someip::Method methodCfgSomeIp;
static someip::Field fieldCfgSomeIpAllConfigured;
static someip::Field fieldCfgSomeIpNoneConfigured;

static inline void commonExpects()
{
    // IPC Event
    {
        static flatbuffers::String eventName = "MyEvent";
        EXPECT_CALL(eventCfgIpc, name).Times(AnyNumber()).WillRepeatedly(Return(&eventName));
        EXPECT_CALL(eventCfgIpc, id).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(eventCfgIpc, maxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(1024));
        EXPECT_CALL(eventCfgIpc, maxPublisherSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
        EXPECT_CALL(eventCfgIpc, maxSubscriberSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
    }

    // IPC Method
    {
        static flatbuffers::String methodName = "TestMethod";
        EXPECT_CALL(methodCfgIpc, name).Times(AnyNumber()).WillRepeatedly(Return(&methodName));
        EXPECT_CALL(methodCfgIpc, id).Times(AnyNumber()).WillRepeatedly(Return(1));
        EXPECT_CALL(methodCfgIpc, requestMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(42));
        EXPECT_CALL(methodCfgIpc, responseMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(42));
        EXPECT_CALL(methodCfgIpc, maxSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
    }

    // IPC Fields
    {
        static flatbuffers::String fieldName = "TestField";
        EXPECT_CALL(fieldCfgIpcAllConfigured, name).Times(AnyNumber()).WillRepeatedly(Return(&fieldName));
        EXPECT_CALL(fieldCfgIpcAllConfigured, hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(fieldCfgIpcAllConfigured, hasGetter).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(fieldCfgIpcAllConfigured, hasSetter).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(fieldCfgIpcAllConfigured, notifier).Times(AnyNumber()).WillRepeatedly(Return(&eventCfgIpc));
        EXPECT_CALL(fieldCfgIpcAllConfigured, setter).Times(AnyNumber()).WillRepeatedly(Return(&methodCfgIpc));
        EXPECT_CALL(fieldCfgIpcAllConfigured, getter).Times(AnyNumber()).WillRepeatedly(Return(&methodCfgIpc));

        EXPECT_CALL(fieldCfgIpcNoneConfigured, name).Times(AnyNumber()).WillRepeatedly(Return(&fieldName));
        EXPECT_CALL(fieldCfgIpcNoneConfigured, hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(fieldCfgIpcNoneConfigured, hasGetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(fieldCfgIpcNoneConfigured, hasSetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(fieldCfgIpcNoneConfigured, notifier).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(fieldCfgIpcNoneConfigured, setter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(fieldCfgIpcNoneConfigured, getter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    }

    // SOMEIP Event
    {
        static flatbuffers::String eventName = "MyEvent";
        EXPECT_CALL(eventCfgSomeIp, name).Times(AnyNumber()).WillRepeatedly(Return(&eventName));
        EXPECT_CALL(eventCfgSomeIp, id).Times(AnyNumber()).WillRepeatedly(Return(8));
        EXPECT_CALL(eventCfgSomeIp, maxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(255));
        EXPECT_CALL(eventCfgSomeIp, maxPublisherSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
        EXPECT_CALL(eventCfgSomeIp, maxSubscriberSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
        EXPECT_CALL(eventCfgSomeIp, transportProtocol)
            .Times(AnyNumber())
            .WillRepeatedly(Return(COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Udp));
        EXPECT_CALL(eventCfgSomeIp, segmentLength).Times(AnyNumber()).WillRepeatedly(Return(1024));
        EXPECT_CALL(eventCfgSomeIp, sessionHandling).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(eventCfgSomeIp, signalBased).Times(AnyNumber()).WillRepeatedly(Return(false));
    }

    // SOMEIP Method
    {
        static flatbuffers::String methodName = "method1";
        EXPECT_CALL(methodCfgSomeIp, name).Times(AnyNumber()).WillRepeatedly(Return(&methodName));
        EXPECT_CALL(methodCfgSomeIp, id).Times(AnyNumber()).WillRepeatedly(Return(7));
        EXPECT_CALL(methodCfgSomeIp, requestMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(42));
        EXPECT_CALL(methodCfgSomeIp, responseMaxSerializationSize).Times(AnyNumber()).WillRepeatedly(Return(42));
        EXPECT_CALL(methodCfgSomeIp, maxSlots).Times(AnyNumber()).WillRepeatedly(Return(20));
    }

    // SOMEIP Fields
    {
        static flatbuffers::String fieldName = "TestField";
        EXPECT_CALL(fieldCfgSomeIpAllConfigured, name).Times(AnyNumber()).WillRepeatedly(Return(&fieldName));
        EXPECT_CALL(fieldCfgSomeIpAllConfigured, hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(fieldCfgSomeIpAllConfigured, hasGetter).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(fieldCfgSomeIpAllConfigured, hasSetter).Times(AnyNumber()).WillRepeatedly(Return(true));
        EXPECT_CALL(fieldCfgSomeIpAllConfigured, notifier).Times(AnyNumber()).WillRepeatedly(Return(&eventCfgSomeIp));
        EXPECT_CALL(fieldCfgSomeIpAllConfigured, setter).Times(AnyNumber()).WillRepeatedly(Return(&methodCfgSomeIp));
        EXPECT_CALL(fieldCfgSomeIpAllConfigured, getter).Times(AnyNumber()).WillRepeatedly(Return(&methodCfgSomeIp));

        EXPECT_CALL(fieldCfgSomeIpNoneConfigured, name).Times(AnyNumber()).WillRepeatedly(Return(&fieldName));
        EXPECT_CALL(fieldCfgSomeIpNoneConfigured, hasNotifier).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(fieldCfgSomeIpNoneConfigured, hasGetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(fieldCfgSomeIpNoneConfigured, hasSetter).Times(AnyNumber()).WillRepeatedly(Return(false));
        EXPECT_CALL(fieldCfgSomeIpNoneConfigured, notifier).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(fieldCfgSomeIpNoneConfigured, setter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(fieldCfgSomeIpNoneConfigured, getter).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    }
}

#endif // COM_BINDING_PIPC_UT_CONFIGS_HPP
