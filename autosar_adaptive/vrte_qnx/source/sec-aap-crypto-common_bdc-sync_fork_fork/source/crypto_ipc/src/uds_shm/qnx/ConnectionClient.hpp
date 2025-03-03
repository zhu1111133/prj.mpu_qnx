/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_IPC_SRC_UDSSHM_QNX_CONNECTIONCLIENT_HPP
#define CRYPTO_IPC_SRC_UDSSHM_QNX_CONNECTIONCLIENT_HPP

#include "ConnectionImpl.hpp"
#include "ara/crypto/common/base_id_types.h"
#include "qnx/Message.hpp"
#include <cstddef>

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
                     const Acl& acl,
                     CtxID ctxId,
                     crypto_providers::CryptoProviderId provider,
                     CryptoAlgId algId = kAlgIdUndefined,
                     uint32_t timeout = kDefaultTimeout);

    ~ConnectionClient() override;
    ConnectionClient(const ConnectionClient&) = delete;
    ConnectionClient& operator=(const ConnectionClient&) = delete;
    ConnectionClient(ConnectionClient&&) = delete;
    ConnectionClient& operator=(ConnectionClient&&) = delete;

    bool GetPeerCredentials(PeerCredentials& credentials) const override;

    core::Result<void> Init() override;
    bool Deinit() override;

    bool Send(const void* buf, size_t bufSize) override;
    bool Recv(void* buf, size_t& bufSize) override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    core::Result<void> performHandshake();

    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type - #60503 #60506", false)
    // clang-format on
    Message<IPCRequest> mReq{};

    uint64_t mTimeoutNs{0U};
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
