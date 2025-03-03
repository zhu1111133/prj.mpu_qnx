#include "gtest/gtest.h"

#include "MockCryptoProvider.hpp"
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
    ipc::ReqID::DecrementRefCount,
    ipc::ReqID::IncrementRefCount,
    ipc::ReqID::CryptoObjectSave,
    ipc::ReqID::ExportPublicly,
};
}

TEST(DaemonHandlersCryptoObject, UnknownReq)
{
    auto shm = std::make_unique<ipc::CryptoDataType>();
    NiceMock<MockKeyStorageProvider> ksp;
    auto cp = std::make_unique<NiceMock<MockCryptoProvider>>();
    handlers::CryptoObject h{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                             shm.get(),
                             ksp,
                             std::move(cp)};

    auto rc = h.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST(DaemonHandlersCryptoObject, NoErrors)
{
    auto shm = std::make_unique<ipc::CryptoDataType>();
    NiceMock<MockKeyStorageProvider> ksp;
    auto cp = std::make_unique<NiceMock<MockCryptoProvider>>();
    handlers::CryptoObject h{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                             shm.get(),
                             ksp,
                             std::move(cp)};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    props.mObjectType = CryptoObjectType::kSignature;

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
    auto cp = std::make_unique<NiceMock<MockCryptoProvider>>();
    handlers::CryptoObject h{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                             shm.get(),
                             ksp,
                             std::move(cp)};

    const auto expectedErr = CryptoErrc::kBruteForceRisk;

    EXPECT_CALL(ksp, DecrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(expectedErr)));

    auto rc = h.handleClientRequest(ipc::IPCRequest{ipc::ReqID::DecrementRefCount});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm->ErrorCode, expectedErr);
}

TEST(DaemonHandlersCryptoObject, IncrementRefCountFails)
{
    auto shm = std::make_unique<ipc::CryptoDataType>();
    NiceMock<MockKeyStorageProvider> ksp;
    auto cp = std::make_unique<NiceMock<MockCryptoProvider>>();
    handlers::CryptoObject h{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                             shm.get(),
                             ksp,
                             std::move(cp)};

    const auto expectedErr = CryptoErrc::kBruteForceRisk;

    EXPECT_CALL(ksp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(expectedErr)));

    auto rc = h.handleClientRequest(ipc::IPCRequest{ipc::ReqID::IncrementRefCount});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm->ErrorCode, expectedErr);
}

TEST(DaemonHandlersCryptoObject, SaveFails)
{
    auto shm = std::make_unique<ipc::CryptoDataType>();
    NiceMock<MockKeyStorageProvider> ksp;
    auto cp = std::make_unique<NiceMock<MockCryptoProvider>>();
    handlers::CryptoObject h{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                             shm.get(),
                             ksp,
                             std::move(cp)};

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
    auto cp = std::make_unique<NiceMock<MockCryptoProvider>>();

    EXPECT_CALL(*cp, ExportPublicly)
        .WillRepeatedly(Return(core::Result<std::size_t>::FromError(CryptoErrc::kRuntimeFault)));

    handlers::CryptoObject h{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                             shm.get(),
                             ksp,
                             std::move(cp)};

    auto rc = h.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ExportPublicly});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm->ErrorCode, CryptoErrc::kRuntimeFault);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
