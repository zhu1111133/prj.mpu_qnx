#ifndef DAEMON_MOCKS_MOCKHASHFUNCPROVIDER_HPP
#define DAEMON_MOCKS_MOCKHASHFUNCPROVIDER_HPP

#include "crypto_error_domain.h"
#include "providers/KeyWrapper.hpp"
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

class MockKeyWrapperProvider : public providers::KeyWrapper
{
public:
    MockKeyWrapperProvider()
    {
        // set default return values
        ON_CALL(*this, SetKey).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, WrapKeyMaterial).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, UnwrapSeed).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, UnwrapKey).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, UnwrapData).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, WrapData).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
    }

    MOCK_METHOD(ara::crypto::CryptoErrc, SetKey, (std::uint32_t id), (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                WrapKeyMaterial,
                (std::uint32_t objId, std::uint8_t* out, size_t& outSize),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                UnwrapSeed,
                (const std::uint8_t* in,
                 size_t inSize,
                 std::uint64_t algId,
                 std::uint32_t allowedUsage,
                 std::uint32_t& keyId,
                 ara::crypto::Guid& generator,
                 std::size_t& keyActualSize,
                 std::uint64_t& version),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                UnwrapKey,
                (const std::uint8_t* in,
                 size_t inSize,
                 std::uint64_t algId,
                 std::uint32_t allowedUsage,
                 std::uint32_t& keyId1,
                 std::uint32_t& keyId2,
                 ara::crypto::Guid& generator,
                 std::size_t& keyActualSize1,
                 std::size_t& keyActualSize2,
                 std::uint64_t& version),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                UnwrapData,
                (const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                WrapData,
                (const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
