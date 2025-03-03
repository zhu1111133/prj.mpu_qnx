#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_X509DNIMP_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_X509DNIMP_HPP_

#include "ara/crypto/x509/x509_dn.h"
#include "gmock/gmock.h"
namespace ara
{
namespace crypto
{
namespace x509
{
namespace ut
{
class HelperCertificateImpl : public CertificateImpl
{
public:
    HelperCertificateImpl(ara::crypto::x509::X509DN* ObjX509SubjectDN,
                          X509Provider& provider,
                          ipc::Connection::Uptr conn,
                          uint32_t certInterfaceHandle,
                          const ara::crypto::ipc::certificateAttributes& decodedCert):
        CertificateImpl(provider, std::move(conn), certInterfaceHandle, decodedCert),
        tmp{ObjX509SubjectDN}

    {
        mObjX509SubjectDN = std::move(tmp);
    }

private:
    X509DN::Uptrc tmp;
};

class MockX509DnImpl : public X509DN
{
public:
    MOCK_METHOD(X509Provider&, MyProvider, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::Byte>>,
                ExportPublicly,
                (FormatId formatId),
                (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::String>, GetDnString, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, SetDn, (ara::core::StringView dn), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::String>,
                GetAttribute,
                (AttributeId id),
                (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                SetAttribute,
                (AttributeId id, ara::core::StringView attribute),
                (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::String>,
                GetAttribute,
                (AttributeId id, unsigned index),
                (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                SetAttribute,
                (AttributeId id, unsigned index, ara::core::StringView attribute),
                (noexcept, override));
    bool operator==(const X509DN& other) const noexcept
    {
        return true;
    }
};
} // namespace ut
} // namespace x509
} // namespace crypto
} // namespace ara
#endif // SRC_CRYPTO_API_UNIT_TESTS_MOCKS_X509DNIMP_HPP_
