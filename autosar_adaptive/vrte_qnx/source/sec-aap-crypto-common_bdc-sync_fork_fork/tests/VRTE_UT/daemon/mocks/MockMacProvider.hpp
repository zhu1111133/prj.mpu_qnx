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
        // ON_CALL(*this, Start(ara::crypto::ReadOnlyMemRegion{}))
        //    .WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Start(uint32_t{})).WillByDefault(Return(CryptoErrc::kNoError));
        // ON_CALL(*this, Update(ara::crypto::ReadOnlyMemRegion{}))
        //    .WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Update(uint32_t{})).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Finish).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, GetDigest).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Compare).WillByDefault(Return(CryptoErrc::kNoError));
    }

    MOCK_METHOD(ara::crypto::CryptoErrc,
                SetKey,
                (std::uint32_t id, ara::crypto::CryptoTransform transform),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                Start,
                (const ara::crypto::ReadOnlyMemRegion in),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc, Start, (std::uint32_t objId), (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                Update,
                (const ara::crypto::ReadOnlyMemRegion in),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc, Update, (const std::uint32_t objId), (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                Finish,
                (bool makeSignature,
                 size_t& outSize,
                 ara::crypto::cryp::CryptoObject::COIdentifier& outCoid),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                GetDigest,
                (std::uint8_t * out, size_t& outSize),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                Compare,
                (const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result),
                (override));

    MOCK_METHOD(ara::core::Result<bool>,
                Verify,
                (ara::crypto::ReadOnlyMemRegion dataIn,
                 std::size_t truncationLength,
                 ara::crypto::ReadOnlyMemRegion expectedMAC,
                 ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv),
                (noexcept, override));

    MOCK_METHOD(ara::core::Result<std::size_t>,
                Generate,
                (ara::crypto::ReadOnlyMemRegion dataIn,
                 std::size_t truncationLength,
                 ara::crypto::ReadWriteMemRegion out,
                 ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv),
                (noexcept, override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
