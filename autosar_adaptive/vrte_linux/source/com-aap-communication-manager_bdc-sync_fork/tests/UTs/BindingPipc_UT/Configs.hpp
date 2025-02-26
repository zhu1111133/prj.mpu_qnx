#ifndef COM_BINDING_PIPC_UT_CONFIGS_HPP
#define COM_BINDING_PIPC_UT_CONFIGS_HPP

#include "config/Service.hpp"

// clang-format off

/**
 * @brief Field config for IPC deployment with all elements configured.
 */
static com::config::ipc::Field FieldCfgIpcAllConfigured __attribute__((unused))
{
    "TestField",
    true,
    true,
    true,
    {"TestGetter", 1, true, 123, 456},
    {"TestSetter", 1, true, 123, 456},
    {"TestNotifier", 0, true, 123}
};

/**
 * @brief Field config for IPC deployment with no elements configured.
 */
static com::config::ipc::Field FieldCfgIpcNoneConfigured __attribute__((unused))
{
    "TestField",
    false,
    false,
    false,
    {},
    {},
    {}
};

/**
 * @brief Field config for IPC deployment with all elements configured.
 */
static com::config::someip::Field FieldCfgSomeIpAllConfigured __attribute__((unused))
{
    "TestField",
    true,
    true,
    true,
    {"TestGetter", 1, 123, 456},
    {"TestSetter", 1, 123, 456},
    {"TestNotifier", 0, 123, true, ara::com::TransportLayerProtocolEnum::TCP, 123}
};

/**
 * @brief Field config for IPC deployment with no elements configured.
 */
static com::config::someip::Field FieldCfgSomeIpNoneConfigured __attribute__((unused))
{
    "TestField",
    false,
    false,
    false,
    {},
    {},
    {}
};

#endif // COM_BINDING_PIPC_UT_CONFIGS_HPP
