#include "Dummy.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace lcp
{
Dummy::Dummy(ipc::CtxID ctxId, ipc::crypto_providers::CryptoProviderId provider, CryptoAlgId algId):
    Base(ctxId, provider, algId)
{
}

core::Result<void> Dummy::Init()
{
    // here do initialization and switch on ctxId to create appropriate handler, provider etc.
    return {};
}

} // namespace lcp
} // namespace cryp
} // namespace crypto
} // namespace ara
