#include "CryptoLog.hpp"
#include "MockIKeyStorageProvider.hpp"
#include "MockKeyStorageProviderFactory.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "gtest/gtest.h"

#define private public
#include "handlers/IOInterface.hpp"
#undef private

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
using namespace svc::crypto::ksp::test;

class DaemonIOInterface : public ::testing::Test
{
public:
    DaemonIOInterface(): mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER, &mShmObj}
    {
        mIKSP = new MockIKeyStorageProvider();
    }

    MockKeyStorageProviderFactory* mProvider = new MockKeyStorageProviderFactory();
    static MockIKeyStorageProvider* mIKSP; // = new MockIKeyStorageProvider();

    ~DaemonIOInterface()
    {
        delete mProvider;
        delete mIKSP;
    }

protected:
    const IOInterfaceHandleType dummyIoiHandleVolContainer{0x80000005, 1, true, 0};
    const IOInterfaceHandleType dummyIoiHandleKeySlot{4, 1, false, 0};
    ipc::CryptoDataType mShmObj;
    handlers::IOInterface mHandler;
};

MockIKeyStorageProvider* DaemonIOInterface::mIKSP = nullptr;

TEST_F(DaemonIOInterface, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::FinishWithSignature});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonIOInterface, IOInterfaceValid)
{
    EXPECT_CALL(*mProvider, GetKeyStorageProvider()).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, IsIOInterfaceValid)
        .Times(1)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    auto retValue = mHandler.isValid();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonIOInterface, IOInterfaceValidCouldNotGetValidity)
{
    EXPECT_CALL(*mProvider, GetKeyStorageProvider()).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, IsIOInterfaceValid)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kUnreservedResource)));

    auto retValue = mHandler.isValid();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_FALSE(mShmObj.offset);
}

TEST_F(DaemonIOInterface, DecrementRefCountCryptoObject)
{
    EXPECT_CALL(*mProvider, GetKeyStorageProvider()).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, CloseIOInterface);
    
    auto reqid = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::DecrementRefCount});
    ASSERT_EQ(reqid, ipc::IPCReturnCode::NO_ERROR);

    mShmObj.ErrorCode = CryptoErrc::kNoError;
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
