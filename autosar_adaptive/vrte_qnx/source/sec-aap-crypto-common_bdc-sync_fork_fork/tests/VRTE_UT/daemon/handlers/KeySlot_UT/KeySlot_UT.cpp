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
using namespace svc::crypto::ksp::test;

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
        mIKSP = new MockIKeyStorageProvider();
    }
    MockKeyStorageProviderFactory* mKeyProvider = new MockKeyStorageProviderFactory();
    static MockIKeyStorageProvider* mIKSP;

    ~DaemonHandlersKeySlot()
    {
        delete mKeyProvider;
        delete mIKSP;
    }

protected:
    ipc::CryptoDataType mShmObj;
    handlers::KeySlot mHandler;
};

MockIKeyStorageProvider* DaemonHandlersKeySlot::mIKSP = nullptr;

/**************************** Testcases for HandleClientRequest *****************************/
TEST_F(DaemonHandlersKeySlot, WrongReqId)
{
    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::INVALID_REQ_ID});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersKeySlot, ClearReqId)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));

    EXPECT_CALL(*mIKSP, ClearKeySlot)
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported)));

    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotClear});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, OpenReqId)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, OpenKeySlot)
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<IOInterfaceHandleType>::FromError(ara::crypto::CryptoErrc::kUnsupported)));

    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotOpen});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, DecrementRefcountReqId)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, ReleaseKeySlotObject);

    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::DecrementRefCount});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, KeySlotSaveCopyReqId)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, SaveCopyToKeySlot)
        .Times(1)
        .WillOnce(Return(ara::core::Result<CryptoObjectHandleType>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));

    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotSaveCopy});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, KeySlotIsEmptyReqId)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, IsKeySlotEmpty)
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kUnsupported)));

    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotIsEmpty});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, KeySlotContentPropsReqId)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, GetKeySlotContentProps)
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                ara::crypto::CryptoErrc::kUnsupported)));

    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotContentProps});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, KeySlotPrototypePropsReqId)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, GetKeySlotPrototypeProps)
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromError(
            ara::crypto::CryptoErrc::kUnsupported)));

    auto retValue =
        mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotPrototypeProps});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

/**************************** Testcases for Clear *****************************/
TEST_F(DaemonHandlersKeySlot, ClearGetFailure)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, ClearKeySlot)
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported)));

    auto retValue = mHandler.clear();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, ClearSuccess)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, ClearKeySlot).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto retValue = mHandler.clear();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, ClearKeySlotFail)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, ClearKeySlot)
        .WillOnce(
            Return(ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kModifiedResource)));

    auto retValue = mHandler.clear();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

/**************************** Testcases for getIsEmpty *****************************/
TEST_F(DaemonHandlersKeySlot, ClearGetEmpty)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, IsKeySlotEmpty)
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kUnsupported)));

    auto retValue = mHandler.getIsEmpty();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(DaemonHandlersKeySlot, IsEmptySuccess)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, IsKeySlotEmpty).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    auto retValue = mHandler.getIsEmpty();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(DaemonHandlersKeySlot, IsEmptyFail)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, IsKeySlotEmpty)
        .WillOnce(Return(ara::core::Result<bool>::FromError(CryptoErrc::kLogicFault)));

    auto retValue = mHandler.getIsEmpty();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

/**************************** Testcases for ContentProps*****************************/
TEST_F(DaemonHandlersKeySlot, ContentPropsSuccess)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, GetKeySlotContentProps)
        .WillOnce(Return(
            ara::core::Result<
                ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue()));

    auto retValue = mHandler.getContentProps();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(DaemonHandlersKeySlot, ContentPropsFail)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, GetKeySlotContentProps)
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
                FromError(ara::crypto::CryptoErrc::kUnreservedResource)));

    auto retValue = mHandler.getContentProps();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

/**************************** Testcases for getPrototypeProps*****************************/
TEST_F(DaemonHandlersKeySlot, PrototypePropsSuccess)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, GetKeySlotPrototypeProps)
        .WillOnce(Return(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromValue()));

    auto retValue = mHandler.getPrototypeProps();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(DaemonHandlersKeySlot, PrototypePropsFail)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, GetKeySlotPrototypeProps)
        .WillOnce(Return(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto retValue = mHandler.getPrototypeProps();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}
/**************************** Testcases for Open *****************************/
TEST_F(DaemonHandlersKeySlot, OpenSuccess)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, OpenKeySlot)
        .WillOnce(Return(ara::core::Result<IOInterfaceHandleType>::FromValue()));

    auto retValue = mHandler.open();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, OpenKeySlotFail)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, OpenKeySlot)
        .WillOnce(Return(ara::core::Result<IOInterfaceHandleType>::FromError(
            ara::crypto::CryptoErrc::kModifiedResource)));

    auto retValue = mHandler.open();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

/**************************** Testcases for DecrementRefCount *****************************/
TEST_F(DaemonHandlersKeySlot, DecrementRefcountGetFailure)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, ReleaseKeySlotObject);

    auto retValue = mHandler.decrementRefCount();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, DecrementRefcountSuccess)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, ReleaseKeySlotObject).WillOnce(Return());

    auto retValue = mHandler.decrementRefCount();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

/**************************** Testcases for SaveCopy *****************************/
TEST_F(DaemonHandlersKeySlot, SaveCopySuccess)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, SaveCopyToKeySlot)
        .WillOnce(Return(ara::core::Result<CryptoObjectHandleType>::FromValue()));

    auto retValue = mHandler.saveCopy();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeySlot, SaveCopyFailure)
{
    EXPECT_CALL(*mKeyProvider, GetKeyStorageProvider()).Times(1).WillOnce(ReturnRef(*mIKSP));
    EXPECT_CALL(*mIKSP, SaveCopyToKeySlot)
        .WillOnce(Return(ara::core::Result<CryptoObjectHandleType>::FromError(
            ara::crypto::CryptoErrc::kModifiedResource)));

    auto retValue = mHandler.saveCopy();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
