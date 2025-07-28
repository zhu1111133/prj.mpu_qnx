/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTIONCLIENT_HPP_
#define AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTIONCLIENT_HPP_

#include "ConnectionImpl.hpp"
#include "ara/crypto/common/base_id_types.h"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
class ConnectionClient : public ConnectionImpl
{
public:
    ~ConnectionClient() override;
    ConnectionClient(const Syscaller& sys,
                     const Acl& acl,
                     CtxID ctxId,
                     crypto_providers::CryptoProviderId provider,
                     CryptoAlgId algId = kAlgIdUndefined,
                     uint32_t timeout = kDefaultTimeout);

    ConnectionClient(const ConnectionClient&) = delete;
    ConnectionClient& operator=(const ConnectionClient&) = delete;
    ConnectionClient(ConnectionClient&&) = delete;
    ConnectionClient& operator=(ConnectionClient&&) = delete;

    core::Result<void> Init() override;

    bool Deinit() override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

protected:
    bool waitForIOEvent() override;

private:
    /**
     * @brief Create UNIX domain socket
     * @return true on success, false otherwise
     */
    bool createSocket();

    core::Result<void> performHandshake();

    uint32_t mTimeoutMs{0U};
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTIONCLIENT_HPP_ */
