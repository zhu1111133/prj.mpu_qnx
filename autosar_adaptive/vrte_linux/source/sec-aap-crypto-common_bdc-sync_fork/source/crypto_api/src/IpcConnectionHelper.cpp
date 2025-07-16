#include "IpcConnectionHelper.hpp"

#include "ConnectionFactory.hpp"
#include "lcp/Factory.hpp"

namespace ara
{
namespace crypto
{
ipc::Connection::Uptr NewIpcConnection(ipc::CtxID ctxId,
                                       ipc::crypto_providers::CryptoProviderId provider,
                                       CryptoAlgId algId)
{
    ipc::Connection::Uptr con;

    switch (provider)
    {
    case ipc::crypto_providers::PROVIDER_NOT_DEFINED:
        // KSP and X509
        con = ipc::Connect(ctxId, provider, algId);
        break;
    case ipc::crypto_providers::WOLFCRYPT_PROVIDER:
        con = ipc::Connect(ctxId, provider, algId);
        break;
    case ipc::crypto_providers::DUMMY_CP:
        con = ipc::Connect(ctxId, provider, algId);
        break;
    case ipc::crypto_providers::DUMMY_LCP:
    {
        auto connection = cryp::lcp::Create(ctxId, provider, algId);
        if (connection.get() == nullptr)
        {
            return nullptr;
        }
        auto res = connection->Init();
        if (!res)
        {
            return nullptr;
        }
        con = ipc::Connection::Uptr(std::move(connection));
        break;
    }
    default:
        con = nullptr;
        break;
    }
    return con;
}

} // namespace crypto
} // namespace ara
