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

#ifndef PIPC_NETWORK_TISOCKET_HPP
#define PIPC_NETWORK_TISOCKET_HPP

#include "pipc/ReturnCode.hpp"
#include "pipc/e2e/Trusted.hpp"

#include <utility>

namespace pipc
{
namespace network
{
/**
 * @brief Template interface for a socket.
 *
 * @todo
 * Clean up the notify handling. It probably shouldn't be a separate
 * send function, instead another template parameter TNotifier.
 */
template<typename TSocket>
class TISocket final
{
public:
    static_assert(!std::is_polymorphic<TSocket>::value,
                  "Only non-polymorphic classes can be accessed through interfaces.");

    /** @brief This is an interface, an object by itself must never exist. */
    TISocket() = delete;

    /** @brief Copy constructor not allowed. */
    TISocket(const TISocket&) = delete;

    /** @brief Move constructor not allowed. */
    TISocket(TISocket&&) = delete;

    /** @brief Deleted destructor to comply to rule of five. */
    ~TISocket() = delete;

    /** @brief Copy assignment operator not allowed. */
    TISocket& operator=(const TISocket&) = delete;

    /** @brief Move assignment operator not allowed. */
    TISocket& operator=(TISocket&&) = delete;

    /*
    Rationale for RULECHECKER_comment check_reinterpret_cast below:
    Generally speaking, a TISocket object is reinterpreted as the original SdSocket object. Thus, the original
    functionality of the SdSocket object can be accessed again. Elsewhere in the code, the SdSocket object was casted
    into a more generic TISocket object. Thus, the reiniterpret_cast is well defined.
    */

    /** @brief Allow explicit conversions back to the real type. */
    explicit constexpr operator TSocket&()
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The current TISocket object is interpreted as a specific TSocket object. See rationale.", true) */
        // clang-format on
        return *reinterpret_cast<TSocket*>(this);
    }

    /** @brief Send a message over the socket. */
    template<typename T>
    inline ReturnCode trySend(const T& val)
    {
        return static_cast<TSocket&>(*this).template trySend<T>(val);
    }

    /** @brief Send function with in-place construction into the queue. */
    template<typename T, typename... Args>
    ReturnCode trySendEmplace(Args&&... args)
    {
        return static_cast<TSocket&>(*this).template trySendEmplace<T>(std::forward<Args>(args)...);
    }

    /**
     * @brief Method to try to receive from a socket (non-blocking).
     */
    template<typename T>
    inline ReturnCode tryReceive(T& val)
    {
        return static_cast<TSocket&>(*this).template tryReceive<T>(val);
    }

    /** @brief Try to peek into the receive queue. */
    template<typename T>
    inline ReturnCode tryPeek(T*& val)
    {
        return static_cast<TSocket&>(*this).template tryPeek<T>(val);
    }

    /** @brief Pop from the receive queue without looking at the data again. */
    ReturnCode tryPop()
    {
        return static_cast<TSocket&>(*this).tryPop();
    }

    /**
     * @brief Wait for a receive notification.
     */
    inline void wait()
    {
        return static_cast<TSocket&>(*this).wait();
    }

    /**
     * @brief Notify the own rx channel.
     *
     * The self-notification can be used to stop a listener sitting on the socket.
     */
    inline void notifySelf()
    {
        return static_cast<TSocket&>(*this).notifySelf();
    }

    /** @brief Returns an approximation of the TX Channel fill level. */
    bool isHalfFull() const
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The current TISocket object is interpreted as a specific TSocket object. See rationale.", true) */
        // clang-format on
        return reinterpret_cast<const TSocket*>(this)->isHalfFull();
    }
};

} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_TISOCKET_HPP
