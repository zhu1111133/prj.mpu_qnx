/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include "x509/CertificateCreator.hpp"

namespace ara
{
namespace crypto
{
namespace x509
{
core::Result<Certificate::Uptr>
CertificateCreator::CreateCertificate(X509Provider& provider,
                                      uint32_t certInterfaceHandle,
                                      const ara::crypto::ipc::certificateAttributes& decodedCert)
{
    return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);
}
} // namespace x509
} // namespace crypto
} // namespace ara
