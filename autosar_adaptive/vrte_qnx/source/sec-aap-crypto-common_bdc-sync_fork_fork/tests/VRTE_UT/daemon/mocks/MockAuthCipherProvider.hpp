#ifndef DAEMON_MOCKS_MOCKAUTHCIPHERPROVIDER_HPP
#define DAEMON_MOCKS_MOCKAUTHCIPHERPROVIDER_HPP

#include <gmock/gmock.h>

#include "providers/AuthCipher.hpp"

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

class MockAuthCipherProvider : public svc::crypto::providers::AuthCipher
{
public:
    static const auto kInvalidKeyId{std::numeric_limits<std::uint32_t>::max()};

    MockAuthCipherProvider()
    {
        // set default return values

        ON_CALL(*this, SetKey)
            .WillByDefault(Invoke([](const std::uint32_t keyId,
                                     ara::crypto::CryptoTransform transform) -> CryptoErrc {
                if (keyId == kInvalidKeyId)
                {
                    return CryptoErrc::kInvalidArgument;
                }
                return CryptoErrc::kNoError;
            }));

        ON_CALL(*this, Encrypt)
            .WillByDefault(
                Invoke([](const ReadOnlyMemRegion in, ReadWriteMemRegion out) -> CryptoErrc {
                    if (in.empty())
                    {
                        return CryptoErrc::kInvalidArgument;
                    }
                    return CryptoErrc::kNoError;
                }));

        ON_CALL(*this, Decrypt)
            .WillByDefault(Invoke([](const ara::crypto::ReadOnlyMemRegion in,
                                     const ara::crypto::ReadOnlyMemRegion authTag,
                                     ara::crypto::ReadWriteMemRegion out) -> CryptoErrc {
                if (in.size() == 0)
                {
                    return CryptoErrc::kInvalidArgument;
                }
                return CryptoErrc::kNoError;
            }));

        ON_CALL(*this, Start(An<ReadOnlyMemRegion>()))
            .WillByDefault(Invoke([](const ara::crypto::ReadOnlyMemRegion iv) -> CryptoErrc {
                if (iv.size() == 0)
                {
                    return CryptoErrc::kInvalidArgument;
                }
                return CryptoErrc::kNoError;
            }));
    }

    MOCK_METHOD(ara::crypto::CryptoErrc,
                SetKey,
                (const std::uint32_t keyId, ara::crypto::CryptoTransform transform),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                Encrypt,
                (const ara::crypto::ReadOnlyMemRegion in, ara::crypto::ReadWriteMemRegion out),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                Decrypt,
                (const ara::crypto::ReadOnlyMemRegion in,
                 const ara::crypto::ReadOnlyMemRegion authTag,
                 ara::crypto::ReadWriteMemRegion out),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                Start,
                (const ara::crypto::ReadOnlyMemRegion iv),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc, Start, (const std::uint32_t seedId), (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                UpdateAssociatedData,
                (const ara::crypto::ReadOnlyMemRegion in),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                UpdateAssociatedData,
                (const std::uint32_t restrictedObjId),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                GetDigest,
                (std::uint8_t * out, size_t& outSize),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                CompareTag,
                (const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                SingleShotDecrypt,
                (const ara::crypto::ReadOnlyMemRegion associatedData,
                 const ara::crypto::ReadOnlyMemRegion iv,
                 const ara::crypto::ReadWriteMemRegion inOut,
                 const ara::crypto::ReadOnlyMemRegion authTag),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                SingleShotEncrypt,
                (const ara::crypto::ReadOnlyMemRegion associatedData,
                 const ara::crypto::ReadOnlyMemRegion iv,
                 const ara::crypto::ReadWriteMemRegion inOut,
                 const ara::crypto::ReadWriteMemRegion authTag),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
