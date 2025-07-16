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

#ifndef PIPC_PROTOCOL_ENDPOINTENTRY_HPP
#define PIPC_PROTOCOL_ENDPOINTENTRY_HPP

#include "pipc/utils/Optional.hpp"

#include <limits>

namespace pipc
{
namespace protocol
{
/**
 * @brief A single endpoint entry.
 *
 * An entry has a reference count and an internal validity flag, which both keep track how often
 * the entry is referenced and whether it's supposed to be used any longer.
 * This mechanism allows to defer the deallocation (due to invalidation) of an endpoint entry,
 * until it is safe to be removed.
 *
 * @remark
 * Internal class, using the API in an invalid context results in Undefined Behavior.
 */
template<typename TEndpoint>
class EndpointEntry final
{
public:
    /**
     * @brief Get the endpoint.
     *
     * @return TEndpoint& Reference to the endpoint.
     */
    TEndpoint& getEndpoint()
    {
        return *endpoint_;
    }

    /**
     * @brief Check whether the entry is valid.
     *
     * @return bool Whether the entry is valid.
     */
    bool isValid() const
    {
        return valid_;
    }

    /**
     * @brief Try to allocate the entry.
     *
     * @return bool Whether the allocation was successful.
     */
    bool tryAllocate()
    {
        if (refCount_ == 0U)
        {
            endpoint_.emplace();
            refCount_ = 1U;
            valid_    = true;
            return true;
        }
        return false;
    }

    /**
     * @brief Increment the reference count.
     */
    void incrementRefCount()
    {
        if (std::numeric_limits<uint32_t>::max() > refCount_)
        {
            refCount_ += 1U;
        }
        else
        {
            endpoint_.reset();
            valid_ = false;
        }
    }

    /**
     * @brief Decrement the reference count.
     *
     * @remark
     * Immediately after decrementing the reference count
     * the entry must not be accessed anymore, as it could have been deallocated.
     */
    void decrementRefCount()
    {
        if (refCount_ > 0U)
        {
            refCount_ -= 1U;
        }
        if (refCount_ == 0U)
        {
            endpoint_.reset();
            valid_ = false;
        }
    }

    /**
     * @brief Invalidate the entry.
     *
     * @remark
     * Invalidation could, but does not have to lead to immediate deallocation.
     * An entry is considered deallocated and ready for a new allocation once
     * its refCount has reached 0.
     */
    void invalidate()
    {
        valid_ = false;
        decrementRefCount();
    }

private:
    /** @brief The actual endpoint. */
    utils::Optional<TEndpoint> endpoint_{};
    /**
     * @brief Reference count.
     *
     * The reference count is used to determine when the entry can be deallocated.
     */
    uint32_t refCount_{0U};
    /**
     * @brief Flag whether the entry is valid.
     *
     * The flag is used to determine whether the entry still has validity.
     */
    bool valid_{false};
};
} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_ENDPOINTENTRY_HPP
