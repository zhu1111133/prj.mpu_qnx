/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_SRC_LCP_BASE_HPP
#define CRYPTO_API_SRC_LCP_BASE_HPP

#include "Connection.hpp"
#include "ara/core/result.h"
#include "handlers/Handler.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace lcp
{

class Base : public ipc::Connection
{
public:
    using Uptr = std::unique_ptr<Base>;

    Base(ipc::CtxID ctxId, ipc::crypto_providers::CryptoProviderId provider, CryptoAlgId algId);

    ipc::CryptoDataType* GetTargetMem() const override;
    ipc::CtxID GetCtxId() const override;
    ipc::crypto_providers::CryptoProviderId GetServiceProvider() const override;
    std::uint64_t GetConnectionID() const override;
    bool GetPeerCredentials(ipc::PeerCredentials& credentials) const override;
    CryptoAlgId GetAlgId() const override;

    bool Send(const void* buf, size_t bufSize) override;
    bool Recv(void* buf, size_t& bufSize) override;

    virtual core::Result<void> Init() = 0;

protected:
    std::unique_ptr<ipc::CryptoDataType> mData{};
    ipc::CtxID mCtxId{};
    ipc::crypto_providers::CryptoProviderId mProvider{};
    ipc::IPCReturnCode mErr{ipc::IPCReturnCode::NO_ERROR};
    std::uint64_t mConnectionId{};
    CryptoAlgId mAlgId{};
    svc::crypto::handlers::Handler::Uptr mSvcHandler{};
};

} // namespace lcp
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
