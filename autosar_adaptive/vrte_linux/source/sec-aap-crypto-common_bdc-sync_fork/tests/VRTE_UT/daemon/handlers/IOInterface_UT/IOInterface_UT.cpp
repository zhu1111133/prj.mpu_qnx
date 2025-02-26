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
using namespace svc::crypto::keystore::test;

class DaemonIOInterface : public ::testing::Test
{
public:
    DaemonIOInterface(): mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER, &mShmObj}
    {
    }

    MockKeyStorageProviderFactory* mProvider = new MockKeyStorageProviderFactory();
    MockIKeyStorageProvider* mIKSP = new MockIKeyStorageProvider();
    static KeyStorageProviderFactory obj;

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

TEST_F(DaemonIOInterface, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GmacDigest});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonIOInterface, IOInterfaceIsValid)
{
    static KeyStorageProviderFactory obj;
    EXPECT_CALL(*mProvider, GetInstance()).Times(1).WillOnce(ReturnRef(obj));
    EXPECT_CALL(*mProvider, Get(testing::A<ara::crypto::ipc::crypto_providers::CryptoProviderId>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));

    auto reqid = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::IOInterfaceIsValid});
    ASSERT_EQ(reqid, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonIOInterface, IOInterfaceValidSuccess)
{
    static KeyStorageProviderFactory obj;
    NiceMock<MockIKeyStorageProvider> instance;
    EXPECT_CALL(*mProvider, GetInstance()).Times(1).WillOnce(ReturnRef(obj));
    EXPECT_CALL(*mProvider, Get(testing::A<ara::crypto::ipc::crypto_providers::CryptoProviderId>()))
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(instance)));
    EXPECT_CALL(instance, IsIOInterfaceValid)
        .Times(1)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    auto retValue = mHandler.isValid();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonIOInterface, IOInterfaceValidCouldNotGetValidity)
{
    static KeyStorageProviderFactory obj;
    NiceMock<MockIKeyStorageProvider> instance;
    EXPECT_CALL(*mProvider, GetInstance()).Times(1).WillOnce(ReturnRef(obj));
    EXPECT_CALL(*mProvider, Get(testing::A<ara::crypto::ipc::crypto_providers::CryptoProviderId>()))
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(instance)));
    EXPECT_CALL(instance, IsIOInterfaceValid)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kUnreservedResource)));

    auto retValue = mHandler.isValid();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_FALSE(mShmObj.offset);
}

TEST_F(DaemonIOInterface, DecrementRefCountCryptoObject)
{
    static KeyStorageProviderFactory obj;
    EXPECT_CALL(*mProvider, GetInstance()).Times(1).WillOnce(ReturnRef(obj));
    EXPECT_CALL(*mProvider, Get(testing::A<ara::crypto::ipc::crypto_providers::CryptoProviderId>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));

    auto reqid =
        mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::IOIntefaceDecrementRefCount});
    ASSERT_EQ(reqid, ipc::IPCReturnCode::NO_ERROR);

    mShmObj.ErrorCode = CryptoErrc::kNoError;
}

TEST_F(DaemonIOInterface, DecrementRefCountCryptoObjectSuccess)
{
    static KeyStorageProviderFactory obj;
    NiceMock<MockIKeyStorageProvider> instance;
    EXPECT_CALL(*mProvider, GetInstance()).Times(1).WillOnce(ReturnRef(obj));
    EXPECT_CALL(*mProvider, Get(testing::A<ara::crypto::ipc::crypto_providers::CryptoProviderId>()))
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(instance)));

    auto retValue = mHandler.decrementRefCount();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
