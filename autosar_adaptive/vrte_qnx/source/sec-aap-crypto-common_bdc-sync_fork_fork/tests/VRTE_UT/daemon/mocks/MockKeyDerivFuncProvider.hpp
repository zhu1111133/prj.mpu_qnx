#ifndef DAEMON_MOCKS_MOCKKEYDERIVFUNCPROVIDER_HPP
#define DAEMON_MOCKS_MOCKKEYDERIVFUNCPROVIDER_HPP

#include "providers/KeyDerivFunc.hpp"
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

class MockKeyDerivFuncProvider : public providers::KeyDerivFunc
{
public:
    MockKeyDerivFuncProvider()
    {
        // set default return valuesa

        ON_CALL(*this, Init).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, AddSalt).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, AddSecretSalt).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, ConfigIterations).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, SetSourceKeyMaterial).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, Derive).WillByDefault(Return(CryptoErrc::kNoError));
    }

    MOCK_METHOD(CryptoErrc,
                Init,
                (ara::crypto::CryptoAlgId targetAlgId,
                 std::size_t targetKeySize,
                 ara::crypto::AllowedUsageFlags targetAllowedUsage,
                 ara::crypto::ReadOnlyMemRegion ctxLabel),
                (override));

    MOCK_METHOD(CryptoErrc, AddSalt, (const ara::crypto::ReadOnlyMemRegion salt), (override));

    MOCK_METHOD(CryptoErrc, AddSecretSalt, (const std::uint32_t id), (override));

    MOCK_METHOD(CryptoErrc, ConfigIterations, (std::uint32_t iterations), (override));

    MOCK_METHOD(CryptoErrc, SetSourceKeyMaterial, (const std::uint32_t keyGuid), (override));

    MOCK_METHOD(CryptoErrc,
                Derive,
                (bool isSession,
                 bool isExportable,
                 ara::crypto::cryp::CryptoObject::COIdentifier& coid),
                (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
