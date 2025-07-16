#ifndef DAEMON_MOCKS_MOCKSTREAMCIPHERPROVIDER_HPP
#define DAEMON_MOCKS_MOCKSTREAMCIPHERPROVIDER_HPP

#include "crypto_error_domain.h"
#include "providers/StreamCipher.hpp"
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

class MockStreamCipherProvider : public providers::StreamCipher
{
public:
    MOCK_METHOD(ara::crypto::CryptoErrc,
                ProcessBlocks,
                (const ReadOnlyMemRegion in, ReadWriteMemRegion out),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                FinishBlock,
                (const ReadOnlyMemRegion in, ReadWriteMemRegion out),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                SetKey,
                (const std::uint32_t keyId, const ara::crypto::CryptoTransform transform),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc, Start, (const ReadOnlyMemRegion iv), (override));

    MOCK_METHOD(ara::crypto::CryptoErrc, Start, (const std::uint32_t objId), (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                Seek,
                (const std::int64_t offset, const bool fromBegin),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                ProcessSingleShot,
                (const ara::crypto::ReadWriteMemRegion dataOut,
                 const ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
