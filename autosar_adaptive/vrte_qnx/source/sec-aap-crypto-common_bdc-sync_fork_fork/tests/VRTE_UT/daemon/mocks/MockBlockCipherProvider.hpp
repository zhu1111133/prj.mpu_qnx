#ifndef DAEMON_MOCKS_MOCKBLOCKCIPHERPROVIDER_HPP
#define DAEMON_MOCKS_MOCKBLOCKCIPHERPROVIDER_HPP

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
        ON_CALL(*this, ProcessBlocks).WillByDefault(Return(CryptoErrc::kNoError));
    }

    MOCK_METHOD(ara::crypto::CryptoErrc,
                SetKey,
                (std::uint32_t keyId, CryptoTransform transform),
                (override));
    MOCK_METHOD(ara::crypto::CryptoErrc,
                ProcessBlocks,
                (const ReadOnlyMemRegion in, ReadWriteMemRegion out),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
