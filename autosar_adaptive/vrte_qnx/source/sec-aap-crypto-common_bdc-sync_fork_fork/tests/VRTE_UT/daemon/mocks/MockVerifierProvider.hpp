#ifndef DAEMON_MOCKS_MOCKVERIFIERPROVIDER_HPP
#define DAEMON_MOCKS_MOCKVERIFIERPROVIDER_HPP

#include <gmock/gmock.h>

#include "providers/Verifier.hpp"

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

class MockVerifierProvider : public providers::Verifier
{
public:
    MockVerifierProvider()
    {
        // set default return values
        ON_CALL(*this, SetKey).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Verify).WillByDefault(Return(CryptoErrc::kNoError));
    }

    MOCK_METHOD(CryptoErrc, SetKey, (std::uint32_t id), (override));

    MOCK_METHOD(CryptoErrc,
                Verify,
                (ReadOnlyMemRegion value,
                 ReadOnlyMemRegion signature,
                 ReadOnlyMemRegion context,
                 bool& result),
                (const, noexcept, override));

    MOCK_METHOD(CryptoErrc,
                VerifyPrehashed,
                (CryptoAlgId hashAlgId,
                 ReadOnlyMemRegion hashValue,
                 std::uint32_t signatureId,
                 ReadOnlyMemRegion context,
                 bool& result),
                (const, noexcept, override));

    MOCK_METHOD(CryptoErrc,
                VerifyPrehashed,
                (std::uint64_t hashFuncId,
                 std::uint32_t signatureId,
                 ReadOnlyMemRegion context,
                 bool& result),
                (const, noexcept, override));

    MOCK_METHOD(CryptoErrc,
                VerifyPrehashed,
                (std::uint64_t hashFuncId,
                 ReadOnlyMemRegion signature,
                 ReadOnlyMemRegion context,
                 bool& result),
                (const, noexcept, override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
