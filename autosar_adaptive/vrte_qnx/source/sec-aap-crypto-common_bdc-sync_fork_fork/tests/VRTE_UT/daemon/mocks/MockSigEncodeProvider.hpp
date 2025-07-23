#ifndef DAEMON_MOCKS_MOCKSIGENCODEPROVIDER_HPP
#define DAEMON_MOCKS_MOCKSIGENCODEPROVIDER_HPP

#include "ara/crypto/common/crypto_error_domain.h"
#include "providers/SigEncode.hpp"
#include <gmock/gmock.h>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;
using namespace svc::crypto;

class MockSigEncodeProvider : public providers::SigEncode
{
public:
    MockSigEncodeProvider()
    {
        // set default return values
        ON_CALL(*this, SetKey).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, SignAndEncode).WillByDefault(Return(CryptoErrc::kNoError));
    }

    MOCK_METHOD(CryptoErrc, SetKey, (std::uint32_t id), (override));

    MOCK_METHOD(CryptoErrc,
                SignAndEncode,
                (const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
