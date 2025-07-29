#ifndef DAEMON_MOCKS_MOCKRNGPROVIDER_HPP
#define DAEMON_MOCKS_MOCKRNGPROVIDER_HPP

#include "providers/Rng.hpp"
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

class MockRngProvider : public providers::Rng
{
public:
    MockRngProvider()
    {
        // set default return values
        ON_CALL(*this, Init).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Generate).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Free).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, IsGlobalInitialized).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, SetKey).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, AddEntropy).WillByDefault(Return(CryptoErrc::kNoError));
    }

    MOCK_METHOD(CryptoErrc, Init, (), (override));
    MOCK_METHOD(CryptoErrc,
                Generate,
                (std::uint8_t * out, size_t outSize, std::uint64_t iAlgId),
                (override));
    MOCK_METHOD(CryptoErrc, Free, (), (override));
    MOCK_METHOD(CryptoErrc, IsGlobalInitialized, (), (override));
    MOCK_METHOD(CryptoErrc, Seed, (const std::uint8_t* in, const size_t inSize), (override));
    MOCK_METHOD(CryptoErrc, Seed, (const std::uint32_t iSeedGuid), (override));
    MOCK_METHOD(CryptoErrc, SetKey, (const std::uint32_t iKeyGuid), (override));
    MOCK_METHOD(CryptoErrc, AddEntropy, (const std::uint8_t* in, const size_t inSize), (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
