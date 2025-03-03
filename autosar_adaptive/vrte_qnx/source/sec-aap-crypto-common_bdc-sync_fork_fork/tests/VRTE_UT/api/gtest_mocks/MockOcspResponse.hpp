#ifndef SRC_CRYPTO_API_UNIT_TESTS_STUBS_OCSPRESPONSE_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_STUBS_OCSPRESPONSE_HPP_
#include "ocsp_response.h"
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
class MockOcspResponse : public OcspResponse
{
    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::Byte>>,
                ExportPublicly,
                (FormatId formatId),
                (const, noexcept, override));
    MOCK_METHOD(X509Provider&, MyProvider, (), (const, noexcept, override));
    MOCK_METHOD(std::uint32_t, Version, (), (const, noexcept, override));
};

} // namespace ut
} // namespace x509
} // namespace crypto
} // namespace ara

#endif // SRC_CRYPTO_API_UNIT_TESTS_STUBS_OCSPRESPONSE_HPP_
