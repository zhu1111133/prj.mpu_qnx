/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_RTE_PROVIDERID_HPP
#define PIPC_RTE_PROVIDERID_HPP

#include "pipc/session/ProviderId.hpp"

namespace pipc
{
namespace rte
{
/**
 * @brief Default Format of a Provider Identifier.
 *
 * The default format of the ProviderId is composed of 3 distinct Ids
 * (Service Id, Instance Id, Component Id).
 *
 * @remark
 * The ProviderId is designed to nicely map to ARA services:
 *   PIPC Service Id   -> ARA Service Interface Id
 *   PIPC Instance Id  -> ARA Service Instance Id
 *   PIPC Component Id -> ARA Event/Method Id
 * This way an ARA service instance can be mapped to a list of PIPC ProviderIds
 * by taking into account only the Service Id and Instance Id portions of them.
 */
struct ProviderIdFormat
{
    /**
     * @brief Initialize the provider id with the given values.
     * 
     * @param serviceId The service id.
     * @param instanceId The instance id.
     * @param componentId The component id.
     */
    void init(uint64_t serviceId, uint32_t instanceId, uint16_t componentId)
    {
        this->serviceId   = serviceId;
        this->instanceId  = instanceId;
        this->componentId = componentId;
    }

    /** @brief The Id defining the service. */
    uint64_t serviceId;
    /** @brief The Id defining the instance. */
    uint32_t instanceId;
    /** @brief The Id defining the component. */
    uint16_t componentId;
};

/**
 * @brief Customizable ProviderId with a custom format.
 *
 * This template class can be used to specify a custom format of a ProviderId,
 * which fits specific use case needs better than the generic format of uint64_t[2U].
 *
 * @tparam Format The format of the provider id.
 * @tparam Context The context used.
 */
template<typename Format, uint8_t Context>
class CustomProviderId : public session::ProviderId
{
    static_assert(std::alignment_of<Format>::value <= 8U, "The alignment of Format must be 8 or less.");
    static_assert(sizeof(Format) <= 16U, "The size of Format must be 16 or less.");
    using BaseClass = session::ProviderId;

public:
    template<typename... TArgs>
    CustomProviderId(TArgs&&... args) noexcept : BaseClass(Context)
    {
        value().init(std::forward<TArgs>(args)...);
    }

    /**
     * @brief Return the ProviderId in the custom format.
     */
    Format& value() noexcept
    {
        return *reinterpret_cast<Format*>(this);
    }

    /**
     * @brief Return the ProviderId in the custom format.
     */
    const Format& value() const noexcept
    {
        return *reinterpret_cast<const Format*>(this);
    }

    /** @brief Dereference the stored value. */
    Format& operator*() noexcept
    {
        return value();
    }

    /** @brief Dereference the stored value. */
    const Format& operator*() const noexcept
    {
        return value();
    }

    /** @brief Dereference the stored value. */
    Format* operator->() noexcept
    {
        return &value();
    }

    /** @brief Dereference the stored value. */
    const Format* operator->() const noexcept
    {
        return &value();
    }
};

using ProviderId = CustomProviderId<ProviderIdFormat, 1U>;

} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_PROVIDERID_HPP
