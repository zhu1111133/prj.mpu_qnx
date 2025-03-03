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
    MockStreamCipherProvider()
    {
        // set default return valuesa

        ON_CALL(*this, CtrEncrypt).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, CtrDecrypt).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, CtrSetKey).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, CtrSetIV(_, _)).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, CtrSetIV(_)).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, CtrSeek).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, CbcEncrypt).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, CbcDecrypt).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, CbcSetKey).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, CbcSetIV(_, _)).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, CbcSetIV(_)).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
    }

    MOCK_METHOD(
        ara::crypto::CryptoErrc,
        CtrEncrypt,
        (const std::uint8_t* in, const size_t inSize, std::uint8_t* out, const size_t outSize),
        (override));

    MOCK_METHOD(
        ara::crypto::CryptoErrc,
        CtrDecrypt,
        (const std::uint8_t* in, const size_t inSize, std::uint8_t* out, const size_t outSize),
        (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                CtrSetKey,
                (const std::uint32_t iKeyGuid, ara::crypto::CryptoTransform transform),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                CtrSetIV,
                (const std::uint8_t* iIV, const size_t sizeIV),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc, CtrSetIV, (const std::uint32_t iKeyGuid), (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                CtrSeek,
                (const std::int64_t offset, bool fromBegin),
                (override));

    MOCK_METHOD(
        ara::crypto::CryptoErrc,
        CbcEncrypt,
        (const std::uint8_t* in, const size_t inSize, std::uint8_t* out, const size_t outSize),
        (override));

    MOCK_METHOD(
        ara::crypto::CryptoErrc,
        CbcDecrypt,
        (const std::uint8_t* in, const size_t inSize, std::uint8_t* out, const size_t outSize),
        (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                CbcSetKey,
                (const std::uint32_t iKeyGuid, ara::crypto::CryptoTransform transform),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                CbcSetIV,
                (const std::uint8_t* iIV, const size_t sizeIV),
                (override));

    MOCK_METHOD(ara::crypto::CryptoErrc, CbcSetIV, (const std::uint32_t iKeyGuid), (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
