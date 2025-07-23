#include "SignatureExporter.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

ara::core::Result<std::size_t>
SignatureExporter::ExportPublicly(ara::crypto::Serializable::FormatId formatId,
                                  ara::crypto::CryptoAlgId algId,
                                  ksp::IKeyStorageProvider::CryptoMaterialDataType objData,
                                  ara::crypto::ReadWriteMemRegion out) noexcept
{
    return {};
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
