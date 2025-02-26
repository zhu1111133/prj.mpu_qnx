/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_PROVIDERS_WOLFSSL_SHEIMPL_HPP
#define CRYPTO_DAEMON_PROVIDERS_WOLFSSL_SHEIMPL_HPP

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/mem_region.h"
#include "ksp/IKeyStorageProvider.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

class SHEImpl final
{
public:
    SHEImpl(ksp::IKeyStorageProvider& ksp);

    ara::core::Result<void>
    Update(ara::crypto::ReadOnlyMemRegion input,
           uint64_t wrapperCtxId,
           ksp::IOInterfaceHandleType& dest,
           ara::crypto::ReadWriteMemRegion output,
           ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps);

private:
    ksp::IKeyStorageProvider& mKsp;
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
