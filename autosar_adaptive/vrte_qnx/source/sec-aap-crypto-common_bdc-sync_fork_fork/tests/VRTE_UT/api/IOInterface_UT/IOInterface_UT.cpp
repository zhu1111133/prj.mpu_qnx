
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
///// @file      IOInterface_UT.cpp
///// @brief     Unit test  for IOInterfaceImpl class
///// @author    VRTE security team
///// @copyright 2022
#include "CryptoPrimitiveIdImpl.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcHelper.hpp"
#include "ObjectHandles.hpp"
#include "ara/crypto/cryp/cryobj/crypto_object.h"
#include "util/CommonConstants.hpp"
#include "gtest/gtest.h"
namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
/// @brief Unit Test of class TestIOInterface
///////
/////// @defgroup TestIOInterface_Unit_Test TestIOInterface Unit Tests
///////// @verbatim embed:rst:leading-slashes
///////   .. test_spec:: TestIOInterface Unit Test
///////      :id: TS_UNIT_IOInterface
///////      :status: accepted
///////      :tests:
///////      :satisfied_by: UT_TESTFILE_IOInterface
///////
///////      **Test Scope**
///////
///////      | Verify the behaviour of IOInterfaceFile. This tests all elements and methods of the
/// class.
///////
///////      **Test Design**
///////

class IOInterface_UT : public ::testing::Test
{
public:
    const IOIVersion IoVersion = static_cast<IOIVersion>(1);
    const IOIHandle IoHandle = static_cast<IOIHandle>(2);
    void SetUpExpectationForIoInterfaceDeletion(ipc::ut::IpcHelper& ipc)
    {
        EXPECT_CALL(*ipc.mMock,
                    Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                             Pointee(ipc::ReqID::DecrementRefCount))),
                         sizeof(ipc::IPCRequest)))
            .WillOnce(Return(true));
    }
};

TEST_F(IOInterface_UT, GetObjectId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    CryptoObjectUid uidObject;
    uidObject.mVersionStamp = 1;
    CryptoObject::COIdentifier identifier;
    identifier.mCouid = uidObject;
    interfaceImpl.setCOIdentifier(identifier);
    auto objectId = interfaceImpl.GetObjectId();
    ASSERT_EQ(interfaceImpl.getCOIdentifier().mCouid, identifier.mCouid);
    ASSERT_FALSE(objectId.IsNil());
}

TEST_F(IOInterface_UT, GetObjectType)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    CryptoObjectUid uidObject;
    uidObject.mVersionStamp = 1;
    CryptoObject::COIdentifier identifier;
    identifier.mCouid = uidObject;
    identifier.mCOType = CryptoObjectType::kUndefined;
    interfaceImpl.setCOIdentifier(identifier);
    auto objectType = interfaceImpl.GetCryptoObjectType();
    ASSERT_EQ(interfaceImpl.getCOIdentifier().mCOType, CryptoObjectType::kUndefined);
    ASSERT_EQ(objectType, CryptoObjectType::kUndefined);
}

TEST_F(IOInterface_UT, checkCpacity)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    interfaceImpl.setCapacity(api::utils::kMaxCryptoObjectCapacity);
    auto checkCapacity = interfaceImpl.GetCapacity();
    ASSERT_EQ(checkCapacity, api::utils::kMaxCryptoObjectCapacity);
}

TEST_F(IOInterface_UT, IsVolatile)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    interfaceImpl.setIsVolatile(false);
    auto isVolatile = interfaceImpl.IsVolatile();
    ASSERT_EQ(isVolatile, false);
}

TEST_F(IOInterface_UT, IsSession)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    interfaceImpl.setSession(false);
    auto isSession = interfaceImpl.IsObjectSession();
    ASSERT_EQ(isSession, false);
}

TEST_F(IOInterface_UT, IsIsObjectExportable)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    interfaceImpl.setExportable(false);
    auto isExportable = interfaceImpl.IsObjectExportable();
    ASSERT_EQ(isExportable, false);
}

TEST_F(IOInterface_UT, PayloadSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    interfaceImpl.setPayloadSize(0);
    auto payLoadSize = interfaceImpl.GetPayloadSize();
    ASSERT_EQ(payLoadSize, 0);
}

TEST_F(IOInterface_UT, typeRestriction)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    interfaceImpl.setTypeRestriction(CryptoObjectType::kUndefined);
    auto typeRestriction = interfaceImpl.GetTypeRestriction();
    ASSERT_EQ(typeRestriction, CryptoObjectType::kUndefined);
}

TEST_F(IOInterface_UT, allowedUsage)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    interfaceImpl.setAllowedUsage(kAllowPrototypedOnly);
    auto allowedUsage = interfaceImpl.GetAllowedUsage();
    ASSERT_EQ(allowedUsage, kAllowPrototypedOnly);
}

TEST_F(IOInterface_UT, IsWritable)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    interfaceImpl.setIsWriteable(false);
    auto isWritable = interfaceImpl.IsWritable();
    ASSERT_EQ(isWritable, false);
}

TEST_F(IOInterface_UT, GetPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    interfaceImpl.setPrimitiveId(kAlgIdAny);
    auto primitiveId = interfaceImpl.GetPrimitiveId();
    ASSERT_EQ(primitiveId, kAlgIdAny);
}

TEST_F(IOInterface_UT, IsValidSendFailed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::IoInterface};
    SetUpExpectationForIoInterfaceDeletion(ipc);
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                         Pointee(ipc::ReqID::IOInterfaceIsValid))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(false));
    auto result = interfaceImpl.IsValid();
    ASSERT_FALSE(result);
}

TEST_F(IOInterface_UT, IsValidErrorCode)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::IoInterface};
    SetUpExpectationForIoInterfaceDeletion(ipc);
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                         Pointee(ipc::ReqID::IOInterfaceIsValid))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));
    ipc.mTargetMem->ErrorCode = CryptoErrc::kNoError;
    auto result = interfaceImpl.IsValid();
    ASSERT_FALSE(result);
}

TEST_F(IOInterface_UT, IsValidSuccess)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::IoInterface};
    SetUpExpectationForIoInterfaceDeletion(ipc);
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                         Pointee(ipc::ReqID::IOInterfaceIsValid))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));
    ipc.mTargetMem->ErrorCode = CryptoErrc::kNoError;
    auto result = interfaceImpl.IsValid();
    ASSERT_EQ(ipc.mTargetMem->KeyHandleId, 2);
    ASSERT_EQ(ipc.mTargetMem->Id_1, 1);
    ASSERT_FALSE(result);
}

TEST_F(IOInterface_UT, IsValidFail)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::IoInterface};
    SetUpExpectationForIoInterfaceDeletion(ipc);
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    EXPECT_CALL(*ipc.mMock,
                Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                         Pointee(ipc::ReqID::IOInterfaceIsValid))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(Return(true));
    ipc.mTargetMem->ErrorCode = CryptoErrc::kResourceFault;
    auto result = interfaceImpl.IsValid();
    ASSERT_EQ(ipc.mTargetMem->KeyHandleId, 2);
    ASSERT_EQ(ipc.mTargetMem->Id_1, 1);
    ASSERT_FALSE(result);
}

TEST_F(IOInterface_UT, IsValidFail_objUninitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::IoInterface};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);

    EXPECT_CALL(*(ipc.mMock), GetTargetMem).WillRepeatedly(Return(nullptr));

    auto result = interfaceImpl.IsValid();

    ASSERT_FALSE(result);
}

TEST_F(IOInterface_UT, UpdateVersion)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    interfaceImpl.UpdateVersion(IoVersion);
    auto ioVersion = interfaceImpl.getIOIVersion();
    ASSERT_EQ(ioVersion, 1);
}

TEST_F(IOInterface_UT, DecrementRefCount)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::IoInterface};
    { // intention is to trigger Destructor as soon as it exit from this block

        IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
        EXPECT_CALL(*ipc.mMock,
                    Send(MatcherCast<const void*>(SafeMatcherCast<const ipc::ReqID*>(
                             Pointee(ipc::ReqID::DecrementRefCount))),
                         sizeof(ipc::IPCRequest)))
            .WillOnce(Return(true));
        ASSERT_EQ(ipc.mTargetMem->flag_1, false);
    }
}

TEST_F(IOInterface_UT, UpdateCOIdentifier)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoProvider};
    IOInterfaceImpl interfaceImpl(ipc::Connection::Uptr{ipc.mMock}, IoHandle, IoVersion);
    CryptoObjectUid uidObject;
    uidObject.mVersionStamp = 2;
    CryptoObject::COIdentifier identifier;
    identifier.mCouid = uidObject;

    interfaceImpl.UpdateCOIdentifier(identifier);
    ASSERT_EQ(interfaceImpl.getCOIdentifier().mCouid, identifier.mCouid);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
