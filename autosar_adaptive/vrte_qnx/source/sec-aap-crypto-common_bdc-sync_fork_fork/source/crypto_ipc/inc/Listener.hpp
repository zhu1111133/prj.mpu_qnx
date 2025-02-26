/// @copyright 2021 DENSO CORPORATION. All rights reserved.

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

/// Called when a new connection is received but before that connection is passed to its
/// own thread.
/// This is where the user can perform its init activities.
/// After this is called, the connection is considered properly initialized and functional.
using InitHandler = std::function<CryptoErrc(const Connection& conn)>;

/// Called after the @InitHandler.
/// This will run in its own thread and it must handle(mainly) the request/reply loop.
/// Things which can fail and must be handled in the @InitHandler.
using ConnectionHandler = std::function<void(Connection::Uptr&& conn)>;

class Listener
{
public:
    using Uptr = std::unique_ptr<Listener>;

    Listener() = default;

    virtual ~Listener() = default;

    /**
     * @brief Starts listening for incoming connections in a new thread using the InitHandler and
     * ConnectionHandler for any incoming request
     * @return -
     */
    virtual void Start(const InitHandler& initHandler,
                       const ConnectionHandler& connectionHandler) = 0;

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
