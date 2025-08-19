#ifndef COM_SERVICE_DEPLOYMENT_UT_CONFIG_HPP
#define COM_SERVICE_DEPLOYMENT_UT_CONFIG_HPP

#include "config/Service.hpp"

// clang-format off

/** @brief Test configurations for Some/Ip deployment. */

static auto FieldCfgSomeIpFull = com::config::someip::Field
{
    "MyField",
    true,
    true,
    true,
    {"MyGetter", 2, 1024, 1024},
    {"MySetter", 3, 1024, 1024},
    {"MyNotifier", 1, 1234, false, ara::com::TransportLayerProtocolEnum::UDP, 0}
};

static auto FieldCfgSomeIpNoSetter = com::config::someip::Field
{
    "MyFieldNoSetter",
    true,
    false,
    true,
    {"MyGetter", 2, 1024, 1024},
    {},
    {"MyNotifier", 1, 1234, false, ara::com::TransportLayerProtocolEnum::UDP, 0}
};

static auto FieldCfgSomeIpNoGetter = com::config::someip::Field
{
    "MyFieldNoGetter",
    false,
    true,
    true,
    {},
    {"MySetter", 3, 1024, 1024},
    {"MyNotifier", 1, 1234, false, ara::com::TransportLayerProtocolEnum::UDP, 0}
};

static auto FieldCfgSomeIpNone = com::config::someip::Field
{
    "MyFieldNone",
    false,
    false,
    false,
    {},
    {},
    {}
};

/** @brief Test configurations for Ipc deployment. */

static auto FieldCfgIpcFull = com::config::ipc::Field
{
    "MyField",
    true,
    true,
    true,
    {"MyGetter", 2, true, 1024, 1024},
    {"MySetter", 3, true, 1024, 1024},
    {"MyNotifier", 1, false, 1234}
};

static auto FieldCfgIpcNoSetter = com::config::ipc::Field
{
    "MyFieldNoSetter",
    true,
    false,
    true,
    {"MyGetter", 2, true, 1024, 1024},
    {},
    {"MyNotifier", 1, false, 1234}
};

static auto FieldCfgIpcNoGetter = com::config::ipc::Field
{
    "MyFieldNoGetter",
    false,
    true,
    true,
    {},
    {"MySetter", 3, true, 1024, 1024},
    {"MyNotifier", 1, false, 1234}
};

static auto FieldCfgIpcNone = com::config::ipc::Field
{
    "MyFieldNone",
    false,
    false,
    false,
    {},
    {},
    {}
};

static com::config::ipc::ServiceInterface ServiceIntfCfgIpc
{
    1U,
    nullptr,
    nullptr,
    nullptr
};

static com::config::someip::ServiceInterface ServiceIntfCfgSomeIp
{
    10U,
    2U,
    1U,
    nullptr,
    nullptr,
    nullptr
};


static com::config::ipc::ProvidedServiceInstance ProvidedIpcServiceInstances[]
{
    {&ServiceIntfCfgIpc}
};

static com::config::ipc::RequiredServiceInstance RequiredIpcServiceInstances[]
{
    {&ServiceIntfCfgIpc}
};

static com::config::someip::ProvidedServiceInstance ProvidedSomeIpServiceInstances[]
{
    {&ServiceIntfCfgSomeIp, 1U}
};

static com::config::someip::RequiredServiceInstance RequiredSomeIpServiceInstances[]
{
    {&ServiceIntfCfgSomeIp, 1U, 1U, false, {0U}},
    {&ServiceIntfCfgSomeIp, com::config::ALL_INSTANCE_IDS_SOMEIP, 1U, false, {0U}}
};

static com::config::Service MyServiceCfg
{
    "MyService",
    ProvidedIpcServiceInstances,
    RequiredIpcServiceInstances,
    ProvidedSomeIpServiceInstances,
    RequiredSomeIpServiceInstances
};


#endif // COM_SERVICE_DEPLOYMENT_UT_CONFIG_HPP
