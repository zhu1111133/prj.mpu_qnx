#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKCERTSIGNREQUEST_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKCERTSIGNREQUEST_HPP_

#include "cert_sign_request.h"
#include "gmock/gmock.h"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace x509
{
namespace ut
{
class MockCertSignRequest : public ara::crypto::x509::CertSignRequest
{
public:
    MOCK_METHOD(bool, Verify, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::Byte>>,
                ExportASN1CertSignRequest,
                (),
                (noexcept, override));
    MOCK_METHOD(unsigned, Version, (), (const, noexcept, override));
    MOCK_METHOD(const ara::crypto::cryp::Signature&, GetSignature, (), (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::Byte>>,
                ExportPublicly,
                (FormatId formatId),
                (const, noexcept, override));
    MOCK_METHOD(X509Provider&, MyProvider, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<std::reference_wrapper<const X509PublicKeyInfo>>,
                SubjectPubKey,
                (cryp::CryptoProvider::Uptr cryptoProvider),
                (const, noexcept, override));
    MOCK_METHOD(const X509DN&, SubjectDn, (), (const, noexcept, override));
    MOCK_METHOD(bool, IsCa, (), (const, noexcept, override));
    MOCK_METHOD(std::uint32_t, GetPathLimit, (), (const, noexcept, override));
    MOCK_METHOD(KeyConstraints, GetConstraints, (), (const, noexcept, override));
};
} // namespace ut
} // namespace x509
} // namespace crypto
} // namespace ara

#endif // SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKCERTSIGNREQUEST_HPP_
