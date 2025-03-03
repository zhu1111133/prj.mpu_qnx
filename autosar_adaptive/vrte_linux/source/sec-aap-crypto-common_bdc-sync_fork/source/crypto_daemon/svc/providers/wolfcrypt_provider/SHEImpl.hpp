#ifndef CRYPTO_DAEMON_PROVIDERS_WOLFSSL_SHEIMPL_HPP
#define CRYPTO_DAEMON_PROVIDERS_WOLFSSL_SHEIMPL_HPP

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
    SHEImpl(keystore::IKeyStorageProvider& ksp);

    ara::core::Result<void>
    Update(ara::crypto::ReadOnlyMemRegion input,
           uint64_t wrapperCtxId,
           keystore::IOInterfaceHandleType& dest,
           ara::crypto::ReadWriteMemRegion output,
           keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps);

private:
    keystore::IKeyStorageProvider& mKsp;
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
