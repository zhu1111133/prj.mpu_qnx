#ifndef DAEMON_MOCKS_MOCKKEYDECAPSULATORPROVIDER_HPP
#define DAEMON_MOCKS_MOCKKEYDECAPSULATORPROVIDER_HPP

#include <gmock/gmock.h>

#include "providers/KeyDecapsulator.hpp"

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

class MockKeyDecapsulatorProvider : public providers::KeyDecapsulator
{
public:
    MockKeyDecapsulatorProvider()
    {
        // set default return values
        ON_CALL(*this, SetKey).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, DecapsulateKey).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, DecapsulateSeed).WillByDefault(Return(CryptoErrc::kNoError));
    }

    MOCK_METHOD(CryptoErrc, SetKey, (const std::uint32_t keyId), (override));

    MOCK_METHOD(CryptoErrc,
                DecapsulateKey,
                (const ara::crypto::ReadOnlyMemRegion in,
                 const std::uint64_t kdfId,
                 const ara::crypto::CryptoAlgId kekAlgId,
                 const ara::crypto::CryptoAlgId keyingDataAlgId,
                 const ara::crypto::AllowedUsageFlags allowedUsage,
                 std::uint32_t& keyId,
                 size_t& keySize,
                 ara::crypto::CryptoObjectUid& couid),
                (override));

    MOCK_METHOD(CryptoErrc,
                DecapsulateSeed,
                (const ara::crypto::ReadOnlyMemRegion in,
                 std::uint32_t& keyId,
                 size_t& keySize,
                 ara::crypto::CryptoObjectUid& couid),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
