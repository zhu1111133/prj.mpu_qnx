#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "handlers/CryptoObject.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto;
using namespace ara::crypto;

namespace
{
const std::vector<ipc::ReqID> kValidRequests{
    ipc::ReqID::CryptoObjectDecrementRefCount,
    ipc::ReqID::CryptoObjectIncrementRefCount,
    ipc::ReqID::CryptoObjectSave,
    ipc::ReqID::ExportPublicly,
};
}

TEST(DaemonHandlersCryptoObject, UnknownReq)
{
    auto shm = std::make_unique<ipc::CryptoDataType>();
    NiceMock<MockKeyStorageProvider> ksp;
    handlers::CryptoObject h{ipc::crypto_providers::WOLFCRYPT_PROVIDER, shm.get(), ksp};

    auto rc = h.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST(DaemonHandlersCryptoObject, NoErrors)
{
    auto shm = std::make_unique<ipc::CryptoDataType>();
    NiceMock<MockKeyStorageProvider> ksp;
    handlers::CryptoObject h{ipc::crypto_providers::WOLFCRYPT_PROVIDER, shm.get(), ksp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    props.mObjectType = CryptoObjectType::kSignature;

    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(
                props)));

    const uint8_t key[16]{0};
    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Return(
            core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(key)));

    for (auto req: kValidRequests)
    {
        auto rc = h.handleClientRequest(ipc::IPCRequest{req});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
        ASSERT_EQ(shm->ErrorCode, CryptoErrc::kNoError);
    }
}

TEST(DaemonHandlersCryptoObject, DecrementRefCountFails)
{
    auto shm = std::make_unique<ipc::CryptoDataType>();
    NiceMock<MockKeyStorageProvider> ksp;
    handlers::CryptoObject h{ipc::crypto_providers::WOLFCRYPT_PROVIDER, shm.get(), ksp};

    const auto expectedErr = CryptoErrc::kBruteForceRisk;

    EXPECT_CALL(ksp, DecrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(expectedErr)));

    auto rc = h.handleClientRequest(ipc::IPCRequest{ipc::ReqID::CryptoObjectDecrementRefCount});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm->ErrorCode, expectedErr);
}

TEST(DaemonHandlersCryptoObject, IncrementRefCountFails)
{
    auto shm = std::make_unique<ipc::CryptoDataType>();
    NiceMock<MockKeyStorageProvider> ksp;
    handlers::CryptoObject h{ipc::crypto_providers::WOLFCRYPT_PROVIDER, shm.get(), ksp};

    const auto expectedErr = CryptoErrc::kBruteForceRisk;

    EXPECT_CALL(ksp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(expectedErr)));

    auto rc = h.handleClientRequest(ipc::IPCRequest{ipc::ReqID::CryptoObjectIncrementRefCount});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm->ErrorCode, expectedErr);
}

TEST(DaemonHandlersCryptoObject, SaveFails)
{
    auto shm = std::make_unique<ipc::CryptoDataType>();
    NiceMock<MockKeyStorageProvider> ksp;
    handlers::CryptoObject h{ipc::crypto_providers::WOLFCRYPT_PROVIDER, shm.get(), ksp};

    const auto expectedErr = CryptoErrc::kBruteForceRisk;

    EXPECT_CALL(ksp, SaveCryptoObject).WillOnce(Return(core::Result<void>::FromError(expectedErr)));

    auto rc = h.handleClientRequest(ipc::IPCRequest{ipc::ReqID::CryptoObjectSave});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm->ErrorCode, expectedErr);

    EXPECT_CALL(ksp, SaveCryptoObject).WillOnce(Return(core::Result<void>::FromValue()));
    EXPECT_CALL(ksp, GetIOInterfaceContentProps)
        .WillOnce(Return(
            core::Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                expectedErr)));

    rc = h.handleClientRequest(ipc::IPCRequest{ipc::ReqID::CryptoObjectSave});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm->ErrorCode, expectedErr);
}

TEST(DaemonHandlersCryptoObject, ExportPubliclyFails)
{
    auto shm = std::make_unique<ipc::CryptoDataType>();

    NiceMock<MockKeyStorageProvider> ksp;

    handlers::CryptoObject h{ipc::crypto_providers::WOLFCRYPT_PROVIDER, shm.get(), ksp};

    // wrong format
    shm->Id_3 = Serializable::kFormatDerEncoded;

    auto rc = h.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ExportPublicly});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm->ErrorCode, CryptoErrc::kUnsupported);

    shm->Id_3 = Serializable::kFormatDefault;

    // GetCryptoObjectContentProps fails
    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                CryptoErrc::kUnreservedResource)));

    rc = h.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ExportPublicly});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm->ErrorCode, CryptoErrc::kUnreservedResource);

    // wrong object type
    IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    props.mObjectType = CryptoObjectType::kPrivateKey;

    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(
                props)));

    rc = h.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ExportPublicly});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm->ErrorCode, CryptoErrc::kUnsupported);

    props.mObjectType = CryptoObjectType::kSignature;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(
                props)));

    // GetCryptoObjectData fails
    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    rc = h.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ExportPublicly});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm->ErrorCode, CryptoErrc::kUnreservedResource);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
