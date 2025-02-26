#include "x509/CertificateCreator.hpp"
#include "IpcConnectionHelper.hpp"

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
    auto conn = NewIpcConnection(ipc::CtxID::X509CertProvider,
                                 ipc::crypto_providers::PROVIDER_NOT_DEFINED);
    if (conn == nullptr)
    {
        return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);
    }

    return Certificate::Uptr{std::make_unique<CertificateImpl>(provider,
                                                               std::move(conn),
                                                               certInterfaceHandle,
                                                               decodedCert)};
}
} // namespace x509
} // namespace crypto
} // namespace ara
