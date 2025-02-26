#ifndef DAEMON_MOCKS_MOCKMSGRECOVERYPROVIDER_HPP
#define DAEMON_MOCKS_MOCKMSGRECOVERYPROVIDER_HPP

#include <gmock/gmock.h>

#include "providers/MsgRecovery.hpp"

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

class MockMsgRecoveryProvider : public providers::MsgRecovery
{
public:
    MockMsgRecoveryProvider()
    {
        // set default return values
        ON_CALL(*this, SetKey).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
        ON_CALL(*this, DecodeAndVerify).WillByDefault(Return(ara::crypto::CryptoErrc::kNoError));
    }

    MOCK_METHOD(ara::crypto::CryptoErrc, SetKey, (std::uint32_t id), (override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                DecodeAndVerify,
                (const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
