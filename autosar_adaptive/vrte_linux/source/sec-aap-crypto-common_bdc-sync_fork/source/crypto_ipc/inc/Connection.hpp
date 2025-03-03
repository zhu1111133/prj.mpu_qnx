/*
 * ConnectionInterface.hpp
 *
 *  Created on: Jan 22, 2021
 *      Author: silvi
 */

#ifndef AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_INC_CONNECTION_HPP_
#define AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_INC_CONNECTION_HPP_

#include <sys/types.h>

#include <memory>

#include "IpcCommonTypes.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{

struct PeerCredentials
{
    uid_t Uid{};
    gid_t Gid{};
};

class Connection
{
public:
    using Uptr = std::unique_ptr<Connection>;

    Connection() = default;

    Connection(const Connection&) = delete;
    Connection& operator=(const Connection&) = delete;
    Connection(Connection&&) = delete;
    Connection& operator=(Connection&&) = delete;

    virtual ~Connection() = default;

    /**
     * @brief Get the address of the allocated shared memory region
     * @return pointer to allocated shared memory region of type CryptoDataType
     */
    virtual CryptoDataType* GetTargetMem() const = 0;

    /**
     * @brief Get the Context ID of this connection
     * @return Conext ID of the connection initialized
     */
    virtual CtxID GetCtxId() const = 0;

    /**
     * @brief Get the service provider(wolfcrypt, botan etc.) for this connection
     * @return type of service provider
     */
    virtual crypto_providers::CryptoProviderId GetServiceProvider() const = 0;

    /**
     * @brief Get the unique ID for this connection
     * @return unique ID
     */
    virtual std::uint64_t GetConnectionID() const = 0;

    /**
     * @brief Get the peer credentials for this connection
     * @return true on success, false otherwise
     */
    virtual bool GetPeerCredentials(PeerCredentials& credentials) const = 0;

    /**
     * @brief Get associated CryptoAlgId for this connection
     * @return associated CryptoAlgId
     */
    virtual CryptoAlgId GetAlgId() const = 0;

    /**
     * @brief Send a request, header only
     * @param[in] buf: pointer to the request header
     * @param[in] bufSize: size of the memory pointed by header
     * @return true on success, false otherwise
     */
    virtual bool Send(const void* buf, size_t bufSize) = 0;

    /**
     * @brief Receive response, header only
     * @param[out] buf: pointer to the response header
     * @param[in/out] bufSize: size of the memory pointed by header
     * @return true on success, false otherwise
     */
    virtual bool Recv(void* buf, size_t& bufSize) = 0;
};

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_INC_CONNECTION_HPP_ */
