//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file	   KeySlot_UT.cpp
/// @brief     Unit test  for KeySlot class
/// @author    VRTE security team
/// @copyright 2022
///

#include "ara/crypto/common/crypto_error_domain.h"
#define private public
#include "handlers/keys/KeySlot.hpp"
#undef private
#include "MockIKeyStorageProvider.hpp"
#include "MockKeyStorageProviderFactory.hpp"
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
using namespace svc::crypto::keystore::test;

/// @brief Unit Test of class KeySlot
///
/// @defgroup KeySlot_Unit_Test KeySlot Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: KeySlot Unit Test
///      :id: TS_UNIT_KEYSLOT
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_KEYSLOT
///
///      **Test Scope**
///
///      | Verify the behaviour of KeySlot. This tests all elements and methods of the class.
///
///      **Test Design**
///
///      Google test with interfaces for class KeySlot.
///
/// @endverbatim
class DaemonHandlersKeySlot : public ::testing::Test
{
public:
    DaemonHandlersKeySlot(): mHandler{&mShmObj}
    {
    }
    MockKeyStorageProviderFactory* mKeyProvider = new MockKeyStorageProviderFactory();
    MockIKeyStorageProvider* mIKSP = new MockIKeyStorageProvider();

    ~DaemonHandlersKeySlot()
    {
        delete mKeyProvider;
        delete mIKSP;
    }

protected:
    ipc::CryptoDataType mShmObj;
    handlers::KeySlot mHandler;
};

/**************************** Testcases for HandleClientRequest *****************************/
TEST_F(DaemonHandlersKeySlot, WrongReqId)
{
    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::INVALID_REQ_ID});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersKeySlot, ClearReqId)
{
    static KeyStorageProviderFactory instance;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));

    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotClear});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, OpenReqId)
{
    static KeyStorageProviderFactory instance;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));

    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotOpen});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, DecrementRefcountReqId)
{
    static KeyStorageProviderFactory instance;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));

    auto retValue =
        mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotDecrementRefCount});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, KeySlotSaveCopyReqId)
{
    static KeyStorageProviderFactory instance;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));

    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotSaveCopy});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, KeySlotIsEmptyReqId)
{
    static KeyStorageProviderFactory instance;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));

    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotIsEmpty});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, KeySlotContentPropsReqId)
{
    static KeyStorageProviderFactory instance;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));
    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotContentProps});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, KeySlotPrototypePropsReqId)
{
    static KeyStorageProviderFactory instance;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));
    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotPrototypeProps});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}



/**************************** Testcases for Clear *****************************/
TEST_F(DaemonHandlersKeySlot, ClearGetFailure)
{
    static KeyStorageProviderFactory instance;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kNoError)));

    auto retValue = mHandler.clear();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, ClearSuccess)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, ClearKeySlot).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto retValue = mHandler.clear();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, ClearKeySlotFail)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, ClearKeySlot)
        .WillOnce(
            Return(ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kModifiedResource)));

    auto retValue = mHandler.clear();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

/**************************** Testcases for getIsEmpty *****************************/
TEST_F(DaemonHandlersKeySlot, ClearGetEmpty)
{
    static KeyStorageProviderFactory instance;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kNoError)));
    auto retValue = mHandler.getIsEmpty();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(DaemonHandlersKeySlot, IsEmptySuccess)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, IsKeySlotEmpty)
         .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
         
    auto retValue = mHandler.getIsEmpty();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(DaemonHandlersKeySlot, IsEmptyFail)
{
     static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, IsKeySlotEmpty)
        .WillOnce(Return(ara::core::Result<bool>::FromError(CryptoErrc::kLogicFault)));

    auto retValue = mHandler.getIsEmpty();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

/**************************** Testcases for ContentProps*****************************/
TEST_F(DaemonHandlersKeySlot, ContentPropsSuccess)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
   EXPECT_CALL(obj, GetKeySlotContentProps)
        .WillOnce(Return(
            ara::core::Result<
                keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue()));

    auto retValue = mHandler.getContentProps();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(DaemonHandlersKeySlot, ContentPropsFail)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
   EXPECT_CALL(obj, GetKeySlotContentProps)
        .WillOnce(Return(
            ara::core::Result<keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
                FromError(ara::crypto::CryptoErrc::kUnreservedResource)));
                
    auto retValue = mHandler.getContentProps();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

/**************************** Testcases for getPrototypeProps*****************************/
TEST_F(DaemonHandlersKeySlot, PrototypePropsSuccess)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, GetKeySlotPrototypeProps)
         .WillOnce(Return(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromValue()));

    auto retValue = mHandler.getPrototypeProps();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(DaemonHandlersKeySlot, PrototypePropsFail)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
   EXPECT_CALL(obj, GetKeySlotPrototypeProps)
        .WillOnce(Return(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto retValue = mHandler.getPrototypeProps();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}
/**************************** Testcases for Open *****************************/
TEST_F(DaemonHandlersKeySlot, OpenSuccess)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, OpenKeySlot)
        .WillOnce(Return(ara::core::Result<IOInterfaceHandleType>::FromValue()));

    auto retValue = mHandler.open();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, OpenKeySlotFail)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, OpenKeySlot)
        .WillOnce(Return(ara::core::Result<IOInterfaceHandleType>::FromError(
            ara::crypto::CryptoErrc::kModifiedResource)));

    auto retValue = mHandler.open();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

/**************************** Testcases for DecrementRefCount *****************************/
TEST_F(DaemonHandlersKeySlot, DecrementRefcountGetFailure)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kNoError)));

    auto retValue = mHandler.decrementRefCount();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, DecrementRefcountSuccess)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, ReleaseKeySlotObject).WillOnce(Return());

    auto retValue = mHandler.decrementRefCount();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

/**************************** Testcases for SaveCopy *****************************/
TEST_F(DaemonHandlersKeySlot, SaveCopySuccess)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, SaveCopyToKeySlot)
        .WillOnce(Return(ara::core::Result<CryptoObjectHandleType>::FromValue()));

    auto retValue = mHandler.saveCopy();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, SaveCopyFailure)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::A<svc::crypto::keystore::KeySlotIdType>()))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, SaveCopyToKeySlot)
        .WillOnce(Return(ara::core::Result<CryptoObjectHandleType>::FromError(
            ara::crypto::CryptoErrc::kModifiedResource)));

    auto retValue = mHandler.saveCopy();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
