#include "MockCryptoProvider.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "handlers/CryptoProvider.hpp"
#include "gtest/gtest.h"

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

class DaemonHandlersCryptoProvider : public ::testing::Test
{
public:
    DaemonHandlersCryptoProvider():
        mProvider{new NiceMock<MockCryptoProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::CryptoProvider::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockCryptoProvider>* mProvider;
    handlers::CryptoProvider mHandler;
};

TEST_F(DaemonHandlersCryptoProvider, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersCryptoProvider, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{ipc::ReqID::SignatureGenerate,
                                       ipc::ReqID::CreateHashDigest,
                                       ipc::ReqID::GeneratePrivateKey,
                                       ipc::ReqID::GenerateSeed,
                                       ipc::ReqID::GenerateSymmetricKey,
                                       ipc::ReqID::ExportPublicObject,
                                       ipc::ReqID::ImportPublicObject,
                                       ipc::ReqID::CryptoProviderAllocateContainer,
                                       ipc::ReqID::CryptoProviderLoadObject,
                                       ipc::ReqID::ImportPrivateObject,
                                       ipc::ReqID::ExportPrivateCryptoObject,
                                       ipc::ReqID::ExportPrivateIOInterface,
                                       ipc::ReqID::SHELoadKey,
                                       ipc::ReqID::IsDefaultRngSupported,
                                       ipc::ReqID::GetProviderId};
    for (auto reqId: requestIds)
    {
        auto rc = mHandler.handleClientRequest(ipc::IPCRequest{reqId});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR) << "failed for " << ipc::ReqID_toString(reqId);
    }
}

TEST_F(DaemonHandlersCryptoProvider, handleClientRequest_SignatureGenerate_Fails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(*mProvider, GenerateSignature).WillOnce(Return(expectedErr));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SignatureGenerate});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersCryptoProvider, exportPublicObject_Fails)
{
    EXPECT_CALL(*mProvider, ExportPublicObject)
        .WillOnce(
            Return(ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported)));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ExportPublicObject});

    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_NE(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(DaemonHandlersCryptoProvider, importPublicObject_Fails)
{
    EXPECT_CALL(*mProvider, ImportPublicObject)
        .WillOnce(Return(ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault)));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ImportPublicObject});

    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_NE(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(DaemonHandlersCryptoProvider, allocateVolatileContainer_Fails)
{
    EXPECT_CALL(*mProvider, AllocVolatileContainer)
        .WillOnce(Return(ara::core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    auto rc =
        mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::CryptoProviderAllocateContainer});

    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_NE(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(DaemonHandlersCryptoProvider, loadObject_Fails)
{
    EXPECT_CALL(*mProvider, LoadObject)
        .WillOnce(Return(ara::core::Result<void>::FromError(CryptoErrc::kLogicFault)));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::CryptoProviderLoadObject});

    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_NE(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(DaemonHandlersCryptoProvider, importSecuredObject_Fails)
{
    EXPECT_CALL(*mProvider, ImportSecuredObject)
        .WillOnce(Return(ara::core::Result<void>::FromError(CryptoErrc::kIncompleteArgState)));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ImportPrivateObject});

    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_NE(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(DaemonHandlersCryptoProvider, exportSecuredObjectFromCO_Fails)
{
    EXPECT_CALL(*mProvider, ExportSecuredObjectFromCO)
        .WillOnce(Return(ara::core::Result<void>::FromError(CryptoErrc::kIncompleteArgState)));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ExportPrivateCryptoObject});

    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_NE(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(DaemonHandlersCryptoProvider, exportSecuredObjectFromIOI_Fails)
{
    EXPECT_CALL(*mProvider, ExportSecuredObjectFromIOI)
        .WillOnce(Return(ara::core::Result<void>::FromError(CryptoErrc::kIncompleteArgState)));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ExportPrivateIOInterface});

    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_NE(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(DaemonHandlersCryptoProvider, sheLoadKey_Fails)
{
    EXPECT_CALL(*mProvider, SHELoadKey)
        .WillOnce(Return(ara::core::Result<void>::FromError(CryptoErrc::kIncompleteArgState)));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SHELoadKey});

    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_NE(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(DaemonHandlersCryptoProvider, getProviderID_validInput)
{
    mShmObj.flag_1 = true;
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetProviderId});

    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(DaemonHandlersCryptoProvider, getProviderID_Error)
{
    mShmObj.flag_1 = true;
    const auto expectedErr = CryptoErrc::kInvalidArgument;
    EXPECT_CALL(*mProvider, GetProviderId).WillOnce(Return(ara::core::Result<std::size_t>::FromError(expectedErr)));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetProviderId});

    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
