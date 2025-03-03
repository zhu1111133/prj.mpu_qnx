#include "MockCryptoProviderConfigParser.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{

using namespace ::testing;

MockCryptoProviderConfigParser* ptr;

MockCryptoProviderConfigParser::MockCryptoProviderConfigParser()
{
    ptr = this;
    ON_CALL(*this, Parse)
        .WillByDefault(
            Return(core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue()));
}

MockCryptoProviderConfigParser::~MockCryptoProviderConfigParser()
{
    ptr = nullptr;
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
