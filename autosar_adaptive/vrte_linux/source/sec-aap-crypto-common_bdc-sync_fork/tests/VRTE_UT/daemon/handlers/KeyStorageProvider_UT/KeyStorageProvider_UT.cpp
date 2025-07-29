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
/// @file	   KeyStorageProvider_UT.cpp
/// @brief     Unit test  for KeySlot class
/// @author    VRTE security team
/// @copyright 2022
///

#include "ara/core/instance_specifier.h"
#include "ara/crypto/common/crypto_error_domain.h"
#define private public
#include "handlers/keys/KeyStorageProvider.hpp"
#undef private
#include "MockIKeyStorageProvider.hpp"
#include "MockKeyStorageProviderFactory.hpp"
#include "gtest/gtest.h"
#include <cstring>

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

/// @brief Unit Test of class KeyStorageProvider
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
///      Google test with interfaces for class KeyStorageProvider.
///
/// @endverbatim
class DaemonHandlersKeyStorageProvider : public ::testing::Test
{
public:
    uid_t peerUid;
    ipc::CryptoDataType mShmObj;
    handlers::KeyStorageProvider mHandler;
    DaemonHandlersKeyStorageProvider(): mHandler(&mShmObj, peerUid)
    {
    }
    MockKeyStorageProviderFactory* mKeyProvider = new MockKeyStorageProviderFactory();

    ~DaemonHandlersKeyStorageProvider()
    {
        delete mKeyProvider;
    }
};

TEST_F(DaemonHandlersKeyStorageProvider, WrongReqId)
{
    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::INVALID_REQ_ID});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersKeyStorageProvider, KeySlotLoadReqId)
{
    static KeyStorageProviderFactory instance;
    ara::core::InstanceSpecifier testInstance(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_importTestKey");
    const auto instSpec = testInstance.ToString();
    std::memcpy(mShmObj.buffType.inOut_1.data(), instSpec.data(), instSpec.size());

    mShmObj.buffType.inOutSz_1 = instSpec.size();
    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto retValue = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeySlotLoad});
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeyStorageProvider, loadKeySlotSuccess)
{
    static KeyStorageProviderFactory instance;
    ara::core::InstanceSpecifier testInstance(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_importTestKey");
    const auto instSpec = testInstance.ToString();
    std::memcpy(mShmObj.buffType.inOut_1.data(), instSpec.data(), instSpec.size());

    mShmObj.buffType.inOutSz_1 = instSpec.size();

    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kNoError)));

    auto retValue = mHandler.loadKeySlot();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeyStorageProvider, loadKeySlotFailure)
{
    static KeyStorageProviderFactory instance;
    ara::core::InstanceSpecifier testInstance(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_importTestKey");
    const auto instSpec = testInstance.ToString();
    std::memcpy(mShmObj.buffType.inOut_1.data(), instSpec.data(), instSpec.size());

    mShmObj.buffType.inOutSz_1 = instSpec.size();

    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto retValue = mHandler.loadKeySlot();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeyStorageProvider, LoadKeySlotSuccess)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    ara::core::InstanceSpecifier testInstance(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_importTestKey");
    const auto instSpec = testInstance.ToString();
    std::memcpy(mShmObj.buffType.inOut_1.data(), instSpec.data(), instSpec.size());

    mShmObj.buffType.inOutSz_1 = instSpec.size();

    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::_, testing::_))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, LoadKeySlot)
        .WillOnce(Return(ara::core::Result<KeySlotHandleType>::FromValue()));
    EXPECT_CALL(obj, GetAssociatedProviderHandle)
        .WillOnce(Return(ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromValue()));
    EXPECT_CALL(obj, GetKeySlotPrototypeProps)
        .WillOnce(Return(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromValue()));
    EXPECT_CALL(obj, IsKeySlotEmpty).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    auto retValue = mHandler.loadKeySlot();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeyStorageProvider, LoadKeySlotFailure)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    ara::core::InstanceSpecifier testInstance(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_importTestKey");
    const auto instSpec = testInstance.ToString();
    std::memcpy(mShmObj.buffType.inOut_1.data(), instSpec.data(), instSpec.size());

    mShmObj.buffType.inOutSz_1 = instSpec.size();

    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::_, testing::_))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, LoadKeySlot)
        .WillOnce(Return(ara::core::Result<KeySlotHandleType>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto retValue = mHandler.loadKeySlot();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeyStorageProvider, GetAssociatedProviderHandlerFailure)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    ara::core::InstanceSpecifier testInstance(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_importTestKey");
    const auto instSpec = testInstance.ToString();
    std::memcpy(mShmObj.buffType.inOut_1.data(), instSpec.data(), instSpec.size());

    mShmObj.buffType.inOutSz_1 = instSpec.size();

    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::_, testing::_))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, LoadKeySlot)
        .WillOnce(Return(ara::core::Result<KeySlotHandleType>::FromValue()));
    EXPECT_CALL(obj, GetAssociatedProviderHandle)
        .WillOnce(Return(ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto retValue = mHandler.loadKeySlot();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeyStorageProvider, GetKeySlotPrototypePropsFailure)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    ara::core::InstanceSpecifier testInstance(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_importTestKey");
    const auto instSpec = testInstance.ToString();
    std::memcpy(mShmObj.buffType.inOut_1.data(), instSpec.data(), instSpec.size());

    mShmObj.buffType.inOutSz_1 = instSpec.size();

    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::_, testing::_))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, LoadKeySlot)
        .WillOnce(Return(ara::core::Result<KeySlotHandleType>::FromValue()));
    EXPECT_CALL(obj, GetAssociatedProviderHandle)
        .WillOnce(Return(ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromValue()));
    EXPECT_CALL(obj, GetKeySlotPrototypeProps)
        .WillOnce(Return(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto retValue = mHandler.loadKeySlot();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeyStorageProvider, IsKeySlotEmptyFailure)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    ara::core::InstanceSpecifier testInstance(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_importTestKey");
    const auto instSpec = testInstance.ToString();
    std::memcpy(mShmObj.buffType.inOut_1.data(), instSpec.data(), instSpec.size());

    mShmObj.buffType.inOutSz_1 = instSpec.size();

    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::_, testing::_))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, LoadKeySlot)
        .WillOnce(Return(ara::core::Result<KeySlotHandleType>::FromValue()));
    EXPECT_CALL(obj, GetAssociatedProviderHandle)
        .WillOnce(Return(ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromValue()));
    EXPECT_CALL(obj, GetKeySlotPrototypeProps)
        .WillOnce(Return(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromValue()));
    EXPECT_CALL(obj, IsKeySlotEmpty).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(obj, GetKeySlotContentProps)
        .WillOnce(Return(
            ara::core::Result<
                keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue()));

    auto retValue = mHandler.loadKeySlot();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersKeyStorageProvider, IsKeySlotEmptyFail)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    ara::core::InstanceSpecifier testInstance(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_importTestKey");
    const auto instSpec = testInstance.ToString();
    std::memcpy(mShmObj.buffType.inOut_1.data(), instSpec.data(), instSpec.size());

    mShmObj.buffType.inOutSz_1 = instSpec.size();

    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::_, testing::_))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, LoadKeySlot)
        .WillOnce(Return(ara::core::Result<KeySlotHandleType>::FromValue()));
    EXPECT_CALL(obj, GetAssociatedProviderHandle)
        .WillOnce(Return(ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromValue()));
    EXPECT_CALL(obj, GetKeySlotPrototypeProps)
        .WillOnce(Return(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromValue()));
    EXPECT_CALL(obj, IsKeySlotEmpty).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(obj, GetKeySlotContentProps)
        .WillOnce(Return(
            ara::core::Result<
                keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue()));

    auto retValue = mHandler.loadKeySlot();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(DaemonHandlersKeyStorageProvider, GetKeySlotContentPropsFailure)
{
    static KeyStorageProviderFactory instance;
    MockIKeyStorageProvider obj;
    ara::core::InstanceSpecifier testInstance(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_importTestKey");
    const auto instSpec = testInstance.ToString();
    std::memcpy(mShmObj.buffType.inOut_1.data(), instSpec.data(), instSpec.size());

    mShmObj.buffType.inOutSz_1 = instSpec.size();

    EXPECT_CALL(*mKeyProvider, GetInstance()).Times(1).WillOnce(ReturnRef(instance));
    EXPECT_CALL(*mKeyProvider, Get(testing::_, testing::_))
        .Times(1)
        .WillOnce(
            Return(ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>::FromValue(obj)));
    EXPECT_CALL(obj, LoadKeySlot)
        .WillOnce(Return(ara::core::Result<KeySlotHandleType>::FromValue()));
    EXPECT_CALL(obj, GetAssociatedProviderHandle)
        .WillOnce(Return(ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromValue()));
    EXPECT_CALL(obj, GetKeySlotPrototypeProps)
        .WillOnce(Return(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromValue()));
    EXPECT_CALL(obj, IsKeySlotEmpty).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(obj, GetKeySlotContentProps)
        .WillOnce(Return(
            ara::core::Result<keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
                FromError(ara::crypto::CryptoErrc::kUnreservedResource)));

    auto retValue = mHandler.loadKeySlot();
    ASSERT_EQ(retValue, ipc::IPCReturnCode::NO_ERROR);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
