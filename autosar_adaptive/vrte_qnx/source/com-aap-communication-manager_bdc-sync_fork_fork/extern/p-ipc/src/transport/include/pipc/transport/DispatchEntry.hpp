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

#ifndef PIPC_TRANSPORT_DISPATCHENTRY_HPP
#define PIPC_TRANSPORT_DISPATCHENTRY_HPP

#include "pipc/utils/Command.hpp"
#include "pipc/utils/Placeholder.hpp"

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>

namespace pipc
{
namespace transport
{
/**
 * @brief A single entry for a dispatch.
 *
 * A dispatch entry consists of a one or two callbacks that take two arguments:
 *
 *   - The Socket, that the message was received from: The socket reveals the
 *     sender information.
 *
 *   - The Message: Pointer to the SDU, whose real type only the called
 *     function knows.
 *
 * @remark
 * It is extremely unlikely that a race condition could occur between
 * setting/resetting and calling the callbacks, since
 * normally endpoints are first registered at the dispatcher and then start
 * communication, or vice versa they stop communication and then unregister.
 * But better to be safe than sorry..
 *
 * @todo
 * Needs to be checked again for thread-safety, at best with some test.
 */
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a locally defined struct, should not be moved to a narrower scope for better readability and maintenance.
class DispatchEntry
// clang-format on
{
private:
    /** @brief Status for the entry regarding the setting or resetting of callbacks */
    enum class Status : uint8_t
    {
        kFree = 0, //!< Entry is free an can be set. Callbacks cannot be called
        kLocked,   //!< Entry is locked for being set, reset or the callback being called.
        kSet,      //!< Entry is correctly set and callbacks can be called.
    };

public:
    /** @brief Callback type with generic first argument */
    using CallbackType = utils::Command<void(utils::Placeholder&, utils::Placeholder&, utils::Placeholder&)>;

    /** @brief Set the callback to a member wrapper function.
     *
     * @param  callback The callback to set
     *
     * @return True on success; false if the entry was not free.
     */
    inline bool trySet(CallbackType callback)
    {
        bool success = tryLockStatus(Status::kFree);
        if (success)
        {
            callbacks[0U] = callback;

            setStatus(Status::kSet);
        }

        return success;
    }

    /** @brief Set the callback to 2 member wrapper functions.
     *
     * @param  callback1 The first callback to set
     * @param  callback2 The second callback to set
     *
     * @return True on success; false if the entry was not free.
     */
    inline bool trySet(CallbackType callback1, CallbackType callback2)
    {
        bool success = tryLockStatus(Status::kFree);
        if (success)
        {
            callbacks[0U] = callback1;
            callbacks[1U] = callback2;

            setStatus(Status::kSet);
        }

        return success;
    }

    /** @brief Reset the entry. Does silently nothing if the entry was not currently set. */
    inline void reset()
    {
        if (tryLockStatus(Status::kSet))
        {
            callbacks[0U].reset();
            callbacks[1U].reset();

            setStatus(Status::kFree);
        }
    }

    /** @brief Check if the entry already contains a dispatch. */
    explicit operator bool() const noexcept
    {
        return (getStatus() == Status::kSet);
    }

    /**
     * @brief Call operator.
     *
     * Returns true if a dispatch was invoked, false it not.
     */
    template<typename TSocket>
    inline bool operator()(size_t idx, TSocket& socket, utils::Placeholder& msg) const
    {
        bool dispatched{false};

        // The copy does not need to be atomic here, since in `getStatus()` the
        // atomic variable status_ is loaded with memory_order_acquire which
        // serves as a synchronization point.
        auto callback = callbacks[idx];

        // Thread-safety *is* guaranteed here due to Runtime::threadSync() that
        // is always called after resetting callback (usually done in
        // doUnregistration or deinit).
        if (getStatus() == Status::kSet)
        {
            // callback.isSet() must be true here, due to the logic in trySet.
            dispatched = true;
            callback(socket, msg);
        }

        return dispatched;
    }

private:
    /**
     * @brief Lock the status if it has a given value.
     *
     * @param  value The value for which to check the status
     *
     * @return true Reservation was successful.
     * @return false Reservation was not successful.
     */
    bool tryLockStatus(Status value) const
    {
        return status_.compare_exchange_strong(value, Status::kLocked);
    }

    /**
     * @brief Set the status atomically with the correct memory order
     *
     * @param value The value to set
     */
    void setStatus(Status value) const
    {
        status_.store(value, std::memory_order_release);
    }

    /**
     * @brief Get the status atomically with the correct memory order
     *
     * @return The current status
     */
    Status getStatus() const
    {
        return status_.load(std::memory_order_acquire);
    }

    /**
     * @brief Pointer to the callback functions.
     *
     * Can be any static function.
     */
    std::array<CallbackType, 2> callbacks{};

    /** @brief Variable controlling atomically if an entry contains a dispatch function */
    mutable std::atomic<Status> status_{Status::kFree};
};

} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_DISPATCHENTRY_HPP
