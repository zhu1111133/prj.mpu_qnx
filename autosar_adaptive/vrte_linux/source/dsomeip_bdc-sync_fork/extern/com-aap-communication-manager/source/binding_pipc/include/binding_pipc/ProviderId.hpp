/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_PROVIDERID_HPP
#define COM_BINDING_PIPC_PROVIDERID_HPP

#include "pipc/rte/ProviderId.hpp"
#include "com/Types.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief The ProviderId used for IPC deployments.
 */
using IpcProviderId = pipc::rte::CustomProviderId<pipc::rte::ProviderIdFormat, static_cast<uint8_t>(ara::com::NetworkBindingEnum::IPC)>;

namespace internal
{
/**
 * @brief Format of the ProviderId used for SOME/IP deployments.
 */
struct SomeIpProviderIdFormat
{
    /**
     * @brief Initialize with all values.
     */
    void init(uint16_t serviceId,
              uint16_t instanceId,
              // Default componentId required for initialization of a base provider id
              uint16_t componentId = 0U,
              uint8_t majorVersion  = 1U)
    {
        this->serviceId = serviceId;
        this->instanceId = instanceId;
        this->componentId = componentId;
        this->majorVersion = majorVersion;
    }

    /**
     * @brief Initialize with a partly initialized ProviderId.
     */
    template<uint8_t Context>
    void init(const pipc::rte::CustomProviderId<SomeIpProviderIdFormat, Context>& baseProviderId, uint16_t componentId)
    {
        this->serviceId = baseProviderId->serviceId;
        this->instanceId = baseProviderId->instanceId;
        this->componentId = componentId;
        this->majorVersion = baseProviderId->majorVersion;
    }

    /** @brief The service id. */
    uint16_t serviceId; // data_[0] START
    /** @brief The instance id. */
    uint16_t instanceId;
    /** @brief The component id. */
    uint16_t componentId;
    /**
     * @brief Padding space.
     *
     * The padding space is not required, but added on purpose
     * to have all of the version information in the second
     * array item of the PIPC Provider Id.
     */
    uint16_t z_reserved;
    /** @brief The major version. */
    uint8_t majorVersion; // data_[1] START
};

} // namespace internal

/**
 * @brief The ProviderId used for SOME/IP deployments.
 */
using SomeIpProviderId = pipc::rte::CustomProviderId<internal::SomeIpProviderIdFormat, static_cast<uint8_t>(ara::com::NetworkBindingEnum::SOME_IP)>;

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_PROVIDERID_HPP
