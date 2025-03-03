#ifndef MOCKENCODER_HPP
#define MOCKENCODER_HPP

#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "x509/X509ProviderHandler.hpp"

namespace ara
{
namespace crypto
{
namespace x509
{
namespace test
{
class MockLoadCertificate
{
public:
    MockLoadCertificate()
    {
        ON_CALL(*this, LoadCertificate)
            .WillByDefault(::testing::Return(testing::ByMove(
                core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault))));
    }

    MOCK_METHOD(core::Result<Certificate::Uptr>,
                LoadCertificate,
                (X509Provider * provider, const ara::core::InstanceSpecifier& iSpecify),
                ());
};

extern MockLoadCertificate* p_MockLoadCertificate;

} // namespace test
} // namespace x509
} // namespace crypto
} // namespace ara

#endif // MOCKDECODER_HPP
