#ifndef DAEMON_MOCKS_MOCKMACPROVIDER_HPP
#define DAEMON_MOCKS_MOCKMACPROVIDER_HPP

#include <gmock/gmock.h>

#include "providers/Mac.hpp"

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

class MockMacProvider : public providers::Mac
{
public:
    MockMacProvider()
    {
        // set default return values
        ON_CALL(*this, SetKey).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Start(_, _)).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Start(_)).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Update(_, _)).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Update(_)).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Finish).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, GetDigest).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Compare).WillByDefault(Return(CryptoErrc::kNoError));
    }

    MOCK_METHOD(ara::crypto::CryptoErrc,
                SetKey,
                (std::uint32_t id, std::uint64_t algId, ara::crypto::CryptoTransform transform),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                Start,
                (const std::uint8_t* in, const size_t inSize),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc, Start, (std::uint32_t objId), (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                Update,
                (const std::uint8_t* in, size_t inSize),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc, Update, (const std::uint32_t objId), (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                Finish,
                (bool makeSignature,
                 std::uint32_t& outKeyId,
                 size_t& outSize,
                 ara::crypto::Guid& generator,
                 std::uint64_t& version),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                GetDigest,
                (std::uint8_t * out, size_t& outSize),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                Compare,
                (const std::uint8_t* in, const size_t inSize, bool& result),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
