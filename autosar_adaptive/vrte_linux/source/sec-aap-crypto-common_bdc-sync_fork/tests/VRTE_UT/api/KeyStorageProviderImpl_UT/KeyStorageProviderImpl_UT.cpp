//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  | | /   \   /  /  /_                  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file      KeyStorageProviderImpl_UT.cpp
/// @brief     Unit test  for KeyStorageProviderImpl class
/// @author    VRTE security team
/// @copyright 2022

#include "AlgId.hpp"
#include "IpcConnectionHelper.hpp"
#include "IpcHelper.hpp"
#include "MockConnection.hpp"
#include "keys/KeyStorageProviderHandler.hpp"
#include "keys/KeyStorageProviderImpl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace keys
{
namespace ut
{
/// @brief Unit Test of class KeyStorageProviderImpl
///
/// @defgroup KeyStorageProvider_Unit_Test KeyStorageProvider Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: KeyStorageProvider Unit Test
///      :id: TS_KEYSTORAGEPROVIDER_UT
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_KEYSTORAGEPROVIDER
///
///      **Test Scope**
///
///      | Verify the behaviour of KeyStorageProvider. This tests all elements and methods of the
///      class.
///
///      **Test Design**
///
///      Google test with interfaces for class KeyStorageProviderImpl
///
///      **Test Result Overview**
///
///      | Zero failed tests.
///
/// @endverbatim

TEST(TestKeyStorageProviderImpl, LoadKeySendFailure)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lX509ProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});
    core::InstanceSpecifier ksIspec{"dummy"};
    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(false));
    // Act
    auto result = lX509ProviderImpl->LoadKeySlot(ksIspec);

    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault))
        << "Error code must be set to an appropriate value";
}
TEST(TestKeyStorageProviderImpl, LoadKeygetTargetFailure)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lX509ProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});
    core::InstanceSpecifier ksIspec{"dummy"};
    ON_CALL(*(ipc.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));
    // Act
    auto result = lX509ProviderImpl->LoadKeySlot(ksIspec);

    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault))
        << "Error code must be set to an appropriate value";
}

TEST(TestKeyStorageProviderImpl, LoadKeyerror)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lX509ProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});
    core::InstanceSpecifier ksIspec{"dummy"};

    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(true));
    ipc.mTargetMem->ErrorCode = CryptoErrc::kUnknownIdentifier;
    // Act
    auto result = lX509ProviderImpl->LoadKeySlot(ksIspec);

    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUnknownIdentifier))
        << "Error code must be set to an appropriate value";
}
TEST(TestKeyStorageProviderImpl, LoadKeyNoerror)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lX509ProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    core::InstanceSpecifier ksIspec{"dummy"};

    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(true));
    ipc.mTargetMem->ErrorCode = CryptoErrc::kNoError;

    ipc.mTargetMem->buffType.inOutSz_1 = 0;
    // Act
    auto result = lX509ProviderImpl->LoadKeySlot(ksIspec);

    ASSERT_TRUE(result);
}

TEST(TestKeyStorageProviderImpl, BeginTransaction_test)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lX509ProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    // Act
    TransactionScope andicnt;
    auto result = lX509ProviderImpl->BeginTransaction(andicnt);
    ASSERT_TRUE(result);
}

TEST(TestKeyStorageProviderImpl, CommitTransaction_test)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lX509ProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    // Act
    core::Result<TransactionId>{10};

    auto result = lX509ProviderImpl->CommitTransaction(10);
    ASSERT_TRUE(result);
}

TEST(TestKeyStorageProviderImpl, RollbackTransaction_test)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lX509ProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    // Act
    core::Result<TransactionId>{10};
    auto result = lX509ProviderImpl->RollbackTransaction(10);
    ASSERT_TRUE(result);
}

TEST(TestKeyStorageProviderImpl, RegisterObserver_test)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lX509ProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    // Act
    auto result = lX509ProviderImpl->RegisterObserver(); // Default Argument nullptr
    ASSERT_FALSE(result);
}

TEST(TestKeyStorageProviderImpl, UnsubscribeObserver_test)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lX509ProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    std::unique_ptr<KeySlot> slot;
    // Act
    auto result = lX509ProviderImpl->UnsubscribeObserver(*slot);
    ASSERT_TRUE(result);
}

TEST(TestKeyStorageProviderImpl, GetRegisteredObserver_test)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lX509ProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    // Act
    auto result = lX509ProviderImpl->GetRegisteredObserver();
    ASSERT_FALSE(result);
}

} // namespace ut
} // namespace keys
} // namespace crypto
} // namespace ara
