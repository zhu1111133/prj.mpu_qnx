#ifndef COM_SERVICE_DEPLOYMENT_UT_CONFIG_HPP
#define COM_SERVICE_DEPLOYMENT_UT_CONFIG_HPP

#include "config/Service.hpp"

// clang-format off

/** @brief Test configurations for Ipc deployment. */

static com::config::ipc::Event EventCfgsIpc[]
{
    {
        "MyEvent",
        0U,
        false,
        1234U
    },
    {
        "MyEventSerialized",
        0U,
        true,
        1234U
    }
};

static com::config::ipc::Method MethodCfgsIpc[]
{
    {
        "MyMethod",
        1U,
        false,
        1234U,
        5678U
    },
    {
        "MyMethodFireForget",
        1U,
        false,
        1234U,
        5678U
    },
};

static com::config::ipc::Field FieldCfgsIpc[]
{
    {
        "MyField",
        true,
        true,
        true,
        {"MyGetter", 2, true, 1024, 1024},
        {"MySetter", 3, true, 1024, 1024},
        {"MyNotifier", 1, false, 1234}
    },
    {
        "MyFieldNoSetter",
        true,
        false,
        true,
        {"MyGetter", 2, true, 1024, 1024},
        {},
        {"MyNotifier", 1, false, 1234}
    },
    {
        "MyFieldNoGetter",
        false,
        true,
        true,
        {},
        {"MySetter", 3, true, 1024, 1024},
        {"MyNotifier", 1, false, 1234}
    },
    {
        "MyFieldJustNotifier",
        false,
        false,
        true,
        {},
        {},
        {"MyNotifier", 1, false, 1234}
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

static com::config::ipc::ServiceInterface ServiceIntfCfgIpc
{
    1U,
    EventCfgsIpc,
    MethodCfgsIpc,
    FieldCfgsIpc
};

static com::config::ipc::ProvidedServiceInstance ProvidedIpcServiceInstances[]
{
    {&ServiceIntfCfgIpc}
};

static com::config::ipc::RequiredServiceInstance RequiredIpcServiceInstances[]
{
    {&ServiceIntfCfgIpc}
};


/** @brief Test configurations for Some/Ip deployment. */

static com::config::someip::Event EventCfgsSomeIp[]
{
    {
        "MyEvent",
        0U,
        1234U,
        false,
        ara::com::TransportLayerProtocolEnum::TCP,
        123U
    },
    {
        "MyS2SEvent",
        0U,
        1234U,
        false,
        ara::com::TransportLayerProtocolEnum::TCP,
        123U
    }
};

static com::config::someip::Method MethodCfgsSomeIp[]
{
    {
        "MyMethod",
        1U,
        1234U,
        5678U
    },
    {
        "MyMethodFireForget",
        1U,
        1234U,
        5678U
    },
};

static com::config::someip::Field FieldCfgsSomeIp[] 
{
    {
        "MyField",
        true,
        true,
        true,
        {"MyGetter", 2, 1024, 1024},
        {"MySetter", 3, 1024, 1024},
        {"MyNotifier", 1, 1234, false, ara::com::TransportLayerProtocolEnum::UDP, 0}
    },
    {
        "MyFieldNoSetter",
        true,
        false,
        true,
        {"MyGetter", 2, 1024, 1024},
        {},
        {"MyNotifier", 1, 1234, false, ara::com::TransportLayerProtocolEnum::UDP, 0}
    },
    {
        "MyFieldNoGetter",
        false,
        true,
        true,
        {},
        {"MySetter", 3, 1024, 1024},
        {"MyNotifier", 1, 1234, false, ara::com::TransportLayerProtocolEnum::UDP, 0}
    },
    {
        "MyFieldJustNotifier",
        false,
        false,
        true,
        {},
        {},
        {"MyNotifier", 1, 1234, false, ara::com::TransportLayerProtocolEnum::UDP, 0}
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


static com::config::someip::ServiceInterface ServiceIntfCfgSomeIp
{
    10U,
    2U,
    1U,
    EventCfgsSomeIp,
    MethodCfgsSomeIp,
    FieldCfgsSomeIp
};


static com::config::someip::ProvidedServiceInstance ProvidedSomeIpServiceInstances[]
{
    {&ServiceIntfCfgSomeIp, 2U}
};

static com::config::someip::RequiredServiceInstance RequiredSomeIpServiceInstances[]
{
    {&ServiceIntfCfgSomeIp, 2U, 1U, false, {0U}}
};

/** @brief Aggregated service configuration. */

static com::config::Service MyServiceCfg
{
    "MyService",
    ProvidedIpcServiceInstances,
    RequiredIpcServiceInstances,
    ProvidedSomeIpServiceInstances,
    RequiredSomeIpServiceInstances
};


#endif // COM_SERVICE_DEPLOYMENT_UT_CONFIG_HPP
