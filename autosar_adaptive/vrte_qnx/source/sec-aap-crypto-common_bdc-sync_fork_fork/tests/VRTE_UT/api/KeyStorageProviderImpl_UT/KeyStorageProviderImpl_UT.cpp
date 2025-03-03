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
#include "ObjectAllocator.hpp"
#include "ObjectLimits.hpp"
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

class TestKeyStorageProviderImpl : public testing::Test
{
protected:
    void* mMem{nullptr};

    void SetUp() override
    {
        mMem = malloc(GetObjectAllocator().GetNeededSize());
        GetObjectAllocator().Init(mMem, GetObjectAllocator().GetNeededSize());
    }

    void TearDown() override
    {
        free(mMem);
    }
};

TEST_F(TestKeyStorageProviderImpl, LoadKeySlot_FailToCreateActualInstanceSpecifier)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    KeyStorageProviderImpl ksp{ipc::Connection::Uptr{ipc.mMock}};

    core::InstanceSpecifier ispec{"fail"};

    auto result = ksp.LoadKeySlot(ispec);
    ASSERT_FALSE(result);
}

TEST_F(TestKeyStorageProviderImpl, LoadKeySlotForAraCOMFC)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    KeyStorageProviderImpl ksp{ipc::Connection::Uptr{ipc.mMock}};

    core::InstanceSpecifier ispec{"dummy"};

    auto result = ksp.LoadKeySlot(ispec, FunctionalCluster::kAraCom);
    ASSERT_TRUE(result);
}

TEST_F(TestKeyStorageProviderImpl, LoadKeySlotForAraPERFC)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    KeyStorageProviderImpl ksp{ipc::Connection::Uptr{ipc.mMock}};

    core::InstanceSpecifier ispec{"dummy"};

    auto result = ksp.LoadKeySlot(ispec, FunctionalCluster::kAraPer);
    ASSERT_TRUE(result);
}

TEST_F(TestKeyStorageProviderImpl, LoadKeySlotForUnsupportedFC)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    KeyStorageProviderImpl ksp{ipc::Connection::Uptr{ipc.mMock}};

    core::InstanceSpecifier ispec{"dummy"};

    // set fc to uint8 max to make sure it will not be valid
    constexpr auto fc = static_cast<FunctionalCluster>(std::numeric_limits<uint8_t>::max());

    auto result = ksp.LoadKeySlot(ispec, fc);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUnsupported))
        << "unexpected error:" << result.Error().Message();
}

TEST_F(TestKeyStorageProviderImpl, LoadKeySendFailure)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lKeyStorageProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});
    core::InstanceSpecifier ksIspec{"dummy"};
    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(false));
    // Act
    auto result = lKeyStorageProviderImpl->LoadKeySlot(ksIspec);

    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault))
        << "Error code must be set to an appropriate value";
}

TEST_F(TestKeyStorageProviderImpl, LoadKeygetTargetFailure)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lKeyStorageProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});
    core::InstanceSpecifier ksIspec{"dummy"};
    ON_CALL(*(ipc.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));
    // Act
    auto result = lKeyStorageProviderImpl->LoadKeySlot(ksIspec);

    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault))
        << "Error code must be set to an appropriate value";
}

TEST_F(TestKeyStorageProviderImpl, LoadKeyNewIpcConnectionError)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};

    std::unique_ptr<KeyStorageProviderImpl> ProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});
    core::InstanceSpecifier ksIspec{"dummy"};
    // Act
    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    auto result = ProviderImpl->LoadKeySlot(ksIspec);

    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault))
        << "Error code must be set to an appropriate value";
}

TEST_F(TestKeyStorageProviderImpl, LoadKeyerror)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lKeyStorageProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});
    core::InstanceSpecifier ksIspec{"dummy"};

    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(true));
    ipc.mTargetMem->ErrorCode = CryptoErrc::kUnknownIdentifier;
    // Act
    auto result = lKeyStorageProviderImpl->LoadKeySlot(ksIspec);

    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUnknownIdentifier))
        << "Error code must be set to an appropriate value";
}

TEST_F(TestKeyStorageProviderImpl, LoadKeySlotAccessViolation)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lKeyStorageProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});
    core::InstanceSpecifier ksIspec{"dummy"};

    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(true));
    ipc.mTargetMem->ErrorCode = CryptoErrc::kAccessViolation;
    // Act
    auto result = lKeyStorageProviderImpl->LoadKeySlot(ksIspec);

    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kAccessViolation))
        << "Error code must be set to an appropriate value";
}

TEST_F(TestKeyStorageProviderImpl, LoadKeyinOutSz_1EqualToZero)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> ProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});
    core::InstanceSpecifier ksIspec{"dummy"};

    auto set_inOutSz_1_to_0 = [&ipc]() -> bool {
        ipc.mTargetMem->buffType.inOutSz_1 = 0;
        return true;
    };

    EXPECT_CALL(*(ipc.mMock), Send).Times(1).WillOnce(InvokeWithoutArgs(set_inOutSz_1_to_0));

    ipc.mTargetMem->ErrorCode = CryptoErrc::kNoError;

    auto result = ProviderImpl->LoadKeySlot(ksIspec);

    ASSERT_TRUE(result);
}

TEST_F(TestKeyStorageProviderImpl, LoadKeyNoerror)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lKeyStorageProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    core::InstanceSpecifier ksIspec{"dummy"};

    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(true));
    ipc.mTargetMem->ErrorCode = CryptoErrc::kNoError;

    ipc.mTargetMem->buffType.inOutSz_1 = 0;
    // Act
    auto result = lKeyStorageProviderImpl->LoadKeySlot(ksIspec);

    ASSERT_TRUE(result);
}

TEST_F(TestKeyStorageProviderImpl, BeginTransaction_test)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lKeyStorageProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    // Act
    TransactionScope andicnt;
    auto result = lKeyStorageProviderImpl->BeginTransaction(andicnt);
    ASSERT_TRUE(result);
}

TEST_F(TestKeyStorageProviderImpl, CommitTransaction_test)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lKeyStorageProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    // Act
    core::Result<TransactionId>{10};

    auto result = lKeyStorageProviderImpl->CommitTransaction(10);
    ASSERT_TRUE(result);
}

TEST_F(TestKeyStorageProviderImpl, RollbackTransaction_test)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lKeyStorageProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    // Act
    core::Result<TransactionId>{10};
    auto result = lKeyStorageProviderImpl->RollbackTransaction(10);
    ASSERT_TRUE(result);
}

TEST_F(TestKeyStorageProviderImpl, RegisterObserver_test)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lKeyStorageProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    // Act
    auto result = lKeyStorageProviderImpl->RegisterObserver(); // Default Argument nullptr
    ASSERT_FALSE(result);
}

TEST_F(TestKeyStorageProviderImpl, UnsubscribeObserver_test)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lKeyStorageProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    std::unique_ptr<KeySlot> slot;
    // Act
    auto result = lKeyStorageProviderImpl->UnsubscribeObserver(*slot);
    ASSERT_TRUE(result);
}

TEST_F(TestKeyStorageProviderImpl, GetRegisteredObserver_test)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<KeyStorageProviderImpl> lKeyStorageProviderImpl =
        std::make_unique<KeyStorageProviderImpl>(ipc::Connection::Uptr{ipc.mMock});

    // Act
    auto result = lKeyStorageProviderImpl->GetRegisteredObserver();
    ASSERT_FALSE(result);
}

TEST_F(TestKeyStorageProviderImpl, LoadKeySlotAllocFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    KeyStorageProviderImpl ksp{ipc::Connection::Uptr{ipc.mMock}};

    core::InstanceSpecifier ispec{"dummy"};

    std::vector<KeySlot::Uptr> keyslots;

    for (size_t i = 0; i < kKeySlotsCount; i++)
    {
        auto ks = ksp.LoadKeySlot(ispec);
        ASSERT_TRUE(ks) << ks.Error().Message();

        keyslots.push_back(std::move(ks).Value());
    }

    auto ks = ksp.LoadKeySlot(ispec);
    ASSERT_FALSE(ks);
    ASSERT_TRUE(ks.CheckError(CryptoErrc::kBusyResource)) << ks.Error().Message();
}

} // namespace ut
} // namespace keys
} // namespace crypto
} // namespace ara
