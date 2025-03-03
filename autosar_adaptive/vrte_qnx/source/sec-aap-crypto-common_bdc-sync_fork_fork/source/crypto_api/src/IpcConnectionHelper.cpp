/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "IpcConnectionHelper.hpp"

#include "ConnectionFactory.hpp"
#include "CryptoLog.hpp"
#include "lcp/Factory.hpp"

namespace ara
{
namespace crypto
{

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number of parameters", true);
// clang-format on
core::Result<ipc::Connection::Uptr>
NewIpcConnection(ipc::CtxID ctxId,
                 ipc::crypto_providers::CryptoProviderId provider,
                 CryptoAlgId algId,
                 uint32_t timeout)
{
    if (ipc::crypto_providers::DUMMY_LCP == provider)
    {
        auto createRes = cryp::lcp::Create(ctxId, provider, algId);
        if (!createRes)
        {
            return core::Result<ipc::Connection::Uptr>::FromError(createRes.Error());
        }

        const auto initRes = createRes.Value()->Init();
        if (!initRes)
        {
            return core::Result<ipc::Connection::Uptr>::FromError(initRes.Error());
        }
        return ipc::Connection::Uptr(std::move(createRes).Value());
    }

    auto connectRes = ipc::Connect(ctxId, provider, algId, timeout);
    if (!connectRes)
    {
        return core::Result<ipc::Connection::Uptr>::FromError(connectRes.Error());
    }

    return std::move(connectRes).Value();
}

} // namespace crypto
} // namespace ara
