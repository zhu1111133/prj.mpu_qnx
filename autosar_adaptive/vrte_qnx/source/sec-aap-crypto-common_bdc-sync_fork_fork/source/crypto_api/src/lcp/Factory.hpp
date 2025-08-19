/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_SRC_LCP_FACTORY_HPP
#define CRYPTO_API_SRC_LCP_FACTORY_HPP

#include "Base.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace lcp
{

core::Result<Base::Uptr> Create(ipc::CtxID ctxId,
                                ipc::crypto_providers::CryptoProviderId provider,
                                CryptoAlgId algId = kAlgIdUndefined);

}
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
