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
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto conn =
        NewIpcConnection(ipc::CtxID::X509CertProvider, ipc::crypto_providers::PROVIDER_NOT_DEFINED);
    if (!conn)
    {
        return core::Result<Certificate::Uptr>::FromError(conn.Error());
    }

    auto ptr = Certificate::Uptr{std::make_unique<CertificateImpl>(provider,
                                                               std::move(conn).Value(),
                                                               certInterfaceHandle,
                                                               decodedCert)};
    
    if(!ptr)
    {
        return core::Result<Certificate::Uptr>::FromError(CryptoErrorDomain::Errc::kBusyResource);
    }

    return ptr;
}
} // namespace x509
} // namespace crypto
} // namespace ara
