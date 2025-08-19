/// @copyright  2024 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_PUBLIC_KEY_EXPORTER_HPP
#define CRYPTO_SERVICE_SVC_PROVIDERS_PUBLIC_KEY_EXPORTER_HPP

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include "ara/crypto/common/serializable.h"
#include "ksp/IKeyStorageProvider.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

class PublicKeyExporter final
{
public:
    static ara::core::Result<std::size_t>
    ExportPublicly(ara::crypto::Serializable::FormatId formatId,
                   ara::crypto::CryptoAlgId algId,
                   ksp::IKeyStorageProvider::CryptoMaterialDataType data,
                   ara::crypto::ReadWriteMemRegion out) noexcept;
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
