#ifndef DAEMON_MOCKS_MOCKKEYENCAPSULATORPROVIDER_HPP
#define DAEMON_MOCKS_MOCKKEYENCAPSULATORPROVIDER_HPP

#include <gmock/gmock.h>

#include "providers/KeyEncapsulator.hpp"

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

class MockKeyEncapsulatorProvider : public providers::KeyEncapsulator
{
public:
    MockKeyEncapsulatorProvider()
    {
        // set default return values
        ON_CALL(*this, Encapsulate).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, SetKey).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, AddKeyingData).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
    }

    MOCK_METHOD(ara::crypto::CryptoErrc,
                Encapsulate,
                (const std::size_t size,
                 std::uint64_t kdfId,
                 std::uint8_t* out,
                 std::size_t& outLen),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc, SetKey, (const std::uint32_t iKeyGuid), (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                AddKeyingData,
                (const std::uint32_t keyGuid),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
