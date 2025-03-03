#ifndef DAEMON_MOCKS_MOCKKEYAGREEPROVIDER_HPP
#define DAEMON_MOCKS_MOCKKEYAGREEPROVIDER_HPP

#include <gmock/gmock.h>

#include "providers/KeyAgree.hpp"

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

class MockKeyAgreeProvider : public providers::KeyAgree
{
public:
    MockKeyAgreeProvider()
    {
        // set default return values
        ON_CALL(*this, SetKey).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, AgreeKeyWithKdf).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, AgreeKey).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));

        ON_CALL(*this, AgreeSeed).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
    }

    MOCK_METHOD(ara::crypto::CryptoErrc, SetKey, (std::uint32_t keyId), (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                AgreeKeyWithKdf,
                (std::uint64_t algId,
                 std::uint64_t targetAlgId,
                 std::uint64_t kdfAlgId,
                 ara::crypto::AllowedUsageFlags allowedUsage,
                 const std::uint8_t* salt,
                 std::size_t saltSize,
                 std::uint32_t otherKeyId,
                 std::uint64_t kdfId,
                 std::uint32_t& keyId,
                 ara::crypto::Uuid& generator,
                 std::uint64_t& version),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                AgreeKey,
                (std::uint64_t algId,
                 std::uint64_t targetAlgId,
                 ara::crypto::AllowedUsageFlags allowedUsage,
                 const std::uint8_t* salt,
                 std::size_t saltSize,
                 std::uint32_t otherKeyId,
                 std::uint32_t& keyId,
                 ara::crypto::Uuid& generator,
                 std::uint64_t& version),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                AgreeSeed,
                (std::uint64_t algId,
                 std::uint32_t otherKeyId,
                 ara::crypto::AllowedUsageFlags seedAllowedUsage,
                 std::uint32_t& seedId),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
