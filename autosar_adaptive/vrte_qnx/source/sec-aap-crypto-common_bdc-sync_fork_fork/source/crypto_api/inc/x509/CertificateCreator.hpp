#ifndef SOURCE_CRYPTO_API_INC_CERTIFICATE_CERTIFICATECREATOR
#define SOURCE_CRYPTO_API_INC_CERTIFICATE_CERTIFICATECREATOR

#include "x509/ICertificateCreator.hpp"

namespace ara
{
namespace crypto
{
namespace x509
{
class CertificateCreator : public ICertificateCreator
{
public:
    CertificateCreator() = default;
    CertificateCreator(const CertificateCreator&) = delete;
    CertificateCreator(CertificateCreator&&) = delete;
    CertificateCreator& operator=(const CertificateCreator&) = delete;
    CertificateCreator& operator=(CertificateCreator&&) = delete;
    ~CertificateCreator() override = default;

    core::Result<Certificate::Uptr>
    CreateCertificate(X509Provider& provider,
                      uint32_t certInterfaceHandle,
                      const ara::crypto::ipc::certificateAttributes& decodedCert) override;
};
} // namespace x509
} // namespace crypto
} // namespace ara

#endif /* SOURCE_CRYPTO_API_INC_CERTIFICATE_CERTIFICATECREATOR */
