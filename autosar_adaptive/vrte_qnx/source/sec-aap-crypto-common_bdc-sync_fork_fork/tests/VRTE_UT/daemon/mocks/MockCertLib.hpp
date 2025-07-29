#ifndef TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTLIB
#define TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTLIB

#include "certificates/certlib/ICertLib.hpp"

#include <gmock/gmock.h>

namespace svc
{
namespace crypto
{
namespace certstore
{
class MockCertLib : public ICertLib
{
public:
    MockCertLib()
    {
        // set default return values
        ON_CALL(*this, VerifyCert)
            .WillByDefault(testing::Return(ara::crypto::x509::Certificate::Status::kValid));

        ON_CALL(*this, DecodeCertificate)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));

        ON_CALL(*this, CertificatePemToDer)
            .WillByDefault(testing::Return(ara::core::Result<std::vector<std::uint8_t>>::FromValue(
                std::vector<std::uint8_t>())));

        ON_CALL(*this, CertificateDerToPem)
            .WillByDefault(testing::Return(ara::core::Result<std::vector<std::uint8_t>>::FromValue(
                std::vector<std::uint8_t>())));

        ON_CALL(*this, MatchCertificateAttributes)
            .WillByDefault(testing::Return(ara::core::Result<bool>::FromValue(true)));
        
        ON_CALL(*this, ParseCustomCertExtensions)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
    };
    virtual ~MockCertLib(){};
    MOCK_METHOD(ara::crypto::x509::Certificate::Status,
                VerifyCert,
                (ara::crypto::ReadOnlyMemRegion,
                 ara::crypto::ReadOnlyMemRegion,
                 bool skipFlag,
                 time_t rootCertCustomTime,
                 time_t userCertCustomTime,
                 ara::crypto::Serializable::FormatId),
                (const override));
    MOCK_METHOD(ara::core::Result<void>,
                DecodeCertificate,
                (ara::crypto::ReadOnlyMemRegion rawCert,
                 ara::crypto::ipc::certificateAttributes& decodedCert),
                (const override));
    MOCK_METHOD(ara::core::Result<std::vector<uint8_t>>,
                CertificatePemToDer,
                (ara::crypto::ReadOnlyMemRegion),
                (const override));
    MOCK_METHOD(ara::core::Result<std::vector<uint8_t>>,
                CertificateDerToPem,
                (ara::crypto::ReadOnlyMemRegion),
                (const override));
    MOCK_METHOD(ara::core::Result<bool>,
                MatchCertificateAttributes,
                (ara::crypto::ReadOnlyMemRegion, const CertQuery&),
                (const override));
    MOCK_METHOD(ara::core::Result<void>,
                ParseCustomCertExtensions,
                (ara::crypto::ReadOnlyMemRegion rawCert,
                 ara::crypto::ipc::BuffInOut_t& buffExtensionOid),
                (const override));
};
} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTLIB */
