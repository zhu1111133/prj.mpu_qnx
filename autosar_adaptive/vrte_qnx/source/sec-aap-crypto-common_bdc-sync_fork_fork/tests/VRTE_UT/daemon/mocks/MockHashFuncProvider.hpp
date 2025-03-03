#ifndef DAEMON_MOCKS_MOCKHASHFUNCPROVIDER_HPP
#define DAEMON_MOCKS_MOCKHASHFUNCPROVIDER_HPP

#include "providers/HashFunc.hpp"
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

class MockHashFuncProvider : public providers::HashFunc
{
public:
    MOCK_METHOD(ara::crypto::CryptoErrc,
                Start,
                (const ara::crypto::ReadOnlyMemRegion in),
                (override));
    MOCK_METHOD(ara::crypto::CryptoErrc, Start, (std::uint32_t id), (override));
    MOCK_METHOD(ara::crypto::CryptoErrc,
                Update,
                (const ara::crypto::ReadOnlyMemRegion in),
                (override));
    MOCK_METHOD(ara::crypto::CryptoErrc, Update, (const std::uint32_t keyGuid), (override));
    MOCK_METHOD(ara::crypto::CryptoErrc, Finish, (), (override));
    MOCK_METHOD(ara::crypto::CryptoErrc,
                GetDigest,
                (std::uint8_t * out, size_t& outSize),
                (override));
    MOCK_METHOD(ara::crypto::CryptoErrc,
                Compare,
                (const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result),
                (override));
    MOCK_METHOD(ara::core::Result<std::size_t>,
                Hash,
                (ara::crypto::ReadOnlyMemRegion dataIn,
                 std::size_t truncationLength,
                 ara::crypto::ReadWriteMemRegion dataOut,
                 ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv),
                (noexcept, override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
