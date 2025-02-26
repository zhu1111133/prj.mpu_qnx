//*********************************************************************************************************************
////
////   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
////  | | / / _ \/_  __/ __/
////  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document
/// as /  | | /   \   /  /  /_                  well as the /  |___/_/|_| /_/ /___/ communication of
/// its contents to others without explicit /  authorization is prohibited. / Offenders will be held
/// liable for the payment of damages. /                                All rights reserved in the
/// event of the grant of a patent, utility /                                model or design.
////
////*********************************************************************************************************************
///// @file      KeySlot_UT.cpp
///// @brief     Unit test  for KeySlotImpl class
/////// @author  VRTE security team
///// @copyright  2022
#include "AlgId.hpp"
#include "ConnectionFactory.hpp"
#include "CryptoLog.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcCommonTypes.hpp"
#include "IpcHelper.hpp"
#include "ObjectHandles.hpp"
#include "crypto_error_domain.h"
#include "key_slot_content_props.h"
#include "key_slot_prototype_props.h"
#include "keys/KeySlotImpl.hpp"
#include "gtest/gtest.h"
namespace ara
{
namespace crypto
{
namespace keys
{
namespace ut
{
using namespace api::utils;

/// @brief Unit Test of class TestKeySlot
/////
///// @defgroup TestKeySlot_Unit_Test TestKeySlot Unit Tests
///// @verbatim embed:rst:leading-slashes
/////   .. test_spec:: TestKeySlot Unit Test
/////      :id: TS_UNIT_KEYSLOT
/////      :status: accepted
/////      :tests:
/////      :satisfied_by: UT_TESTFILE_KEYSLOT
/////
/////      **Test Scope**
/////
/////      | Verify the behaviour of KeySlotFile. This tests all elements and methods of the class.
/////
/////      **Test Design**
/////
/////      Google test with interfaces for KeySlot.
/////
///// @endverbatim
class TestKeySlot : public ::testing::Test
{
protected:
    ipc::Connection::Uptr mComClient;
    const KSVersion version = static_cast<KSVersion>(1);
    const KSHandle ksHandle = static_cast<KSHandle>((2));
    std::unique_ptr<KeySlotContentProps> contentPtr =
        std::make_unique<ara::crypto::keys::KeySlotContentProps>();
    std::unique_ptr<KeySlotPrototypeProps> prototypePtr =
        std::make_unique<ara::crypto::keys::KeySlotPrototypeProps>();
    ara::core::InstanceSpecifier kWolfsslInstanceSpecifier{"wolfssl"};

    virtual void SetUp()
    {
    }

    void setUpExpectationForKeySlotDeletion(ipc::ut::IpcHelper& ipc)
    {
        EXPECT_CALL(*ipc.mMock,
                    Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                             Pointee(ipc::ReqID::KeySlotDecrementRefCount))),
                         sizeof(ipc::IPCRequest)))
            .WillOnce(Return(true));
    }
};

/**************************** Testcases for MyProvider *****************************/

TEST_F(TestKeySlot, MyProvider)
{
    ara::core::InstanceSpecifier kWolfsslInstanceSpecifier("wolfssl");
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));

    auto result = keyImpl.MyProvider();
    ASSERT_EQ(cryp::CryptoProvider::Uptr{}, result);
}

/**************************** Testcases for IsEmpty *****************************/

TEST_F(TestKeySlot, IsEmptyReturnTrue)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ipc.mTargetMem->flag_1 = true;
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           nullptr,
                                           std::move(prototypePtr));
    auto result = keyImpl.IsEmpty();
    ASSERT_TRUE(result);
}

TEST_F(TestKeySlot, IsEmptyGetTargetMemError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ipc.mTargetMem->flag_1 = true;
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           nullptr,
                                           std::move(prototypePtr));
    ON_CALL(*(ipc.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));
    ASSERT_FALSE(keyImpl.IsEmpty());
}

TEST_F(TestKeySlot, IsEmptyReturnErrorCode)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoErrc expectedErr = CryptoErrc::kRuntimeFault;
    ipc.mTargetMem->ErrorCode = expectedErr;
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));

    auto result = keyImpl.IsEmpty();
    ASSERT_FALSE(result);
}

TEST_F(TestKeySlot, IsEmptyReturnFalse)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           nullptr,
                                           std::move(prototypePtr));

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                         Pointee(ipc::ReqID::KeySlotDecrementRefCount))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(
                         SafeMatcherCast<const ipc::ReqID*>(Pointee(ipc::ReqID::KeySlotIsEmpty))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(false));

    auto result = keyImpl.IsEmpty();
    ASSERT_FALSE(result);
}

/**************************** Testcases for Clear *****************************/
// clear api of KeySlotImpl
// 1.checking comavailabilty
// 2.checking Send Api
// 3.Checking Error code
// 4.checking Success

TEST_F(TestKeySlot, ClearComClientNotAvailable)
{
    ipc::Connection::Uptr mComClient = nullptr;
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           nullptr,
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));
    auto result = keyImpl.Clear();
    EXPECT_EQ(result.Error(), CryptoErrorDomain::Errc::kRuntimeFault);
}
TEST_F(TestKeySlot, ClearTagetMemError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));
    ON_CALL(*(ipc.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));
    auto result = keyImpl.Clear();
    EXPECT_EQ(result.Error(), CryptoErrorDomain::Errc::kRuntimeFault);
}

// send is failing
TEST_F(TestKeySlot, clearSendFailed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    setUpExpectationForKeySlotDeletion(ipc);
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));
    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(
                         SafeMatcherCast<const ipc::ReqID*>(Pointee(ipc::ReqID::KeySlotClear))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(false));
    auto result = keyImpl.Clear();
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

// Error coming in error code
TEST_F(TestKeySlot, clearErrorCode)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    setUpExpectationForKeySlotDeletion(ipc);
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));
    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(
                         SafeMatcherCast<const ipc::ReqID*>(Pointee(ipc::ReqID::KeySlotClear))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));
    ipc.mTargetMem->ErrorCode = CryptoErrc::kInvalidArgument;
    auto result = keyImpl.Clear();
    ASSERT_FALSE(result.HasValue()) << "when an error code is set in CrycontentPtroDataType then "
                                       "result should not contain value , rather an error!";
    ASSERT_TRUE(result.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
        << "Error code must be set to an appropriate value";
}

TEST_F(TestKeySlot, clearSuccess)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));

    auto result = keyImpl.Clear();
    ASSERT_TRUE(result.HasValue());
}

/**************************** Testcases for SaveCopy *****************************/
// Save api
////1.checking comavailabilty
////2.checking Send Api
////3.Checking Error code
////4.checking Success

TEST_F(TestKeySlot, saveFailComNotAvailable)
{
    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeySlot};
    IOInterfaceImpl container(ipc::Connection::Uptr{ipc2.mMock}, ksHandle, version);
    ipc::Connection::Uptr mComClient = nullptr;
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           nullptr,
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           1,
                                           1,
                                           nullptr,
                                           nullptr);
    auto result = keyImpl.SaveCopy(container);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}
TEST_F(TestKeySlot, saveFailGetTargetMem)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeySlot};
    IOInterfaceImpl container(ipc::Connection::Uptr{ipc2.mMock}, ksHandle, version);
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));
    ON_CALL(*(ipc.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));
    auto result = keyImpl.SaveCopy(container);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault))
        << "Error code must be set to an appropriate value";
}

TEST_F(TestKeySlot, saveSendFail)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeySlot};
    IOInterfaceImpl container(ipc::Connection::Uptr{ipc2.mMock}, ksHandle, version);
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));
    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(false));
    auto result = keyImpl.SaveCopy(container);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault))
        << "Error code must be set to an appropriate value";
}

TEST_F(TestKeySlot, saveErrorCode)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeySlot};
    IOInterfaceImpl container(ipc::Connection::Uptr{ipc2.mMock}, ksHandle, version);
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));
    ON_CALL(*(ipc2.mMock), Send).WillByDefault(testing::Return(true));
    ipc.mTargetMem->ErrorCode = CryptoErrc::kInvalidArgument;
    auto result = keyImpl.SaveCopy(container);
    ASSERT_FALSE(result.HasValue()) << "when an error code is set in CrycontentPtroDataType then "
                                       "result should not contain value , rather an error!";
    ASSERT_TRUE(result.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
        << "Error code must be set to an appropriate value";
}

TEST_F(TestKeySlot, SaveSuccess)
{
    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeySlot};
    ON_CALL(*(ipc2.mMock), Send).WillByDefault(testing::Return(true));
    IOInterfaceImpl container(ipc::Connection::Uptr{ipc2.mMock}, ksHandle, version);
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           0,
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           nullptr,
                                           nullptr);
    auto result = keyImpl.SaveCopy(container);
}

TEST_F(TestKeySlot, saveCheckingVersionUpdated)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeySlot};
    ipc.mTargetMem->flag_1 = true;
    IOInterfaceImpl container(ipc::Connection::Uptr{ipc2.mMock}, ksHandle, version);
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));

    auto result = keyImpl.SaveCopy(container);
    ASSERT_TRUE(result.HasValue());
}

/**************************** Testcases for GetPrototypedProps *****************************/
// PrototypesPropsApi...//only Success is checked
TEST_F(TestKeySlot, getPrototypedPropsSuccessWrongSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));

    auto result = keyImpl.GetPrototypedProps();
    ASSERT_FALSE(result.HasValue());
}

TEST_F(TestKeySlot, getPrototypedPropsTargetMemError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));
    ON_CALL(*(ipc.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));

    auto result = keyImpl.GetPrototypedProps();
    ASSERT_FALSE(result.HasValue());
}

// PrototypesPropsApi...//only Success is checked
TEST_F(TestKeySlot, getPrototypedPropsSuccess)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ipc.mTargetMem->buffType.inOut_1[0] = 0xA5;
    ipc.mTargetMem->buffType.inOutSz_1 = sizeof(KeySlotPrototypeProps);
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));

    auto result = keyImpl.GetPrototypedProps();
    ASSERT_TRUE(result.HasValue());
}

TEST_F(TestKeySlot, getPrototypedPropsCheckingSendApi)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));
    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(false));
    auto result = keyImpl.GetPrototypedProps();
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

TEST_F(TestKeySlot, getPrototypedPropsCheckingErrorCode)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    CryptoErrc expectedErr = CryptoErrc::kRuntimeFault;
    ipc.mTargetMem->ErrorCode = expectedErr;
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));

    auto result = keyImpl.GetPrototypedProps();
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(expectedErr));
}

/**************************** Testcases for GetContentProps *****************************/
// getContentProps Api
// 1.fail
// 2.sucess
TEST_F(TestKeySlot, getContentPropsFailIsEmpty)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ipc.mTargetMem->flag_1 = true; // isEmpty
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           nullptr,
                                           nullptr);

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                         Pointee(ipc::ReqID::KeySlotDecrementRefCount))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(
                         SafeMatcherCast<const ipc::ReqID*>(Pointee(ipc::ReqID::KeySlotIsEmpty))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));

    auto result = keyImpl.GetContentProps();
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kEmptyContainer));
}
TEST_F(TestKeySlot, getContentPropsTargetMemError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ipc.mTargetMem->flag_1 = true; // isEmpty
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           nullptr,
                                           nullptr);

    ON_CALL(*(ipc.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));
    auto result = keyImpl.GetContentProps();
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}
TEST_F(TestKeySlot, getContentPropsFailIsEmptyError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ipc.mTargetMem->flag_1 = true; // isEmpty
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           nullptr,
                                           nullptr);

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                         Pointee(ipc::ReqID::KeySlotDecrementRefCount))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(
                         SafeMatcherCast<const ipc::ReqID*>(Pointee(ipc::ReqID::KeySlotIsEmpty))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(false));

    auto result = keyImpl.GetContentProps();
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

TEST_F(TestKeySlot, getContentPropsSuccess)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ipc.mTargetMem->flag_1 = false; // isEmpty
    ipc.mTargetMem->buffType.inOut_1[0] = 0xA5;
    ipc.mTargetMem->buffType.inOutSz_1 = sizeof(KeySlotContentProps);
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           nullptr,
                                           nullptr);
    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                         Pointee(ipc::ReqID::KeySlotContentProps))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                         Pointee(ipc::ReqID::KeySlotDecrementRefCount))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(
                         SafeMatcherCast<const ipc::ReqID*>(Pointee(ipc::ReqID::KeySlotIsEmpty))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));

    auto result = keyImpl.GetContentProps();
    ASSERT_TRUE(result.HasValue());
}

TEST_F(TestKeySlot, getContentPropsSuccessWrongSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ipc.mTargetMem->flag_1 = false; // isEmpty
    ipc.mTargetMem->buffType.inOut_1[0] = 0xA5;
    ipc.mTargetMem->buffType.inOutSz_1 = 0;
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           nullptr,
                                           nullptr);

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                         Pointee(ipc::ReqID::KeySlotContentProps))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                         Pointee(ipc::ReqID::KeySlotDecrementRefCount))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(
                         SafeMatcherCast<const ipc::ReqID*>(Pointee(ipc::ReqID::KeySlotIsEmpty))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));

    auto result = keyImpl.GetContentProps();
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

TEST_F(TestKeySlot, getContentPropsFailed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    ipc.mTargetMem->flag_1 = false; // isEmpty
    ipc.mTargetMem->buffType.inOut_1[0] = 0xA5;
    ipc.mTargetMem->buffType.inOutSz_1 = sizeof(KeySlotContentProps);
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           nullptr,
                                           nullptr);

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                         Pointee(ipc::ReqID::KeySlotContentProps))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(false));

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                         Pointee(ipc::ReqID::KeySlotDecrementRefCount))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(
                         SafeMatcherCast<const ipc::ReqID*>(Pointee(ipc::ReqID::KeySlotIsEmpty))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));

    auto result = keyImpl.GetContentProps();
    ASSERT_FALSE(result.HasValue());
}

/**************************** Testcases for Open *****************************/

// open Api when content Props  not Available
////1.Subscriber Unavailable
/// 2.checking comavailabilty
////3.checking Send Api
////4.Checking Error code
////5.checking Success

TEST_F(TestKeySlot, openFailContentAndSubscriberNotUpdating)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    ipc.mTargetMem->flag_1 = false; // isEmpty
    ipc.mTargetMem->buffType.inOut_1[0] = 0xA5;
    ipc.mTargetMem->buffType.inOutSz_1 = sizeof(KeySlotContentProps);
    setUpExpectationForKeySlotDeletion(ipc);
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           nullptr,
                                           nullptr);

    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(
                         SafeMatcherCast<const ipc::ReqID*>(Pointee(ipc::ReqID::KeySlotIsEmpty))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));

    auto result = keyImpl.Open(true, true);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kInvalidUsageOrder));
}

TEST_F(TestKeySlot, openCheckingSuccessAndComAvailable)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    ipc.mTargetMem->flag_1 = true;
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));

    auto result = keyImpl.Open(false, false);
    ASSERT_TRUE(result.HasValue());
}

TEST_F(TestKeySlot, openCheckingSendApiAndComAvailable)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));
    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(false));
    auto result = keyImpl.Open(false, false);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}
TEST_F(TestKeySlot, openCheckingGetTargetMemFailure)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));
    ON_CALL(*(ipc.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));
    auto result = keyImpl.Open(false, false);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

TEST_F(TestKeySlot, openCheckingErrorcode)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    CryptoErrc expectedErr = CryptoErrc::kRuntimeFault;
    ipc.mTargetMem->ErrorCode = expectedErr;
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));

    auto result = keyImpl.Open(false, false);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(expectedErr));
}

TEST_F(TestKeySlot, openCheckingcontentPropsHasvalue)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));

    auto result = keyImpl.Open(false, false);
    ASSERT_TRUE(result.HasValue());
}

TEST_F(TestKeySlot, openCheckingNewIpcConnectionFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    ipc.mTargetMem->flag_1 = true;
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));

    ipc::ut::ipcConnectionFactoryWillReturnNull = true;
    auto result = keyImpl.Open(false, false);
    ipc::ut::ipcConnectionFactoryWillReturnNull = false;
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

/// OpenApiWhenContentPropsAvailable
/////1.Subscriber Unavailable
/////2.checking comavailabilty
//////3.checking Send Api
//////4.Checking Error code
//////5.checking Success
TEST_F(TestKeySlot, openFailSubscriberNotUpdatingAndContentPropsAvailable)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           ipc::Connection::Uptr{ipc.mMock},
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));
    auto result = keyImpl.Open(true, true);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kInvalidUsageOrder));
}

/**************************** Testcases for DecrementRefCount *****************************/
// Decrement Api of KeySlotImpl
/////1.checking comavailabilty
//////2.checking Send Api
//////3.Checking Error code
//////4.checking Success
TEST_F(TestKeySlot, decrementFailMcomClientNotAvailable)
{
    ipc::Connection::Uptr mComClient = nullptr;
    { // to trigger decrement ref as soon as it exit from from block ...since it stack
        ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                               nullptr,
                                               ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                               version,
                                               ksHandle,
                                               nullptr,
                                               nullptr);
    }
}
TEST_F(TestKeySlot, decrementFailGetTargetMem)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    { // to trigger decrement ref as soon as it exit from from block ...since it stack
        ON_CALL(*(ipc.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));
        ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                               ipc::Connection::Uptr{ipc.mMock},
                                               ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                               version,
                                               ksHandle,
                                               nullptr,
                                               nullptr);
    }
}
TEST_F(TestKeySlot, decrementFailSend)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    {
        ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                               ipc::Connection::Uptr{ipc.mMock},
                                               ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                               version,
                                               ksHandle,
                                               nullptr,
                                               nullptr);
        EXPECT_CALL(*ipc.mMock,
                    Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                             Pointee(ipc::ReqID::KeySlotDecrementRefCount))),
                         sizeof(ipc::IPCRequest)))
            .WillOnce(Return(false));
    }
}

TEST_F(TestKeySlot, decrementFailureErrorCode)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    {
        EXPECT_CALL(*ipc.mMock,
                    Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                             Pointee(ipc::ReqID::KeySlotDecrementRefCount))),
                         sizeof(ipc::IPCRequest)))
            .WillOnce(Return(true));
        ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                               ipc::Connection::Uptr{ipc.mMock},
                                               ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                               version,
                                               ksHandle,
                                               nullptr,
                                               nullptr);

        ipc.mTargetMem->ErrorCode = CryptoErrc::kInvalidArgument;
    }
}

TEST_F(TestKeySlot, decrementSuccess)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeySlot};
    {
        ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                               ipc::Connection::Uptr{ipc.mMock},
                                               ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                               version,
                                               ksHandle,
                                               nullptr,
                                               nullptr);
        EXPECT_CALL(*ipc.mMock,
                    Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                             Pointee(ipc::ReqID::KeySlotDecrementRefCount))),
                         sizeof(ipc::IPCRequest)))
            .WillOnce(Return(true));
    }
}

/**************************** Testcases for instanceSpecifier *****************************/
TEST_F(TestKeySlot, instanceSpecifier)
{
    auto iValue = ara::core::InstanceSpecifier{"instspec"};
    ipc::Connection::Uptr mComClient = nullptr;
    ara::crypto::keys::KeySlotImpl keyImpl(kWolfsslInstanceSpecifier,
                                           nullptr,
                                           ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                           version,
                                           ksHandle,
                                           std::move(contentPtr),
                                           std::move(prototypePtr));
    keyImpl.setInstanceSpecifier(iValue);
    auto ret = keyImpl.getInstanceSpecifier();
    ASSERT_EQ(iValue, ret);
}
} // namespace ut
} // namespace keys
} // namespace crypto
} // namespace ara
