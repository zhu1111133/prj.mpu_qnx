/// @copyright : 2022 Robert Bosch GmbH. All rights reserved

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
class TISocket
{
public:
    static_assert(!std::is_polymorphic<TSocket>::value,
                  "Only non-polymorphic classes can be accessed through interfaces.");

    /** @brief This is an interface, an object by itself must never exist. */
    TISocket()                         = delete;
    TISocket(const TISocket<TSocket>&) = delete;
    TISocket(TISocket<TSocket>&&)      = delete;

    /** @brief Allow implicit conversions back to the real type. */
    constexpr operator TSocket&()
    {
        return *reinterpret_cast<TSocket*>(this);
    }

    /** @brief Send a message over the socket. */
    template<typename T>
    inline ReturnCode trySend(const T& val)
    {
        return reinterpret_cast<TSocket*>(this)->template trySend<T>(val);
    }

    /** @brief Send function with in-place construction into the queue. */
    template<typename T, typename... Args>
    inline ReturnCode send_emplace(Args&&... args)
    {
        return reinterpret_cast<TSocket*>(this)->template send_emplace<T>(std::forward<Args>(args)...);
    }

    /**
     * @brief Send a message over without notification.
     *
     * @remark For benchmarks only.
     */
    template<typename T>
    inline ReturnCode send_no_notify(const T& val)
    {
        return reinterpret_cast<TSocket*>(this)->template send_no_notify<T>(val);
    }

    /**
     * @brief Send_emplace without notifiaction.
     *
     * @remark For benchmarks only.
     */
    template<typename T, typename... Args>
    inline ReturnCode send_emplace_no_notify(Args&&... args)
    {
        return reinterpret_cast<TSocket*>(this)->template send_emplace_no_notify<T>(std::forward<Args>(args)...);
    }

    /**
     * @brief Method to try to receive from a socket (non-blocking).
     */
    template<typename T>
    inline ReturnCode tryReceive(T& val)
    {
        return reinterpret_cast<TSocket*>(this)->template tryReceive<T>(val);
    }

    /** @brief Try to peek into the receive queue. */
    template<typename T>
    inline ReturnCode try_peek(T*& val)
    {
        return reinterpret_cast<TSocket*>(this)->template try_peek<T>(val);
    }

    /** @brief Pop from the receive queue without looking at the data again. */
    inline ReturnCode try_pop()
    {
        return reinterpret_cast<TSocket*>(this)->try_pop();
    }

    /**
     * @brief Wait for a receive notification.
     */
    inline void wait()
    {
        return reinterpret_cast<TSocket*>(this)->wait();
    }

    /**
     * @brief Notify the own rx channel.
     *
     * The self-notification can be used to stop a listener sitting on the socket.
     */
    inline void notifySelf()
    {
        return reinterpret_cast<TSocket*>(this)->notifySelf();
    }
};

} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_TISOCKET_HPP
