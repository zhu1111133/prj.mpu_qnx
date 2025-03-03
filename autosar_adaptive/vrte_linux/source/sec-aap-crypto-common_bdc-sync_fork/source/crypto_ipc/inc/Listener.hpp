/*
 * ListenerInterface.hpp
 *
 *  Created on: Jan 22, 2021
 *      Author: silvi
 */

#ifndef AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_INC_LISTENER_HPP_
#define AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_INC_LISTENER_HPP_

#include <functional>
#include <memory>

#include "Connection.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
using ConnectionHandler = std::function<void(Connection::Uptr)>;

class Listener
{
public:
    using Uptr = std::unique_ptr<Listener>;

    Listener() = default;

    virtual ~Listener() = default;

    /**
     * @brief Starts listening for incoming connections in a new thread using the ConnectionHandler
     * for any incoming request
     * @return -
     */
    virtual void Start(const ConnectionHandler& handler) = 0;
    /**
     * @brief Stops listening for incoming connections and joins the listener thread.
     * @return -
     */
    virtual void Stop() = 0;

protected:
    Listener(const Listener&) = default;
    Listener& operator=(const Listener&) = default;
    Listener(Listener&&) = default;
    Listener& operator=(Listener&&) = default;
};

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_INC_LISTENER_HPP_ */
