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

    MOCK_METHOD(CryptoErrc, SetKey, (const std::uint32_t keyGuid), (override));

    MOCK_METHOD(CryptoErrc,
                DecapsulateKey,
                (const std::uint8_t* input,
                 const size_t inputSize,
                 std::uint64_t kdfId,
                 ara::crypto::CryptoAlgId kekAlgId,
                 ara::crypto::CryptoAlgId keyingDataAlgId,
                 ara::crypto::AllowedUsageFlags allowedUsage,
                 std::uint32_t& keyId,
                 ara::crypto::Guid& keyGeneratorGuid,
                 std::uint64_t& keyVersionStamp,
                 size_t& keySize),
                (override));

    MOCK_METHOD(CryptoErrc,
                DecapsulateSeed,
                (const std::uint8_t* in,
                 const size_t inSize,
                 std::uint32_t& oKeyId,
                 size_t& outKeySize,
                 ara::crypto::Guid& outGeneratorGuid,
                 std::uint64_t& outVersionStamp),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
