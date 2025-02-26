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

    MOCK_METHOD(CryptoErrc, Init, (std::uint64_t algId, std::size_t keySize), (override));
    MOCK_METHOD(CryptoErrc,
                AddSalt,
                (const std::uint8_t* salt, const std::size_t saltSize),
                (override));
    MOCK_METHOD(CryptoErrc, AddSecretSalt, (const std::uint32_t id), (override));
    MOCK_METHOD(CryptoErrc, ConfigIterations, (std::uint32_t iterations), (override));
    MOCK_METHOD(CryptoErrc, SetSourceKeyMaterial, (const std::uint32_t keyGuid), (override));
    MOCK_METHOD(CryptoErrc,
                Derive,
                (std::uint32_t & keyId, Guid& generator, std::uint64_t& version),
                (override));
    MOCK_METHOD(void, SetSHEConst, (const std::uint8_t c), (override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
