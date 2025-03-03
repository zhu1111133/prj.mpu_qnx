/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTION_HPP_
#define AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTION_HPP_

#include <sys/types.h>

#include "Connection.hpp"
#include "Shm.hpp"
#include "Syscaller.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
class ConnectionImpl : public Connection
{
public:
    ConnectionImpl(const Syscaller& sys, const Acl& acl);

    CryptoDataType* GetTargetMem() const override;

    CtxID GetCtxId() const override;

    crypto_providers::CryptoProviderId GetServiceProvider() const override;

    std::uint64_t GetConnectionID() const override;

    bool GetPeerCredentials(PeerCredentials& credentials) const override;

    CryptoAlgId GetAlgId() const override;

    /**
     * @brief Send a request, header only
     * @param[in] buf: pointer to the request header
     * @param[in] bufSize: size of the memory pointed by header
     * @return true on success, false otherwise
     */
    bool Send(const void* buf, size_t bufSize) override;

    /**
     * @brief Receive response, header only
     * @param[out] buf: pointer to the response header
     * @param[in/out] bufSize: size of the memory pointed by header
     * @return true on success, false otherwise
     */
    bool Recv(void* buf, size_t& bufSize) override;

    /**
     * @brief Acquire needed resources(create unix socket, init shm etc.)
     * @param[in] id: id of calling the context
     * @return true on success, false otherwise
     */
    virtual core::Result<void> Init() = 0;

    /**
     * @brief Cleanup resources(close socket, release shm etc.)
     * @return true on success, false otherwise
     */
    virtual bool Deinit() = 0;

protected:
    /**
     * Check if there is an input to read from some file descriptors
     * @return true on success, false otherwise
     */
    virtual bool waitForIOEvent() = 0;

    int m_socketFd{-1};

    std::uint64_t m_ConnectionId{0UL};

    CtxID m_CtxId{CtxID::Invalid};

    crypto_providers::CryptoProviderId m_ServiceProvider{crypto_providers::PROVIDER_NOT_DEFINED};

    shm::Shm m_shm{};

    const Syscaller& mSys;
    const Acl& mAcl;

    CryptoAlgId mAlgId{kAlgIdUndefined};
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTION_HPP_ */
