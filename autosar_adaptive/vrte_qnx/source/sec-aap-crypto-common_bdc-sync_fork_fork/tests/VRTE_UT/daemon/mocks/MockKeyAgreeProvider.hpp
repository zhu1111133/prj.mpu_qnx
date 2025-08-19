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
                (const ara::crypto::CryptoAlgId targetAlgId,
                 const ara::crypto::CryptoAlgId kdfAlgId,
                 const ara::crypto::AllowedUsageFlags allowedUsage,
                 const ara::crypto::ReadOnlyMemRegion salt,
                 const std::uint32_t otherKeyId,
                 const std::uint64_t kdfId,
                 ara::crypto::cryp::CryptoObject::COIdentifier& coid),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                AgreeKey,
                (const ara::crypto::CryptoAlgId targetAlgId,
                 const ara::crypto::AllowedUsageFlags allowedUsage,
                 const ara::crypto::ReadOnlyMemRegion salt,
                 const std::uint32_t otherKeyId,
                 ara::crypto::cryp::CryptoObject::COIdentifier& coid),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                AgreeSeed,
                (const std::uint32_t otherKeyId,
                 const ara::crypto::AllowedUsageFlags seedAllowedUsage,
                 std::uint32_t& seedId),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
