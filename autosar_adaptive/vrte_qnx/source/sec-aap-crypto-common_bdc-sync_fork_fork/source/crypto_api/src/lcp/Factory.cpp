/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "Factory.hpp"

#include "CryptoLog.hpp"
#include "Dummy.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace lcp
{

core::Result<Base::Uptr>
Create(ipc::CtxID ctxId, ipc::crypto_providers::CryptoProviderId provider, CryptoAlgId algId)
{
    if (provider == ara::crypto::ipc::crypto_providers::DUMMY_LCP)
    {
        return {std::make_unique<Dummy>(ctxId, provider, algId)};
    }

    LOG_ERROR << "given provider is not valid for LCP";

    return core::Result<Base::Uptr>::FromError(CryptoErrc::kUnsupported);
}

} // namespace lcp
} // namespace cryp
} // namespace crypto
} // namespace ara
