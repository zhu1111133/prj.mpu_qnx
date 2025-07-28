#ifndef SOURCE_CRYPTO_API_INC_CERTIFICATE_ICERTIFICATECREATOR
#define SOURCE_CRYPTO_API_INC_CERTIFICATE_ICERTIFICATECREATOR

#include "ara/crypto/x509/certificate.h"

#include "x509/CertificateHandler.hpp"
#include "x509/CertificateImpl.hpp"
#include "x509/X509DNImpl.hpp"
#include "x509/X509PublicKeyInfoImpl.hpp"

#include <memory>

namespace ara
{
namespace crypto
{
namespace x509
{
class ICertificateCreator
{
public:
    ICertificateCreator() = default;
    virtual ~ICertificateCreator() = default;
    ICertificateCreator(const ICertificateCreator&) = delete;
    ICertificateCreator& operator=(const ICertificateCreator&) = delete;
    ICertificateCreator(ICertificateCreator&&) = delete;
    ICertificateCreator& operator=(ICertificateCreator&&) = delete;
    virtual core::Result<Certificate::Uptr>
    CreateCertificate(X509Provider& provider,
                      uint32_t certInterfaceHandle,
                      const ara::crypto::ipc::certificateAttributes& decodedCert) = 0;
};

} // namespace x509
} // namespace crypto
} // namespace ara

#endif /* SOURCE_CRYPTO_API_INC_CERTIFICATE_ICERTIFICATECREATOR */
