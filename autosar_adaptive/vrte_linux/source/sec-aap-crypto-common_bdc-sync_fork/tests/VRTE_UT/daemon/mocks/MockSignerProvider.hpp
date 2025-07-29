#ifndef DAEMON_MOCKS_MOCKSIGNERPROVIDER_HPP
#define DAEMON_MOCKS_MOCKSIGNERPROVIDER_HPP

#include <gmock/gmock.h>

#include "providers/Signer.hpp"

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

class MockSignerProvider : public providers::Signer
{
public:
    MockSignerProvider()
    {
        // set default return values
        ON_CALL(*this, SetKey).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Sign).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, SignPreHashed).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, SignPreHashedWithValue).WillByDefault(Return(CryptoErrc::kNoError));
    }

    MOCK_METHOD(CryptoErrc, SetKey, (std::uint32_t id), (override));

    MOCK_METHOD(CryptoErrc,
                Sign,
                (const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize),
                (override));

    MOCK_METHOD(CryptoErrc,
                SignPreHashed,
                (std::uint64_t hashFuncId,
                 std::uint32_t& keyId,
                 ara::crypto::Guid& generator,
                 std::uint64_t& version,
                 size_t& signatureSize),
                (override));

    MOCK_METHOD(CryptoErrc,
                SignPreHashedWithValue,
                (const std::uint8_t* in,
                 std::size_t inSize,
                 std::uint32_t& keyId,
                 ara::crypto::Guid& generator,
                 std::uint64_t& version,
                 size_t& signatureSize),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
