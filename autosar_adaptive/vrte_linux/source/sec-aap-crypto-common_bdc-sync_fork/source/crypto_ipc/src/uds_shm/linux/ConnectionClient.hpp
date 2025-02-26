/*
 * IpcConnectionClient.hpp
 *
 *  Created on: Jan 28, 2021
 *      Author: silvi
 */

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
                     CtxID ctxId,
                     crypto_providers::CryptoProviderId provider,
                     CryptoAlgId algId = kAlgIdUndefined);

    ConnectionClient(const ConnectionClient&) = delete;
    ConnectionClient& operator=(const ConnectionClient&) = delete;
    ConnectionClient(ConnectionClient&&) = delete;
    ConnectionClient& operator=(ConnectionClient&&) = delete;

    bool Init() override;

    bool Deinit() override;

protected:
    bool waitForIOEvent() override;

private:
    /**
     * @brief Create UNIX domain socket
     * @return true on success, false otherwise
     */
    bool createSocket();

    bool performHandshake();
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_CLIENT_SRC_IPCCONNECTIONCLIENT_HPP_ */
