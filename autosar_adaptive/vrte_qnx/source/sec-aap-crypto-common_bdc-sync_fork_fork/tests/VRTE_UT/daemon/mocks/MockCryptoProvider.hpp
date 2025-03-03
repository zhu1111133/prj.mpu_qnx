#ifndef DAEMON_MOCKS_MOCKCRYPTOPROVIDER_HPP
#define DAEMON_MOCKS_MOCKCRYPTOPROVIDER_HPP
#include "providers/CryptoProvider.hpp"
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

class MockCryptoProvider : public providers::CryptoProvider
{
public:
    MockCryptoProvider()
    {
        // set default return valuesa

        ON_CALL(*this, GenerateSymmetricKey).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, GeneratePrivateKey).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, GenerateSeed).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, GenerateSignature).WillByDefault(Return(CryptoErrc::kNoError));
        ON_CALL(*this, CreateHashDigest).WillByDefault(Return(CryptoErrc::kNoError));
    }

    virtual ~MockCryptoProvider()
    {
    }

    MOCK_METHOD(ara::crypto::CryptoErrc,
                GenerateSymmetricKey,
                (size_t keySize,
                 ara::crypto::CryptoAlgId algId,
                 ara::crypto::AllowedUsageFlags allowedUsageFlags,
                 bool isSession,
                 bool isExportable,
                 ara::crypto::cryp::CryptoObject::COIdentifier& coid),
                (noexcept, override));

    MOCK_METHOD(ara::crypto::CryptoErrc,
                GeneratePrivateKey,
                (const size_t keySize,
                 const ara::crypto::CryptoAlgId algId,
                 const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                 const bool isSession,
                 const bool isExportable,
                 std::uint32_t& privKeyId,
                 std::uint32_t& pubKeyId,
                 ara::crypto::CryptoObjectUid& couid,
                 std::size_t& privKeySize,
                 std::size_t& pubKeySize),
                (noexcept, override));

    MOCK_METHOD(CryptoErrc,
                GenerateSeed,
                (size_t iSize,
                 ara::crypto::CryptoAlgId iAlgId,
                 ara::crypto::AllowedUsageFlags iAllowedUsageFlags,
                 bool isSession,
                 bool isExportable,
                 ara::crypto::cryp::CryptoObject::COIdentifier& coid),
                (noexcept, override));

    MOCK_METHOD(CryptoErrc,
                GenerateSignature,
                (const ara::crypto::ReadOnlyMemRegion in,
                 std::uint64_t iSignAlg,
                 std::uint32_t& outId),
                (noexcept, override));

    MOCK_METHOD(CryptoErrc,
                CreateHashDigest,
                (const std::uint64_t algId,
                 ara::crypto::ReadOnlyMemRegion value,
                 ara::crypto::cryp::CryptoObject::COIdentifier& coid),
                (noexcept, override));

    MOCK_METHOD(ara::core::Result<void>,
                AllocVolatileContainer,
                (const std::size_t capacity,
                 ara::crypto::IOIHandle& handle,
                 ara::crypto::IOIVersion& version),
                (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<void>,
                LoadObject,
                (const ara::crypto::IOIHandle ioiHandle,
                 const ara::crypto::IOIVersion ioiVersion,
                 const ara::crypto::IOIInstanceHandle coHandle,
                 const ara::crypto::CryptoObjectType expectedType,
                 bool& isSession,
                 bool& isExportable,
                 ara::crypto::keys::KeySlotContentProps& contentProps,
                 ara::crypto::IOIInstanceHandle& instanceHandle,
                 ara::crypto::keys::KeySlotContentProps& pubKeyContentProps,
                 bool& hasPublicKey,
                 ara::crypto::IOIInstanceHandle& pubKeyInstanceHandle),
                (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<void>,
                ImportSecuredObject,
                (ara::crypto::IOIHandle & ioiHandle,
                 ara::crypto::IOIVersion& ioiVersion,
                 const ara::crypto::CryptoObjectType expectedObject,
                 const std::uint64_t symmetricWrapperCtxId,
                 ara::crypto::ReadOnlyMemRegion data,
                 bool& isExportable,
                 bool& isSession,
                 ara::crypto::keys::KeySlotContentProps& contentProps),
                (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<void>,
                ExportSecuredObjectFromIOI,
                (const ara::crypto::IOIHandle ioiHandle,
                 const ara::crypto::IOIVersion ioiVersion,
                 const std::uint64_t symmetricWrapperCtxId,
                 std::uint8_t* out,
                 std::size_t& outSize,
                 Serializable::FormatId formatId),
                (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<void>,
                ExportSecuredObjectFromCO,
                (const ara::crypto::CryptoObjectHandle coHandle,
                 const std::uint64_t symmetricWrapperCtxId,
                 std::uint8_t* out,
                 std::size_t& outSize,
                 Serializable::FormatId formatId),
                (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<void>,
                ImportPublicObject,
                (ksp::IOInterfaceHandleType & ioi,
                 const ara::crypto::CryptoObjectType expectedObject,
                 const ara::crypto::ReadOnlyMemRegion data,
                 bool& isSession,
                 bool& isExportable,
                 ara::crypto::keys::KeySlotContentProps& contentProps),
                (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<void>,
                ExportPublicObject,
                (const ksp::IOInterfaceHandleType& ioiHandle,
                 const ara::crypto::Serializable::FormatId formatId,
                 std::uint8_t* out,
                 std::size_t& outSize),
                (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<void>,
                SHELoadKey,
                (ara::crypto::IOIHandle & ioiHandle,
                 ara::crypto::IOIVersion& ioiVersion,
                 const std::uint64_t symmetricWrapperCtxId,
                 bool& isExportable,
                 bool& isSession,
                 const ara::crypto::ReadOnlyMemRegion data,
                 ara::crypto::keys::KeySlotContentProps& contentProps,
                 std::uint8_t* out,
                 std::size_t& outSize),
                (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<bool>, IsDefaultRngSupported, (), (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<std::size_t>,
                GetProviderId,
                (ara::crypto::ReadOnlyMemRegion in, ara::crypto::ReadWriteMemRegion out),
                (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<std::size_t>,
                ExportPublicly,
                (std::uint32_t objId,
                 ara::crypto::Serializable::FormatId formatId,
                 ara::crypto::ReadWriteMemRegion out),
                (const, noexcept, override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
