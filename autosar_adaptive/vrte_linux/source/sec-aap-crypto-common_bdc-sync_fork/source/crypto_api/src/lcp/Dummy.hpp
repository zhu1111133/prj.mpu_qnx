#ifndef CRYPTO_API_SRC_LCP_DUMMY_HPP
#define CRYPTO_API_SRC_LCP_DUMMY_HPP

#include "Base.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace lcp
{
class Dummy final : public Base
{
public:
    Dummy(ipc::CtxID ctxId, ipc::crypto_providers::CryptoProviderId provider, CryptoAlgId algId);

    core::Result<void> Init() override;
};

} // namespace lcp
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_INC_LOCALSVCPROVIDER_HPP_ */
