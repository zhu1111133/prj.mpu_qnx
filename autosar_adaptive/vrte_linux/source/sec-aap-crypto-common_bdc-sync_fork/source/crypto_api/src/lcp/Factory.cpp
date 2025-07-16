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
std::unique_ptr<Base> Create(ipc::CtxID ctxId, ipc::crypto_providers::CryptoProviderId provider, CryptoAlgId algId)
{
    if (provider == ara::crypto::ipc::crypto_providers::DUMMY_LCP)
    {
        return std::make_unique<Dummy>(ctxId, provider, algId);
    }

    CLOG_ERROR("given provider is not valid for LCP");
    return nullptr;
}

} // namespace lcp
} // namespace cryp
} // namespace crypto
} // namespace ara
