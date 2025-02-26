//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
    uint64_t serviceId{};
    /** @brief The Id defining the instance. */
    uint32_t instanceId{};
    /** @brief The Id defining the component. */
    uint16_t componentId{};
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
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    template<typename... TArgs>
    CustomProviderId(TArgs&&... args) noexcept : BaseClass(Context)
    {
        value().init(std::forward<TArgs>(args)...);
    }

    /*
    Rationale for RULECHECKER_comment check_reinterpret_cast below:
    In the base class 'session:ProviderId', an array with two 64-bit values is generated. This memory should be
    interpreted as the set template type name 'Format'. The two static_asserts ensure that the alignment of 8 bytes is
    not exceeded and that the size of 16 bytes is not exceeded. This means that it is not a problem to perform the
    following reinterpret_cast on 'Format*'. It is the responsibility of the user to use a specific "format" type (as
    described above).
    */

    /**
     * @brief Convert a generic session::ProviderId back to a CustomProviderId.
     *
     * @param providerId The generic session::ProviderId
     *
     * @return A pointer to a CustomProviderId or nullptr, if the context don't match
     */
    static const CustomProviderId* fromProviderId(const session::ProviderId& providerId)
    {
        if (providerId.getContext() != Context)
        {
            return nullptr;
        }
        else
        {
            /*
            Rationale 2 for RULECHECKER_comment check_reinterpret_cast below:
            In the normal use-case, the class 'CustomProviderId', which is a derived class from session::ProviderId,
            is used in user code. The exact type is erased during message transfer, so that it has to be converted
            back. The 'context' is used to identify the correct (user) type.
            */
            // clang-format off
            /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The ProviderId object is reinterpreted (back) as a CustomProviderId type. See rationale 2 above.", true) */
            // clang-format on
            return reinterpret_cast<const CustomProviderId*>(&providerId);
        }
    }

    /**
     * @brief Return the ProviderId in the custom format.
     */
    Format& value() noexcept
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The CustomerProviderId object is reinterpreted as a template format type. See rationale.", true) */
        // clang-format on
        return *reinterpret_cast<Format*>(this);
    }

    /**
     * @brief Return the ProviderId in the custom format.
     */
    const Format& value() const noexcept
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The CustomerProviderId object is reinterpreted as a template format type. See rationale.", true) */
        // clang-format on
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
