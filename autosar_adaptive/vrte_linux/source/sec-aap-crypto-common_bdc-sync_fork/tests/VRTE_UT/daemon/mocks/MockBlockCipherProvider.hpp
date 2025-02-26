#ifndef DAEMON_MOCKS_MOCKKEYDECRYPTORPRIVATE_HPP
#define DAEMON_MOCKS_MOCKKEYDECRYPTORPRIVATE_HPP

#include <gmock/gmock.h>

#include "providers/BlockCipher.hpp"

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

class MockBlockCipherProvider : public providers::BlockCipher
{
public:
    MockBlockCipherProvider()
    {
        // set default return values
        ON_CALL(*this, SetKey).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, ProcessBlock).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, ProcessBlocks).WillByDefault(Return(CryptoErrc::kNoError));
    }

    MOCK_METHOD(ara::crypto::CryptoErrc,
                SetKey,
                (std::uint32_t keyId, ara::crypto::CryptoTransform transform),
                (override));
    MOCK_METHOD(ara::crypto::CryptoErrc,
                ProcessBlock,
                (const std::uint8_t* in, std::uint8_t* out),
                (override));
    MOCK_METHOD(ara::crypto::CryptoErrc,
                ProcessBlocks,
                (const std::uint8_t* in,
                 const std::size_t inSize,
                 std::uint8_t* out,
                 const std::size_t outSize),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
