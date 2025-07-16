#ifndef DAEMON_MOCKS_MOCKKEYDECRYPTORPRIVATEPROVIDER_HPP
#define DAEMON_MOCKS_MOCKKEYDECRYPTORPRIVATEPROVIDER_HPP

#include <gmock/gmock.h>

#include "providers/DecryptorPrivate.hpp"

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

class MockDecryptorPrivateProvider : public providers::DecryptorPrivate
{
public:
    MockDecryptorPrivateProvider()
    {
        // set default return values
        ON_CALL(*this, SetKey).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, ProcessBlock).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
    }

    MOCK_METHOD(ara::crypto::CryptoErrc, SetKey, (const std::uint32_t iKeyGuid), (override));
    MOCK_METHOD(ara::crypto::CryptoErrc,
                ProcessBlock,
                (const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize),
                (override));
    MOCK_METHOD(ara::crypto::CryptoErrc,
                ProcessBlockWithoutPadding,
                (const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
