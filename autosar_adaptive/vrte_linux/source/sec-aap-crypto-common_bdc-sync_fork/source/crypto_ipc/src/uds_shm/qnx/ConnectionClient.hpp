#ifndef CRYPTO_IPC_SRC_UDSSHM_QNX_CONNECTIONCLIENT_HPP
#define CRYPTO_IPC_SRC_UDSSHM_QNX_CONNECTIONCLIENT_HPP

#include "ConnectionImpl.hpp"
#include "ara/crypto/common/base_id_types.h"
#include "qnx/Message.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

class ConnectionClient final : public ConnectionImpl
{
public:
    ConnectionClient(const Syscaller& sys,
                     CtxID ctxId,
                     crypto_providers::CryptoProviderId provider,
                     CryptoAlgId algId = kAlgIdUndefined);

    ~ConnectionClient() override;
    ConnectionClient(const ConnectionClient&) = delete;
    ConnectionClient& operator=(const ConnectionClient&) = delete;
    ConnectionClient(ConnectionClient&&) = delete;
    ConnectionClient& operator=(ConnectionClient&&) = delete;

    bool Init() override;
    bool Deinit() override;

    bool Send(const void* buf, size_t bufSize) override;
    bool Recv(void* buf, size_t& bufSize) override;

private:
    bool performHandshake();

    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type", false)
    // clang-format on
    Message<IPCRequest> mReq{};
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
