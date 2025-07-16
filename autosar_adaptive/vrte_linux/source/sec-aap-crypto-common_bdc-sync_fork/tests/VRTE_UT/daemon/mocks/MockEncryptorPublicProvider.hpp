#ifndef DAEMON_MOCKS_MOCKENCRYPTORPUBLIC_HPP
#define DAEMON_MOCKS_MOCKENCRYPTORPUBLIC_HPP

// keep this as first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

#include "providers/EncryptorPublic.hpp"
#include "wolfssl/wolfcrypt/rsa.h"
#include <wolfssl/options.h>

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

class MockEncryptorPublicProvider : public providers::EncryptorPublic
{
public:
    MockEncryptorPublicProvider()
    {
        // set default return values
        ON_CALL(*this, SetKey).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, ProcessBlock).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, ProcessBlockWithoutPadding)
            .WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, GetKey).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, processBlock).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
    }

    MOCK_METHOD(ara::crypto::CryptoErrc, SetKey, (const std::uint32_t keyId), (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                ProcessBlock,
                (const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                ProcessBlockWithoutPadding,
                (const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize));

    MOCK_METHOD(ara::crypto::CryptoErrc, GetKey, (RsaKey * key));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                processBlock,
                (bool withPadding,
                 const std::uint8_t* in,
                 size_t inSize,
                 std::uint8_t* out,
                 size_t& outSize));

};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
