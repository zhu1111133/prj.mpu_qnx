/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_PROVIDERID_HPP
#define COM_BINDING_PIPC_PROVIDERID_HPP

#include "com/Types.hpp"
#include "pipc/rte/ProviderId.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief The ProviderId used for Implicit deployments.
 */
using ImplicitProviderId = pipc::rte::CustomProviderId<pipc::rte::ProviderIdFormat,
                                                       static_cast<uint8_t>(ara::com::NetworkBindingEnum::IMPLICIT)>;

namespace internal
{
/**
 * @brief Format of the ProviderId used for IPC and SOME/IP deployments.
 */
struct IpcAndSomeipProviderIdFormat
{
    /**
     * @brief Initialize with all values.
     */
    // RULECHECKER_comment(1, 1, check_max_parameters, "Init-method for data-struct.", true)
    void init(uint16_t serviceId,
              InstanceId instanceId,
              // Default componentId required for initialization of a base provider id
              uint16_t componentId = 0U,
              uint8_t majorVersion = 1U)
    {
        this->serviceId    = serviceId;
        this->instanceId   = instanceId;
        this->componentId  = componentId;
        this->majorVersion = majorVersion;
    }

    /**
     * @brief Initialize with a partly initialized ProviderId.
     */
    template<uint8_t Context>
    void init(const pipc::rte::CustomProviderId<IpcAndSomeipProviderIdFormat, Context>& baseProviderId,
              uint16_t componentId)
    {
        this->serviceId    = baseProviderId->serviceId;
        this->instanceId   = baseProviderId->instanceId;
        this->componentId  = componentId;
        this->majorVersion = baseProviderId->majorVersion;
    }
    
    /** @brief The instance id. */
    InstanceId instanceId{}; // data_[0] START
    /** @brief The service id. */
    uint16_t serviceId{};
    /** @brief The component id. */
    uint16_t componentId{};
    /**
     * @brief Padding space.
     *
     * The padding space is not required, but added on purpose
     * to have all of the version information in the second
     * array item of the PIPC Provider Id.
     */
    uint16_t z_reserved{}; // data_[1] START
    /** @brief The major version. */
    uint8_t majorVersion{};
};

} // namespace internal

/**
 * @brief The ProviderId used for IPC deployments.
 */
using IpcProviderId = pipc::rte::CustomProviderId<internal::IpcAndSomeipProviderIdFormat,
                                                  static_cast<uint8_t>(ara::com::NetworkBindingEnum::IPC)>;

/**
 * @brief The ProviderId used for SOME/IP deployments.
 */
using SomeIpProviderId = pipc::rte::CustomProviderId<internal::IpcAndSomeipProviderIdFormat,
                                                     static_cast<uint8_t>(ara::com::NetworkBindingEnum::SOME_IP)>;

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_PROVIDERID_HPP
