/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_PROVIDERIDGENERATOR_HPP
#define COM_BINDING_PIPC_PROVIDERIDGENERATOR_HPP

#include "ProviderId.hpp"
#include "binding/ReadableComponentIdentifier.hpp"
#include "config/Service.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief Wrapper class to collect generators for pipc provider IDs from various inputs.
 *
 * These functions convert configuration and identifiers of AUTOSAR Adaptive into internal identifiers for pipc.
 * Modifying this function allows us to decouple pipc identifiers and ara::com identifiers even further.
 */
class ProviderIdGenerator
{
public:
    /**
     * @brief Generate a provider ID for an IPC method.
     *
     * @param context The AUTOSAR service deployment configuration
     * @param config  The specific method deployment configuration
     * @return pipc::session::ProviderId A provider ID
     */
    static pipc::session::ProviderId Generate(const config::ipc::DeploymentContext& context,
                                              const config::ipc::Method& config)
    {
        return IpcProviderId{context.serviceInterfaceId, context.instanceId, config.methodId};
    }

    /**
     * @brief Generate a provider ID for a SOMEIP method.
     *
     * @param context The AUTOSAR service deployment configuration
     * @param config  The specific method deployment configuration
     * @return pipc::session::ProviderId A provider ID
     */
    static pipc::session::ProviderId Generate(const config::someip::DeploymentContext& context,
                                              const config::someip::Method& config)
    {
        return SomeIpProviderId{context.serviceInterfaceId,
                                static_cast<uint16_t>(context.instanceId),
                                config.methodId,
                                context.majorVer};
    }

    /**
     * @brief Generate a provider ID for an IPC event.
     *
     * @param context The AUTOSAR service deployment configuration
     * @param config  The specific event deployment configuration
     * @return pipc::session::ProviderId A provider ID
     */
    static pipc::session::ProviderId Generate(const config::ipc::DeploymentContext& context,
                                              const config::ipc::Event& eventCfg)
    {
        return IpcProviderId{context.serviceInterfaceId,
                             context.instanceId,
                             static_cast<uint16_t>(eventCfg.eventId | 0x8000U)};
    }

    /**
     * @brief Generate provider ID for a SOMEIP event.
     *
     * @param context The AUTOSAR service deployment configuration
     * @param config  The specific event deployment configuration
     * @return pipc::session::ProviderId A provider ID
     */
    static pipc::session::ProviderId Generate(const config::someip::DeploymentContext& context,
                                              const config::someip::Event& eventCfg)
    {
        return SomeIpProviderId{context.serviceInterfaceId,
                                static_cast<uint16_t>(context.instanceId),
                                static_cast<uint16_t>(eventCfg.eventId | 0x8000U),
                                context.majorVer};
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_PROVIDERIDGENERATOR_HPP
