//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//===============================================================================================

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
     * @brief Generate a provider ID for an Implicit event.
     *
     * @param context The AUTOSAR service deployment configuration
     * @param config  The specific event deployment configuration
     * @return pipc::session::ProviderId A provider ID
     */
    static pipc::session::ProviderId Generate(const config::DeploymentContext& context,
                                              const config::implicit::Event& eventCfg)
    {
        static_assert(sizeof(pipc::session::ProviderId) == sizeof(ImplicitProviderId), "Cast looses data");
        return static_cast<pipc::session::ProviderId>(
            ImplicitProviderId{context.serviceInterfaceId,
                               context.instanceId,
                               static_cast<uint16_t>(eventCfg.id() | 0x8000U)});
    }

    /**
     * @brief Generate a provider ID for an IPC event.
     *
     * @param context The AUTOSAR service deployment configuration
     * @param config  The specific event deployment configuration
     * @return pipc::session::ProviderId A provider ID
     */
    static pipc::session::ProviderId Generate(const config::DeploymentContext& context,
                                              const config::ipc::Event& eventCfg)
    {
        static_assert(sizeof(pipc::session::ProviderId) == sizeof(IpcProviderId), "Cast looses data");
        return static_cast<pipc::session::ProviderId>(
            IpcProviderId{static_cast<uint16_t>(context.serviceInterfaceId & 0xFFFFU),
                          context.instanceId,
                          static_cast<uint16_t>(eventCfg.id() | 0x8000U),
                          context.majorVer});
    }

    /**
     * @brief Generate provider ID for a SOMEIP event.
     *
     * @param context The AUTOSAR service deployment configuration
     * @param config  The specific event deployment configuration
     * @return pipc::session::ProviderId A provider ID
     */
    static pipc::session::ProviderId Generate(const config::DeploymentContext& context,
                                              const config::someip::Event& eventCfg)
    {
        static_assert(sizeof(pipc::session::ProviderId) == sizeof(SomeIpProviderId), "Cast looses data");
        return static_cast<pipc::session::ProviderId>(
            SomeIpProviderId{static_cast<uint16_t>(context.serviceInterfaceId & 0xFFFFU),
                             context.instanceId,
                             static_cast<uint16_t>(eventCfg.id() | 0x8000U),
                             context.majorVer});
    }

    /**
     * @brief Generate a provider ID for an Implicit method.
     *
     * @param context The AUTOSAR service deployment configuration
     * @param config  The specific method deployment configuration
     * @return pipc::session::ProviderId A provider ID
     */
    static pipc::session::ProviderId Generate(const config::DeploymentContext& context,
                                              const config::implicit::Method& config)
    {
        static_assert(sizeof(pipc::session::ProviderId) == sizeof(ImplicitProviderId), "Cast looses data");
        return static_cast<pipc::session::ProviderId>(
            ImplicitProviderId{context.serviceInterfaceId, context.instanceId, config.id()});
    }

    /**
     * @brief Generate a provider ID for an IPC method.
     *
     * @param context The AUTOSAR service deployment configuration
     * @param config  The specific method deployment configuration
     * @return pipc::session::ProviderId A provider ID
     */
    static pipc::session::ProviderId Generate(const config::DeploymentContext& context,
                                              const config::ipc::Method& config)
    {
        static_assert(sizeof(pipc::session::ProviderId) == sizeof(IpcProviderId), "Cast looses data");
        return static_cast<pipc::session::ProviderId>(
            IpcProviderId{static_cast<uint16_t>(context.serviceInterfaceId & 0xFFFFU),
                          context.instanceId,
                          config.id(),
                          context.majorVer});
    }

    /**
     * @brief Generate a provider ID for a SOMEIP method.
     *
     * @param context The AUTOSAR service deployment configuration
     * @param config  The specific method deployment configuration
     * @return pipc::session::ProviderId A provider ID
     */
    static pipc::session::ProviderId Generate(const config::DeploymentContext& context,
                                              const config::someip::Method& config)
    {
        static_assert(sizeof(pipc::session::ProviderId) == sizeof(SomeIpProviderId), "Cast looses data");
        return static_cast<pipc::session::ProviderId>(
            SomeIpProviderId{static_cast<uint16_t>(context.serviceInterfaceId & 0xFFFFU),
                             context.instanceId,
                             config.id(),
                             context.majorVer});
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_PROVIDERIDGENERATOR_HPP
