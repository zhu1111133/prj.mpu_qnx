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
/// @brief     Unit test  for KeyStorageProvider class
/// @author    VRTE security team
/// @copyright 2022
///

#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "MockDecoder.hpp"
#include "MockEncoder.hpp"
#include "MockIKeyManagerConfig.hpp"
#include "MockIKeySlotManager.hpp"
#include "MockIMemoryManager.hpp"
#include "MockIRamKeyContainer.hpp"

#include "StubConfigFactoryEcucfg.hpp"

#include "ksp/KeyStorageProvider.hpp"

#include "AraCoreResultHelper.hpp"

#include "ara/core/instance_specifier.h"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace keystore
{
namespace test
{
using namespace ara::crypto;
using namespace svc::crypto::test;
using namespace svc::crypto::config::test;
using namespace svc::crypto::importfmt::test;
using namespace svc::crypto::importfmt::encoder::test;

ResourceId getResIdForVolContainer(const IOInterfaceHandleType& ioi)
{
    return (ioi.Id & (~0x80000000));
}

IOInterfaceIdType getIoiIdVolContainerFromResId(ResourceId id)
{
    return (id | 0x80000000);
}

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
///
/// @endverbatim

class KeyStorageProvider_UT : public ::testing::Test
{
public:
    KeyStorageProvider_UT():
        memM(new MockIMemoryManager),
        ramC(new MockIRamKeyContainer),
        ksM(new MockIKeySlotManager),
        keyC(static_cast<MockIKeyManagerConfig&>(config::GetInstance())),
        sutKeyStorageProvider(memM, ramC, ksM, keyC)
    {
        importfmt::encoder::test::p_mockEncoder = new importfmt::encoder::test::MockEncoder;
        importfmt::test::p_mockDecoder = new importfmt::test::MockDecoder;

        dummyContentProps.mAlgId = 1;
        dummyContentProps.mContentAllowedUsage = 1;
        dummyContentProps.mIsExportable = true;
        dummyContentProps.mIsSession = false;
        dummyContentProps.mObjectType = CryptoObjectType::kSymmetricKey;
        dummyContentProps.mObjectUid = {{1, 2}, 3};
        dummyContentProps.mObjectSize = 128;

        dummyImportFormat.contentProps = dummyContentProps;
        dummyImportFormat.encoding = importfmt::Encoding::raw;
        dummyImportFormat.isSession = false;
        dummyImportFormat.isExportable = true;
        dummyImportFormat.payload = dummyCryptoMaterialData.data();
        dummyImportFormat.payloadSize = dummyCryptoMaterialData.size();
    }

    ~KeyStorageProvider_UT()
    {
        config::resetInstance();
        delete importfmt::encoder::test::p_mockEncoder;
        delete importfmt::test::p_mockDecoder;
    }

protected:
    std::shared_ptr<MockIMemoryManager> memM;
    std::shared_ptr<MockIRamKeyContainer> ramC;
    std::shared_ptr<MockIKeySlotManager> ksM;
    MockIKeyManagerConfig& keyC;
    KeyStorageProvider sutKeyStorageProvider;

    const ResourceId dummyResId = 1;
    const ResourceId dummyResId2 = 2;
    const KeySlotHandleType dummyKeySlotHandle{3, 1};
    const IOInterfaceHandleType dummyIoiHandleKeySlot{4, 1, false, 0};
    const IOInterfaceHandleType dummyIoiHandleVolContainer{0x80000005, 1, true, 0};
    const ipc::crypto_providers::CryptoProviderId dummyProviderHandle{ipc::crypto_providers::WOLFCRYPT_PROVIDER};
    const ara::core::Vector<std::uint8_t> dummyData{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    const IKeyStorageProvider::CryptoMaterialDataType dummyCryptoMaterialData{dummyData};
    IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps;
    importfmt::Format dummyImportFormat;
};

TEST_F(KeyStorageProvider_UT, DetermineKeySlotOrVolContainer)
{
    // Internaly, KSP uses the isIoiKeySlot API, however this one is not exposed to a user.
    // Thus we test it's functionality with the help of the IsIOInterfaceValid API,
    // which for VolContainer calls to RamKeyContainer and for KeySlots to KeySlotManager.
    // Thus based on who receives a call, we can determine if the IOI was evaluated to
    // be associated with a KeySlot or a VolContainer
    auto myHandle = dummyIoiHandleKeySlot;

    myHandle.Id = 0;
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(myHandle.RuntimeVersion));
    auto res = sutKeyStorageProvider.IsIOInterfaceValid(myHandle);
    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value());

    myHandle.Id = 1;
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(myHandle.RuntimeVersion));
    res = sutKeyStorageProvider.IsIOInterfaceValid(myHandle);
    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value());

    myHandle.Id = 0x7FFFFFFF;
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(myHandle.RuntimeVersion));
    res = sutKeyStorageProvider.IsIOInterfaceValid(myHandle);
    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value());

    myHandle.Id = 0x80000000;
    EXPECT_CALL(*ramC, GetContentProps(getResIdForVolContainer(myHandle)))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));
    res = sutKeyStorageProvider.IsIOInterfaceValid(myHandle);
    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value());

    myHandle.Id = 0x80000001;
    EXPECT_CALL(*ramC, GetContentProps(getResIdForVolContainer(myHandle)))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));
    res = sutKeyStorageProvider.IsIOInterfaceValid(myHandle);
    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value());

    myHandle.Id = 0xFFFFFFFF;
    EXPECT_CALL(*ramC, GetContentProps(getResIdForVolContainer(myHandle)))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));
    res = sutKeyStorageProvider.IsIOInterfaceValid(myHandle);
    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value());
}

TEST_F(KeyStorageProvider_UT, GetCryptoObjectContentProps)
{
    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));

    auto res = sutKeyStorageProvider.GetCryptoObjectContentProps(dummyResId);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyContentProps, res.Value());
}

TEST_F(KeyStorageProvider_UT, GetCryptoObjectData)
{
    EXPECT_CALL(*ramC, GetData(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoMaterialData));

    auto res = sutKeyStorageProvider.GetCryptoObjectData(dummyResId);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyCryptoMaterialData.size(), res.Value().size());
    for (auto i = 0U; i < dummyCryptoMaterialData.size(); ++i)
    {
        ASSERT_EQ(dummyCryptoMaterialData[i], res.Value()[i]);
    }
}

TEST_F(KeyStorageProvider_UT, IncrementRefCountCryptoObject)
{
    EXPECT_CALL(*ramC, IncrementRefCount(dummyResId)).WillOnce(ReturnAraCoreResultValue());

    auto res = sutKeyStorageProvider.IncrementRefCountCryptoObject(dummyResId);

    ASSERT_TRUE(res.HasValue());
}

TEST_F(KeyStorageProvider_UT, DecrementRefCountCryptoObject)
{
    EXPECT_CALL(*ramC, DecrementRefCount(dummyResId)).WillOnce(ReturnAraCoreResultValue());

    auto res = sutKeyStorageProvider.DecrementRefCountCryptoObject(dummyResId);

    ASSERT_TRUE(res.HasValue());
}

TEST_F(KeyStorageProvider_UT, ReleaseKeySlotObject)
{
    EXPECT_CALL(*ksM, decrementRefCount(dummyKeySlotHandle.Id)).Times(1);

    sutKeyStorageProvider.ReleaseKeySlotObject(dummyKeySlotHandle);
}

TEST_F(KeyStorageProvider_UT, FindPublicKey)
{
    EXPECT_CALL(*ramC, FindPublicKey(dummyResId)).WillOnce(ReturnAraCoreResultValue(dummyResId2));

    auto res = sutKeyStorageProvider.FindPublicKey(dummyResId);

    ASSERT_TRUE(res.Value());
    ASSERT_EQ(dummyResId2, res.Value());
}

TEST_F(KeyStorageProvider_UT, InsertCryptoObject)
{
    EXPECT_CALL(*ramC, Insert(dummyContentProps, dummyData.data(), dummyData.size(), true))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));

    auto res = sutKeyStorageProvider.InsertCryptoObject(dummyContentProps,
                                                        dummyData.data(),
                                                        dummyData.size());

    ASSERT_TRUE(res.Value());
    ASSERT_EQ(dummyResId, res.Value());
}

TEST_F(KeyStorageProvider_UT, GetAssociatedProviderHandle)
{
    EXPECT_CALL(keyC, getAssociatedProviderHandle(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyProviderHandle));

    auto res = sutKeyStorageProvider.GetAssociatedProviderHandle(dummyKeySlotHandle);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyProviderHandle, res.Value());
}

TEST_F(KeyStorageProvider_UT, GetKeySlotPrototypeProps)
{
    ara::crypto::keys::KeySlotPrototypeProps dummyProtoProps{};

    EXPECT_CALL(keyC, getPrototypeProps(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyProtoProps));

    auto res = sutKeyStorageProvider.GetKeySlotPrototypeProps(dummyKeySlotHandle);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyProtoProps, res.Value());
}

TEST_F(KeyStorageProvider_UT, GetKeySlotContentProps_Success)
{
    EXPECT_CALL(*ksM, getResourceId(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));

    auto res = sutKeyStorageProvider.GetKeySlotContentProps(dummyKeySlotHandle);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyContentProps, res.Value());
}

TEST_F(KeyStorageProvider_UT, GetKeySlotContentProps_Failure)
{
    EXPECT_CALL(*ksM, getResourceId(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kResourceFault));

    auto res = sutKeyStorageProvider.GetKeySlotContentProps(dummyKeySlotHandle);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kResourceFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, LoadAllKeySlots_Success)
{
    ara::core::Vector<KeySlotIdType> dummyKeySlotIdVec = {1, 2};

    EXPECT_CALL(keyC, getAllKeySlotIds(dummyProviderHandle))
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotIdVec));
    for (const auto& keySlotId: dummyKeySlotIdVec)
    {
        EXPECT_CALL(*ksM, loadKeySlot(keySlotId)).WillOnce(ReturnAraCoreResultValue(keySlotId));
    }

    auto res = sutKeyStorageProvider.LoadAllKeySlots(dummyProviderHandle);

    ASSERT_TRUE(res.HasValue());
}

TEST_F(KeyStorageProvider_UT, LoadAllKeySlots_Failure_ErrorForOneKeySlot)
{
    ara::core::Vector<KeySlotIdType> dummyKeySlotIdVec = {1, 2};

    EXPECT_CALL(keyC, getAllKeySlotIds(dummyProviderHandle))
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotIdVec));
    EXPECT_CALL(*ksM, loadKeySlot(dummyKeySlotIdVec[0]))
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotIdVec[0]));
    EXPECT_CALL(*ksM, loadKeySlot(dummyKeySlotIdVec[1]))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kLogicFault));

    auto res = sutKeyStorageProvider.LoadAllKeySlots(dummyProviderHandle);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kRuntimeFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, LoadAllKeySlots_Failure_EmptyKeySlotIdVector)
{
    ara::core::Vector<KeySlotIdType> dummyKeySlotIdVec = {};

    EXPECT_CALL(keyC, getAllKeySlotIds(dummyProviderHandle))
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotIdVec));

    auto res = sutKeyStorageProvider.LoadAllKeySlots(dummyProviderHandle);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kEmptyContainer, res.Error());
}

TEST_F(KeyStorageProvider_UT, LoadAllKeySlots_Failure_GettingKeySlotIdVector)
{
    EXPECT_CALL(keyC, getAllKeySlotIds(dummyProviderHandle))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kResourceFault));

    auto res = sutKeyStorageProvider.LoadAllKeySlots(dummyProviderHandle);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kRuntimeFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, LoadKeySlot_Success)
{
    ara::core::InstanceSpecifier dummyISpec("dummyISpec");
    auto dummyPeerUid = 0U;

    EXPECT_CALL(*ksM, loadKeySlot(dummyISpec, dummyPeerUid))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.Id));
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.RuntimeVersion));

    auto res = sutKeyStorageProvider.LoadKeySlot(dummyISpec, dummyPeerUid);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyIoiHandleKeySlot.Id, res.Value().Id);
    ASSERT_EQ(dummyIoiHandleKeySlot.RuntimeVersion, res.Value().RuntimeVersion);
}

TEST_F(KeyStorageProvider_UT, LoadKeySlot_Error_GettingRuntimeVersion)
{
    ara::core::InstanceSpecifier dummyISpec("dummyISpec");
    auto dummyPeerUid = 0U;

    EXPECT_CALL(*ksM, loadKeySlot(dummyISpec, dummyPeerUid))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.Id));
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.LoadKeySlot(dummyISpec, dummyPeerUid);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, LoadKeySlot_Error_LoadingKeySlot)
{
    ara::core::InstanceSpecifier dummyISpec("dummyISpec");
    auto dummyPeerUid = 0U;

    EXPECT_CALL(*ksM, loadKeySlot(dummyISpec, dummyPeerUid))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kLogicFault));

    auto res = sutKeyStorageProvider.LoadKeySlot(dummyISpec, dummyPeerUid);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kLogicFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, OpenKeySlot_Success)
{
    bool dummyWriteable = true;
    bool dummySubscribeForUpdates = false;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotHandle.RuntimeVersion));
    EXPECT_CALL(*ksM, openKeySlot(dummyKeySlotHandle.Id, dummyWriteable))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = sutKeyStorageProvider.OpenKeySlot(dummyKeySlotHandle,
                                                 dummySubscribeForUpdates,
                                                 dummyWriteable);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyKeySlotHandle.Id, res.Value().Id);
    ASSERT_EQ(dummyKeySlotHandle.RuntimeVersion, res.Value().RuntimeVersion);
    ASSERT_EQ(dummyWriteable, res.Value().WriteAccess);
    ASSERT_EQ(0, res.Value().InstanceHandle);
}

TEST_F(KeyStorageProvider_UT, OpenKeySlot_Failure_KsmCannotOpenKeySlot)
{
    bool dummyWriteable = true;
    bool dummySubscribeForUpdates = false;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotHandle.RuntimeVersion));
    EXPECT_CALL(*ksM, openKeySlot(dummyKeySlotHandle.Id, dummyWriteable))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kBusyResource));

    auto res = sutKeyStorageProvider.OpenKeySlot(dummyKeySlotHandle,
                                                 dummySubscribeForUpdates,
                                                 dummyWriteable);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kBusyResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, OpenKeySlot_Failure_VersionsNotMatching)
{
    bool dummyWriteable = true;
    bool dummySubscribeForUpdates = false;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotHandle.RuntimeVersion + 1));

    auto res = sutKeyStorageProvider.OpenKeySlot(dummyKeySlotHandle,
                                                 dummySubscribeForUpdates,
                                                 dummyWriteable);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, OpenKeySlot_Failure_FailingToGetVersion)
{
    bool dummyWriteable = true;
    bool dummySubscribeForUpdates = false;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.OpenKeySlot(dummyKeySlotHandle,
                                                 dummySubscribeForUpdates,
                                                 dummyWriteable);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, IsKeySlotEmpty_Success)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotHandle.RuntimeVersion));
    EXPECT_CALL(keyC, isKeySlotEmpty(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(true));

    auto res = sutKeyStorageProvider.IsKeySlotEmpty(dummyKeySlotHandle);

    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value());
}

TEST_F(KeyStorageProvider_UT, IsKeySlotEmpty_Failure_CouldNotGetVersions)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.IsKeySlotEmpty(dummyKeySlotHandle);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, IsKeySlotEmpty_Failure_VersionsNotMatching)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotHandle.RuntimeVersion + 1));

    auto res = sutKeyStorageProvider.IsKeySlotEmpty(dummyKeySlotHandle);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, ClearKeySlot_Success)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotHandle.RuntimeVersion));
    EXPECT_CALL(*ksM, Clear(dummyKeySlotHandle.Id)).WillOnce(ReturnAraCoreResultValue());

    auto res = sutKeyStorageProvider.ClearKeySlot(dummyKeySlotHandle);

    ASSERT_TRUE(res.HasValue());
}

TEST_F(KeyStorageProvider_UT, ClearKeySlot_Failure_VersionsNotMatching)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotHandle.RuntimeVersion + 1));

    auto res = sutKeyStorageProvider.ClearKeySlot(dummyKeySlotHandle);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, ClearKeySlot_Failure_GettingVersionFailed)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyKeySlotHandle.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.ClearKeySlot(dummyKeySlotHandle);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, CloseIOInterface_KeySlot)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;
    myIoiHandle.WriteAccess = true;

    EXPECT_CALL(*ksM, closeKeySlot(myIoiHandle.Id, myIoiHandle.WriteAccess)).Times(1);

    sutKeyStorageProvider.CloseIOInterface(myIoiHandle);
}

TEST_F(KeyStorageProvider_UT, CloseIOInterface_VolContainer)
{
    auto myResId = getResIdForVolContainer(dummyIoiHandleVolContainer);
    EXPECT_CALL(*ramC, DecrementRefCount(myResId)).WillOnce(ReturnAraCoreResultValue());

    sutKeyStorageProvider.CloseIOInterface(dummyIoiHandleVolContainer);
}

TEST_F(KeyStorageProvider_UT, CloseIOInterface_VolContainer_WithInstanceHandle)
{
    auto myIoiHandle = dummyIoiHandleVolContainer;
    myIoiHandle.InstanceHandle = 2;

    auto myResId = getResIdForVolContainer(dummyIoiHandleVolContainer);
    EXPECT_CALL(*ramC, DecrementRefCount(myResId)).WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ramC, DecrementRefCount(myIoiHandle.InstanceHandle))
        .WillOnce(ReturnAraCoreResultValue());

    sutKeyStorageProvider.CloseIOInterface(myIoiHandle);
}

TEST_F(KeyStorageProvider_UT, IsIOInterfaceValid_KeySlot_Success)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.RuntimeVersion));

    auto res = sutKeyStorageProvider.IsIOInterfaceValid(dummyIoiHandleKeySlot);

    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value());
}

TEST_F(KeyStorageProvider_UT, IsIOInterfaceValid_KeySlot_Failure_RuntimeVersionNotMatching)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.RuntimeVersion + 1));

    auto res = sutKeyStorageProvider.IsIOInterfaceValid(dummyIoiHandleKeySlot);

    ASSERT_TRUE(res.HasValue());
    ASSERT_FALSE(res.Value());
}

TEST_F(KeyStorageProvider_UT, IsIOInterfaceValid_KeySlot_Failure_CouldNotGetVersion)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kResourceFault));

    auto res = sutKeyStorageProvider.IsIOInterfaceValid(dummyIoiHandleKeySlot);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, IsIOInterfaceValid_VolContainer_Success)
{
    auto myResId = getResIdForVolContainer(dummyIoiHandleVolContainer);
    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));

    auto res = sutKeyStorageProvider.IsIOInterfaceValid(dummyIoiHandleVolContainer);

    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value());
}

TEST_F(KeyStorageProvider_UT, IsIOInterfaceValid_VolContainer_NoRessourece)
{
    auto myResId = getResIdForVolContainer(dummyIoiHandleVolContainer);
    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kResourceFault));

    auto res = sutKeyStorageProvider.IsIOInterfaceValid(dummyIoiHandleVolContainer);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, GetIOInterfaceContentProps_KeySlot_Success)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.RuntimeVersion));
    EXPECT_CALL(*ksM, getResourceId(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));

    auto res = sutKeyStorageProvider.GetIOInterfaceContentProps(dummyIoiHandleKeySlot);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyContentProps, res.Value());
}

TEST_F(KeyStorageProvider_UT, GetIOInterfaceContentProps_KeySlot_Failure_GettingContentProps)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.RuntimeVersion));
    EXPECT_CALL(*ksM, getResourceId(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.GetIOInterfaceContentProps(dummyIoiHandleKeySlot);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, GetIOInterfaceContentProps_KeySlot_Failure_GettingResourceId)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.RuntimeVersion));
    EXPECT_CALL(*ksM, getResourceId(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kResourceFault));

    auto res = sutKeyStorageProvider.GetIOInterfaceContentProps(dummyIoiHandleKeySlot);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kResourceFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, GetIOInterfaceContentProps_KeySlot_Failure_RuntimeVersionsNotMatching)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.RuntimeVersion + 1));

    auto res = sutKeyStorageProvider.GetIOInterfaceContentProps(dummyIoiHandleKeySlot);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, GetIOInterfaceContentProps_KeySlot_Failure_GettingRuntimeVersions)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kResourceFault));

    auto res = sutKeyStorageProvider.GetIOInterfaceContentProps(dummyIoiHandleKeySlot);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, GetIOInterfaceContentProps_VolContainer_Success)
{
    auto myResId = getResIdForVolContainer(dummyIoiHandleVolContainer);
    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));

    auto res = sutKeyStorageProvider.GetIOInterfaceContentProps(dummyIoiHandleVolContainer);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyContentProps, res.Value());
}

TEST_F(KeyStorageProvider_UT, GetIOInterfaceContentProps_VolContainer_Failure_GettingContentProps)
{
    auto myResId = getResIdForVolContainer(dummyIoiHandleVolContainer);

    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kResourceFault));

    auto res = sutKeyStorageProvider.GetIOInterfaceContentProps(dummyIoiHandleVolContainer);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kResourceFault, res.Error());
}

TEST_F(KeyStorageProvider_UT,
       GetIOInterfaceContentProps_VolContainer_Failure_GettingContentPropsForValidityCheck)
{
    auto myResId = getResIdForVolContainer(dummyIoiHandleVolContainer);

    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kResourceFault));

    auto res = sutKeyStorageProvider.GetIOInterfaceContentProps(dummyIoiHandleVolContainer);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, SetIOInterfaceData_KeySlot_Success)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoiHandle.RuntimeVersion));
    EXPECT_CALL(*ramC,
                Insert(dummyContentProps,
                       dummyCryptoMaterialData.data(),
                       dummyCryptoMaterialData.size(),
                       true))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ksM, importToKeySlot(myIoiHandle.Id, dummyResId))
        .WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ramC, DecrementRefCount(dummyResId)).WillOnce(ReturnAraCoreResultValue());

    auto res = sutKeyStorageProvider.SetIOInterfaceData(myIoiHandle,
                                                        dummyContentProps,
                                                        dummyCryptoMaterialData);

    ASSERT_TRUE(res.HasValue());

    ASSERT_EQ(dummyIoiHandleKeySlot.RuntimeVersion + 1, myIoiHandle.RuntimeVersion);
}

TEST_F(KeyStorageProvider_UT, SetIOInterfaceData_KeySlot_Failure_ImportToKeySlot)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoiHandle.RuntimeVersion));
    EXPECT_CALL(*ramC,
                Insert(dummyContentProps,
                       dummyCryptoMaterialData.data(),
                       dummyCryptoMaterialData.size(),
                       true))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ksM, importToKeySlot(myIoiHandle.Id, dummyResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kResourceFault));
    EXPECT_CALL(*ramC, DecrementRefCount(dummyResId)).WillOnce(ReturnAraCoreResultValue());

    auto res = sutKeyStorageProvider.SetIOInterfaceData(myIoiHandle,
                                                        dummyContentProps,
                                                        dummyCryptoMaterialData);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kResourceFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, SetIOInterfaceData_KeySlot_Failure_Insert)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoiHandle.RuntimeVersion));
    EXPECT_CALL(*ramC,
                Insert(dummyContentProps,
                       dummyCryptoMaterialData.data(),
                       dummyCryptoMaterialData.size(),
                       true))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kInsufficientResource));

    auto res = sutKeyStorageProvider.SetIOInterfaceData(myIoiHandle,
                                                        dummyContentProps,
                                                        dummyCryptoMaterialData);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kInsufficientResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, SetIOInterfaceData_KeySlot_Failure_RuntimeVersionNotMatching)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoiHandle.RuntimeVersion + 1));

    auto res = sutKeyStorageProvider.SetIOInterfaceData(myIoiHandle,
                                                        dummyContentProps,
                                                        dummyCryptoMaterialData);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, SetIOInterfaceData_KeySlot_Failure_CouldNotGetVersion)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.SetIOInterfaceData(myIoiHandle,
                                                        dummyContentProps,
                                                        dummyCryptoMaterialData);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, SetIOInterfaceData_VolContainer_Success)
{
    auto myIoiHandle = dummyIoiHandleVolContainer;
    EXPECT_CALL(*ramC, GetContentProps).WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ramC, SetContentProps).WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ramC, SetValue).WillOnce(ReturnAraCoreResultValue());

    auto res = sutKeyStorageProvider.SetIOInterfaceData(myIoiHandle,
                                                        dummyContentProps,
                                                        dummyCryptoMaterialData);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyIoiHandleVolContainer.RuntimeVersion + 1, myIoiHandle.RuntimeVersion);
    ASSERT_EQ(0, myIoiHandle.InstanceHandle);
}

TEST_F(KeyStorageProvider_UT, SetIOInterfaceData_VolContainer_Failure_SetValue)
{
    auto myIoiHandle = dummyIoiHandleVolContainer;

    EXPECT_CALL(*ramC, GetContentProps).WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ramC, SetContentProps).WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ramC, SetValue).WillOnce(ReturnAraCoreResultError(CryptoErrc::kResourceFault));

    auto res = sutKeyStorageProvider.SetIOInterfaceData(myIoiHandle,
                                                        dummyContentProps,
                                                        dummyCryptoMaterialData);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kResourceFault, res.Error());
}

TEST_F(KeyStorageProvider_UT,
       SetIOInterfaceData_VolContainer_Failure_GettingContentPropsToValidateValidity)
{
    auto myIoiHandle = dummyIoiHandleVolContainer;
    auto myResId = getResIdForVolContainer(myIoiHandle);

    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kResourceFault));

    auto res = sutKeyStorageProvider.SetIOInterfaceData(myIoiHandle,
                                                        dummyContentProps,
                                                        dummyCryptoMaterialData);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, AllocVolatileContainer_Success)
{
    std::size_t reqSize = 10;

    EXPECT_CALL(*ramC, AllocateElement(reqSize)).WillOnce(ReturnAraCoreResultValue(dummyResId));

    EXPECT_CALL(*ramC, GetContentProps).WillOnce(ReturnAraCoreResultValue(dummyContentProps));

    EXPECT_CALL(*ramC, SetContentProps).WillOnce(ReturnAraCoreResultValue());

    auto res =
        sutKeyStorageProvider.AllocVolatileContainer(ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                                     reqSize);

    auto remapped = getIoiIdVolContainerFromResId(dummyResId);
    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(remapped, res.Value().Id);
    ASSERT_EQ(0, res.Value().RuntimeVersion);
    ASSERT_EQ(0, res.Value().InstanceHandle);
    ASSERT_TRUE(res.Value().WriteAccess);
}

TEST_F(KeyStorageProvider_UT, AllocVolatileContainer_Success_DefaultSize)
{
    EXPECT_CALL(*ramC, AllocateElement(IRamKeyContainer::MAX_KEY_SIZE))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));

    EXPECT_CALL(*ramC, GetContentProps).WillOnce(ReturnAraCoreResultValue(dummyContentProps));

    EXPECT_CALL(*ramC, SetContentProps).WillOnce(ReturnAraCoreResultValue());

    auto res =
        sutKeyStorageProvider.AllocVolatileContainer(ipc::crypto_providers::WOLFCRYPT_PROVIDER, 0);

    auto remapped = getIoiIdVolContainerFromResId(dummyResId);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(remapped, res.Value().Id);
    ASSERT_EQ(0, res.Value().RuntimeVersion);
    ASSERT_EQ(0, res.Value().InstanceHandle);
    ASSERT_TRUE(res.Value().WriteAccess);
}

TEST_F(KeyStorageProvider_UT, AllocVolatileContainer_Failure)
{
    EXPECT_CALL(*ramC, AllocateElement(IRamKeyContainer::MAX_KEY_SIZE))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res =
        sutKeyStorageProvider.AllocVolatileContainer(ipc::crypto_providers::WOLFCRYPT_PROVIDER, 0);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, LoadFromIOInterface_KeySlot_Success)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.RuntimeVersion));
    EXPECT_CALL(keyC, getContentProps(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));
    EXPECT_CALL(*ksM, loadKey(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));

    auto res = sutKeyStorageProvider.LoadFromIOInterface(dummyIoiHandleKeySlot,
                                                         CryptoObjectType::kUndefined);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyResId, res.Value());
}

TEST_F(KeyStorageProvider_UT, LoadFromIOInterface_KeySlot_Failure_ExpectedTypeNotMatching)
{
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.RuntimeVersion));
    EXPECT_CALL(keyC, getContentProps(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(myContentProps));

    auto res = sutKeyStorageProvider.LoadFromIOInterface(dummyIoiHandleKeySlot,
                                                         CryptoObjectType::kPrivateKey);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kIncompatibleObject, res.Error());
}

TEST_F(KeyStorageProvider_UT, LoadFromIOInterface_KeySlot_Failure_LoadKey)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.RuntimeVersion));
    EXPECT_CALL(keyC, getContentProps(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));
    EXPECT_CALL(*ksM, loadKey(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kRuntimeFault));

    auto res = sutKeyStorageProvider.LoadFromIOInterface(dummyIoiHandleKeySlot,
                                                         CryptoObjectType::kUndefined);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kRuntimeFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, LoadFromIOInterface_KeySlot_Failure_GettingContentProps)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.RuntimeVersion));
    EXPECT_CALL(keyC, getContentProps(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kRuntimeFault));

    auto res = sutKeyStorageProvider.LoadFromIOInterface(dummyIoiHandleKeySlot,
                                                         CryptoObjectType::kUndefined);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kRuntimeFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, LoadFromIOInterface_KeySlot_Failure_RuntimeVersionNotMatching)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyIoiHandleKeySlot.RuntimeVersion + 1));

    auto res = sutKeyStorageProvider.LoadFromIOInterface(dummyIoiHandleKeySlot,
                                                         CryptoObjectType::kUndefined);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, LoadFromIOInterface_KeySlot_Failure_GettingRuntimeVersion)
{
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(dummyIoiHandleKeySlot.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kRuntimeFault));

    auto res = sutKeyStorageProvider.LoadFromIOInterface(dummyIoiHandleKeySlot,
                                                         CryptoObjectType::kUndefined);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, LoadFromIOInterface_VolContainer_Success_NoInstanceHandle)
{
    auto myResId = getResIdForVolContainer(dummyIoiHandleVolContainer);

    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));
    EXPECT_CALL(*ramC, DuplicateElement(myResId, true))
        .WillOnce(ReturnAraCoreResultValue(dummyResId2));
    EXPECT_CALL(*ramC, IncrementRefCount(dummyResId2)).WillOnce(ReturnAraCoreResultValue());

    auto res = sutKeyStorageProvider.LoadFromIOInterface(dummyIoiHandleVolContainer,
                                                         CryptoObjectType::kUndefined);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyResId2, res.Value());
    ASSERT_EQ(dummyResId2, dummyIoiHandleVolContainer.InstanceHandle);
}

TEST_F(KeyStorageProvider_UT,
       LoadFromIOInterface_VolContainer_Failure_NoInstanceHandle_CouldNotDuplicateElement)
{
    auto myResId = getResIdForVolContainer(dummyIoiHandleVolContainer);

    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));
    EXPECT_CALL(*ramC, DuplicateElement(myResId, true))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kRuntimeFault));

    auto res = sutKeyStorageProvider.LoadFromIOInterface(dummyIoiHandleVolContainer,
                                                         CryptoObjectType::kUndefined);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT,
       LoadFromIOInterface_VolContainer_Failure_NoInstanceHandle_CouldNotGetContentProps)
{
    auto myResId = getResIdForVolContainer(dummyIoiHandleVolContainer);

    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kRuntimeFault));

    auto res = sutKeyStorageProvider.LoadFromIOInterface(dummyIoiHandleVolContainer,
                                                         CryptoObjectType::kUndefined);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kRuntimeFault, res.Error());
}

TEST_F(KeyStorageProvider_UT,
       LoadFromIOInterface_VolContainer_Failure_NoInstanceHandle_ExpectedTypeNotMatching)
{
    auto myResId = getResIdForVolContainer(dummyIoiHandleVolContainer);
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));

    auto res = sutKeyStorageProvider.LoadFromIOInterface(dummyIoiHandleVolContainer,
                                                         CryptoObjectType::kPrivateKey);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kIncompatibleObject, res.Error());
}

TEST_F(KeyStorageProvider_UT,
       LoadFromIOInterface_VolContainer_Failure_NoInstanceHandle_EmptyContainer)
{
    auto myResId = getResIdForVolContainer(dummyIoiHandleVolContainer);
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = 0;

    EXPECT_CALL(*ramC, GetContentProps(myResId)).WillOnce(ReturnAraCoreResultValue(myContentProps));

    auto res = sutKeyStorageProvider.LoadFromIOInterface(dummyIoiHandleVolContainer,
                                                         CryptoObjectType::kUndefined);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kEmptyContainer, res.Error());
}

TEST_F(KeyStorageProvider_UT, LoadFromIOInterface_VolContainer_Success_WithInstanceHandle)
{
    auto myIoiHandle = dummyIoiHandleVolContainer;
    myIoiHandle.InstanceHandle = dummyResId;

    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));
    EXPECT_CALL(*ramC, IncrementRefCount(dummyResId)).WillOnce(ReturnAraCoreResultValue());

    auto res = sutKeyStorageProvider.LoadFromIOInterface(myIoiHandle, CryptoObjectType::kUndefined);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyResId, res.Value());
}

TEST_F(KeyStorageProvider_UT,
       LoadFromIOInterface_VolContainer_Failure_WithInstanceHandle_CouldNotGetContentProps)
{
    auto myIoiHandle = dummyIoiHandleVolContainer;
    myIoiHandle.InstanceHandle = dummyResId;

    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kRuntimeFault));

    auto res = sutKeyStorageProvider.LoadFromIOInterface(myIoiHandle, CryptoObjectType::kUndefined);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kRuntimeFault, res.Error());
}

TEST_F(KeyStorageProvider_UT,
       LoadFromIOInterface_VolContainer_Failure_WithInstanceHandle_ExpectedTypeNotMatching)
{
    auto myIoiHandle = dummyIoiHandleVolContainer;
    myIoiHandle.InstanceHandle = dummyResId;

    auto myContentProps = dummyContentProps;
    myContentProps.mObjectType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(myContentProps));

    auto res =
        sutKeyStorageProvider.LoadFromIOInterface(myIoiHandle, CryptoObjectType::kPrivateKey);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kIncompatibleObject, res.Error());
}

TEST_F(KeyStorageProvider_UT,
       LoadFromIOInterface_VolContainer_Failure_WithInstanceHandle_EmptyContainer)
{
    auto myIoiHandle = dummyIoiHandleVolContainer;
    myIoiHandle.InstanceHandle = dummyResId;

    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = 0;

    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(myContentProps));

    auto res =
        sutKeyStorageProvider.LoadFromIOInterface(myIoiHandle, CryptoObjectType::kPrivateKey);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kEmptyContainer, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Success_KeySlot)
{
    auto myIoiHandleSource = dummyIoiHandleKeySlot;
    auto myKeySlotHandleTarget = dummyKeySlotHandle;

    // Check for source
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoiHandleSource.RuntimeVersion));
    // Check of target
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myKeySlotHandleTarget.Id))
        .WillOnce(ReturnAraCoreResultValue(myKeySlotHandleTarget.RuntimeVersion));
    EXPECT_CALL(keyC, isKeySlotEmpty(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*ksM, getResourceId(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ksM, openKeySlot(myKeySlotHandleTarget.Id, true))
        .WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ksM, importToKeySlot(myKeySlotHandleTarget.Id, dummyResId))
        .WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ksM, closeKeySlot(myKeySlotHandleTarget.Id, true)).Times(1);

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyKeySlotHandle.RuntimeVersion + 1, myKeySlotHandleTarget.RuntimeVersion);
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Success_VolContainer_NoInstanceHandle)
{
    auto myKeySlotHandleTarget = dummyKeySlotHandle;
    auto myIoiHandleSource = dummyIoiHandleVolContainer;
    auto myResId = getResIdForVolContainer(myIoiHandleSource);

    // Check for source
    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));
    // Check of target
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myKeySlotHandleTarget.Id))
        .WillOnce(ReturnAraCoreResultValue(myKeySlotHandleTarget.RuntimeVersion));
    EXPECT_CALL(*ramC, IsElementEmpty(myResId)).WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*ramC, DuplicateElement(myResId, true))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ksM, openKeySlot(myKeySlotHandleTarget.Id, true))
        .WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ksM, importToKeySlot(myKeySlotHandleTarget.Id, dummyResId))
        .WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ksM, closeKeySlot(myKeySlotHandleTarget.Id, true)).Times(1);

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyResId, myIoiHandleSource.InstanceHandle);
    ASSERT_EQ(dummyKeySlotHandle.RuntimeVersion + 1, myKeySlotHandleTarget.RuntimeVersion);
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Success_VolContainer_WithInstanceHandle)
{
    auto myKeySlotHandleTarget = dummyKeySlotHandle;
    auto myIoiHandleSource = dummyIoiHandleVolContainer;
    myIoiHandleSource.InstanceHandle = dummyResId;
    auto myResId = getResIdForVolContainer(myIoiHandleSource);

    // Check for source
    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));
    // Check of target
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myKeySlotHandleTarget.Id))
        .WillOnce(ReturnAraCoreResultValue(myKeySlotHandleTarget.RuntimeVersion));
    EXPECT_CALL(*ksM, openKeySlot(myKeySlotHandleTarget.Id, true))
        .WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ksM, importToKeySlot(myKeySlotHandleTarget.Id, dummyResId))
        .WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ksM, closeKeySlot(myKeySlotHandleTarget.Id, true)).Times(1);

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyResId, myIoiHandleSource.InstanceHandle);
    ASSERT_EQ(dummyKeySlotHandle.RuntimeVersion + 1, myKeySlotHandleTarget.RuntimeVersion);
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Failure_ImportToKeySlot)
{
    auto myKeySlotHandleTarget = dummyKeySlotHandle;
    auto myIoiHandleSource = dummyIoiHandleKeySlot;

    // Check for source
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoiHandleSource.RuntimeVersion));
    // Check of target
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myKeySlotHandleTarget.Id))
        .WillOnce(ReturnAraCoreResultValue(myKeySlotHandleTarget.RuntimeVersion));
    EXPECT_CALL(keyC, isKeySlotEmpty(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*ksM, getResourceId(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ksM, openKeySlot(myKeySlotHandleTarget.Id, true))
        .WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ksM, importToKeySlot(myKeySlotHandleTarget.Id, dummyResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kRuntimeFault));
    EXPECT_CALL(*ksM, closeKeySlot(myKeySlotHandleTarget.Id, true)).Times(1);

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kRuntimeFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Failure_OpenKeySlot)
{
    auto myKeySlotHandleTarget = dummyKeySlotHandle;
    auto myIoiHandleSource = dummyIoiHandleKeySlot;

    // Check for source
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoiHandleSource.RuntimeVersion));
    // Check of target
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myKeySlotHandleTarget.Id))
        .WillOnce(ReturnAraCoreResultValue(myKeySlotHandleTarget.RuntimeVersion));
    EXPECT_CALL(keyC, isKeySlotEmpty(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*ksM, getResourceId(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ksM, openKeySlot(myKeySlotHandleTarget.Id, true))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kRuntimeFault));

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kRuntimeFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Failure_KeySlotIsEmpty)
{
    auto myKeySlotHandleTarget = dummyKeySlotHandle;
    auto myIoiHandleSource = dummyIoiHandleKeySlot;

    // Check for source
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoiHandleSource.RuntimeVersion));
    // Check of target
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myKeySlotHandleTarget.Id))
        .WillOnce(ReturnAraCoreResultValue(myKeySlotHandleTarget.RuntimeVersion));
    EXPECT_CALL(keyC, isKeySlotEmpty(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(true));

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kEmptyContainer, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Failure_VolContainerIsEmpty)
{
    auto myKeySlotHandleTarget = dummyKeySlotHandle;
    auto myIoiHandleSource = dummyIoiHandleVolContainer;
    auto myResId = getResIdForVolContainer(myIoiHandleSource);

    // Check for source
    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));
    // Check of target
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myKeySlotHandleTarget.Id))
        .WillOnce(ReturnAraCoreResultValue(myKeySlotHandleTarget.RuntimeVersion));
    EXPECT_CALL(*ramC, IsElementEmpty(myResId)).WillOnce(ReturnAraCoreResultValue(true));

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kEmptyContainer, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Failure_GettingEmptyStatus_KeySlot)
{
    auto myKeySlotHandleTarget = dummyKeySlotHandle;
    auto myIoiHandleSource = dummyIoiHandleKeySlot;

    // Check for source
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoiHandleSource.RuntimeVersion));
    // Check of target
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myKeySlotHandleTarget.Id))
        .WillOnce(ReturnAraCoreResultValue(myKeySlotHandleTarget.RuntimeVersion));
    EXPECT_CALL(keyC, isKeySlotEmpty(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kResourceFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Failure_GettingEmptyStatus_VolContainer)
{
    auto myKeySlotHandleTarget = dummyKeySlotHandle;
    auto myIoiHandleSource = dummyIoiHandleVolContainer;
    auto myResId = getResIdForVolContainer(myIoiHandleSource);

    // Check for source
    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));
    // Check of target
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myKeySlotHandleTarget.Id))
        .WillOnce(ReturnAraCoreResultValue(myKeySlotHandleTarget.RuntimeVersion));
    EXPECT_CALL(*ramC, IsElementEmpty(myResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kResourceFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Failure_VolContainer_CouldNotDuplicate)
{
    auto myKeySlotHandleTarget = dummyKeySlotHandle;
    auto myIoiHandleSource = dummyIoiHandleVolContainer;
    auto myResId = getResIdForVolContainer(myIoiHandleSource);

    // Check for source
    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));
    // Check of target
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myKeySlotHandleTarget.Id))
        .WillOnce(ReturnAraCoreResultValue(myKeySlotHandleTarget.RuntimeVersion));
    EXPECT_CALL(*ramC, IsElementEmpty(myResId)).WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*ramC, DuplicateElement(myResId, true))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Failure_KeySlot_FailureGettingResourceId)
{
    auto myKeySlotHandleTarget = dummyKeySlotHandle;
    auto myIoiHandleSource = dummyIoiHandleKeySlot;

    // Check for source
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoiHandleSource.RuntimeVersion));
    // Check of target
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myKeySlotHandleTarget.Id))
        .WillOnce(ReturnAraCoreResultValue(myKeySlotHandleTarget.RuntimeVersion));
    EXPECT_CALL(keyC, isKeySlotEmpty(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*ksM, getResourceId(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res =
        sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, dummyIoiHandleKeySlot);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Failure_TargetKeySlotOutOfDate)
{
    auto myIoiHandleSource = dummyIoiHandleKeySlot;
    auto myKeySlotHandleTarget = dummyKeySlotHandle;

    // Check for source
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoiHandleSource.RuntimeVersion));
    // Check of target
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myKeySlotHandleTarget.Id))
        .WillOnce(ReturnAraCoreResultValue(myKeySlotHandleTarget.RuntimeVersion + 1));

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Failure_CouldNotGetTargetKeySlotVersion)
{
    auto myIoiHandleSource = dummyIoiHandleKeySlot;
    auto myKeySlotHandleTarget = dummyKeySlotHandle;

    // Check for source
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoiHandleSource.RuntimeVersion));
    // Check of target
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myKeySlotHandleTarget.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Failure_SourceIoiInValid)
{
    auto myIoiHandleSource = dummyIoiHandleKeySlot;
    auto myKeySlotHandleTarget = dummyKeySlotHandle;

    // Check for source
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoiHandleSource.RuntimeVersion + 1));

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCopyToKeySlot_Failure_CouldNotGetSourceIOIVersion)
{
    auto myIoiHandleSource = dummyIoiHandleKeySlot;
    auto myKeySlotHandleTarget = dummyKeySlotHandle;

    // Check for source
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandleSource.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.SaveCopyToKeySlot(myKeySlotHandleTarget, myIoiHandleSource);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

ACTION_P3(PopulateImportFormat, dummyContentProps, payloadPtr, payloadSize)
{
    StaticAssertTypeEq<importfmt::Format&, arg0_type>();
    auto& fmt = static_cast<importfmt::Format&>(arg0);
    fmt.contentProps = dummyContentProps;
    fmt.encoding = importfmt::Encoding::raw;
    fmt.isSession = dummyContentProps.mIsSession;
    fmt.isExportable = dummyContentProps.mIsExportable;
    fmt.payload = payloadPtr;
    fmt.payloadSize = payloadSize;

    return true;
}

TEST_F(KeyStorageProvider_UT, ImportToIOInterface_Success_KeySlot)
{
    auto myIoi = dummyIoiHandleKeySlot;

    std::uint8_t serializedData[] = "someMetaDataAndPayload";
    std::uint8_t payloadData[] = "payload";
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = sizeof(payloadData);

    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decoder(serializedData, sizeof(serializedData)))
        .Times(1);
    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decode)
        .WillOnce(PopulateImportFormat(myContentProps, payloadData, sizeof(payloadData)));
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoi.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoi.RuntimeVersion));
    EXPECT_CALL(*ramC, Insert(myContentProps, payloadData, sizeof(payloadData), true))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ksM, importToKeySlot(myIoi.Id, dummyResId)).WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ramC, DecrementRefCount(dummyResId)).WillOnce(ReturnAraCoreResultValue());

    EXPECT_CALL(keyC, getAssociatedProviderHandle)
        .WillRepeatedly(ReturnAraCoreResultValue(dummyProviderHandle));

    auto res = sutKeyStorageProvider.ImportToIOInterface(myIoi,
                                                         serializedData,
                                                         CryptoObjectType::kUndefined,
                                                         false);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyIoiHandleKeySlot.RuntimeVersion + 1, myIoi.RuntimeVersion);
}

TEST_F(KeyStorageProvider_UT, ImportToIOInterface_Failure_KeySlot_importToKeySlot)
{
    auto myIoi = dummyIoiHandleKeySlot;
    std::uint8_t serializedData[] = "someMetaDataAndPayload";
    std::uint8_t payloadData[] = "payload";
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = sizeof(payloadData);

    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decoder(serializedData, sizeof(serializedData)))
        .Times(1);
    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decode)
        .WillOnce(PopulateImportFormat(myContentProps, payloadData, sizeof(payloadData)));
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoi.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoi.RuntimeVersion));
    EXPECT_CALL(*ramC, Insert(myContentProps, payloadData, sizeof(payloadData), true))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ksM, importToKeySlot(myIoi.Id, dummyResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));
    EXPECT_CALL(*ramC, DecrementRefCount(dummyResId)).WillOnce(ReturnAraCoreResultValue());

    EXPECT_CALL(keyC, getAssociatedProviderHandle)
        .WillRepeatedly(ReturnAraCoreResultValue(dummyProviderHandle));

    auto res = sutKeyStorageProvider.ImportToIOInterface(myIoi,
                                                         serializedData,
                                                         CryptoObjectType::kUndefined,
                                                         false);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, ImportToIOInterface_Failure_KeySlot_Insert)
{
    auto myIoi = dummyIoiHandleKeySlot;
    std::uint8_t serializedData[] = "someMetaDataAndPayload";
    std::uint8_t payloadData[] = "payload";
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = sizeof(payloadData);

    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decoder(serializedData, sizeof(serializedData)))
        .Times(1);
    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decode)
        .WillOnce(PopulateImportFormat(myContentProps, payloadData, sizeof(payloadData)));
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoi.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoi.RuntimeVersion));
    EXPECT_CALL(*ramC, Insert(myContentProps, payloadData, sizeof(payloadData), true))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kInsufficientResource));

    EXPECT_CALL(keyC, getAssociatedProviderHandle)
        .WillRepeatedly(ReturnAraCoreResultValue(dummyProviderHandle));

    auto res = sutKeyStorageProvider.ImportToIOInterface(myIoi,
                                                         serializedData,
                                                         CryptoObjectType::kUndefined,
                                                         false);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kInsufficientResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, ImportToIOInterface_Failure_KeySlot_targetIoiNotValid)
{
    auto myIoi = dummyIoiHandleKeySlot;
    std::uint8_t serializedData[] = "someMetaDataAndPayload";
    std::uint8_t payloadData[] = "payload";
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = sizeof(payloadData);

    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decoder(serializedData, sizeof(serializedData)))
        .Times(1);
    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decode)
        .WillOnce(PopulateImportFormat(myContentProps, payloadData, sizeof(payloadData)));
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoi.Id))
        .WillOnce(ReturnAraCoreResultValue(myIoi.RuntimeVersion + 1));

    auto res = sutKeyStorageProvider.ImportToIOInterface(myIoi,
                                                         serializedData,
                                                         CryptoObjectType::kUndefined,
                                                         false);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, ImportToIOInterface_Failure_KeySlot_CouldNotGetTargetIoiVersion)
{
    auto myIoi = dummyIoiHandleKeySlot;
    std::uint8_t serializedData[] = "someMetaDataAndPayload";
    std::uint8_t payloadData[] = "payload";
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = sizeof(payloadData);

    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decoder(serializedData, sizeof(serializedData)))
        .Times(1);
    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decode)
        .WillOnce(PopulateImportFormat(myContentProps, payloadData, sizeof(payloadData)));
    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoi.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.ImportToIOInterface(myIoi,
                                                         serializedData,
                                                         CryptoObjectType::kUndefined,
                                                         false);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, ImportToIOInterface_Success_VolContainer)
{
    auto myIoi = dummyIoiHandleVolContainer;
    myIoi.InstanceHandle = dummyResId;
    auto myResId = getResIdForVolContainer(myIoi);
    std::uint8_t serializedData[] = "someMetaDataAndPayload";
    std::uint8_t payloadData[] = "payload";
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = sizeof(payloadData);

    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decoder(serializedData, sizeof(serializedData)))
        .Times(1);
    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decode)
        .WillOnce(PopulateImportFormat(myContentProps, payloadData, sizeof(payloadData)));
    EXPECT_CALL(*ramC, GetContentProps).WillRepeatedly(ReturnAraCoreResultValue(dummyContentProps));
    EXPECT_CALL(*ramC, GetPayloadCapacity(myResId))
        .WillOnce(ReturnAraCoreResultValue((std::size_t)4096));
    EXPECT_CALL(*ramC, SetContentProps(myResId, myContentProps))
        .WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ramC, SetValue(myResId, payloadData, sizeof(payloadData)))
        .WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ramC, DecrementRefCount(myIoi.InstanceHandle))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = sutKeyStorageProvider.ImportToIOInterface(myIoi,
                                                         serializedData,
                                                         CryptoObjectType::kUndefined,
                                                         false);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyIoiHandleVolContainer.RuntimeVersion + 1, myIoi.RuntimeVersion);
    ASSERT_EQ(0, myIoi.InstanceHandle);
}

TEST_F(KeyStorageProvider_UT, ImportToIOInterface_Failure_VolContainer_SettingValue)
{
    auto myIoi = dummyIoiHandleVolContainer;
    auto myResId = getResIdForVolContainer(myIoi);
    std::uint8_t serializedData[] = "someMetaDataAndPayload";
    std::uint8_t payloadData[] = "payload";
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = sizeof(payloadData);

    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decoder(serializedData, sizeof(serializedData)))
        .Times(1);
    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decode)
        .WillOnce(PopulateImportFormat(myContentProps, payloadData, sizeof(payloadData)));
    EXPECT_CALL(*ramC, GetContentProps).WillRepeatedly(ReturnAraCoreResultValue(dummyContentProps));
    EXPECT_CALL(*ramC, GetPayloadCapacity(myResId))
        .WillOnce(ReturnAraCoreResultValue((size_t)4096));
    EXPECT_CALL(*ramC, SetContentProps(myResId, myContentProps))
        .WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ramC, SetValue(myResId, payloadData, sizeof(payloadData)))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.ImportToIOInterface(myIoi,
                                                         serializedData,
                                                         CryptoObjectType::kUndefined,
                                                         false);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, ImportToIOInterface_Failure_VolContainer_SettingContentProps)
{
    auto myIoi = dummyIoiHandleVolContainer;
    auto myResId = getResIdForVolContainer(myIoi);
    std::uint8_t serializedData[] = "someMetaDataAndPayload";
    std::uint8_t payloadData[] = "payload";
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = sizeof(payloadData);

    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decoder(serializedData, sizeof(serializedData)))
        .Times(1);
    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decode)
        .WillOnce(PopulateImportFormat(myContentProps, payloadData, sizeof(payloadData)));
    EXPECT_CALL(*ramC, GetContentProps).WillRepeatedly(ReturnAraCoreResultValue(dummyContentProps));
    EXPECT_CALL(*ramC, GetPayloadCapacity(myResId))
        .WillOnce(ReturnAraCoreResultValue((size_t)4096));
    EXPECT_CALL(*ramC, SetContentProps(myResId, myContentProps))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.ImportToIOInterface(myIoi,
                                                         serializedData,
                                                         CryptoObjectType::kUndefined,
                                                         false);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, ImportToIOInterface_Failure_VolContainer_InsufficientCapacity)
{
    auto myIoi = dummyIoiHandleVolContainer;
    auto myResId = getResIdForVolContainer(myIoi);
    std::uint8_t serializedData[] = "someMetaDataAndPayload";
    std::uint8_t payloadData[] = "payload";
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = sizeof(payloadData);

    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decoder(serializedData, sizeof(serializedData)))
        .Times(1);
    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decode)
        .WillOnce(PopulateImportFormat(myContentProps, payloadData, sizeof(payloadData)));
    EXPECT_CALL(*ramC, GetContentProps).WillRepeatedly(ReturnAraCoreResultValue(dummyContentProps));
    EXPECT_CALL(*ramC, GetPayloadCapacity(myResId)).WillOnce(ReturnAraCoreResultValue((size_t)1));

    auto res = sutKeyStorageProvider.ImportToIOInterface(myIoi,
                                                         serializedData,
                                                         CryptoObjectType::kUndefined,
                                                         false);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kInsufficientCapacity, res.Error());
}

TEST_F(KeyStorageProvider_UT, ImportToIOInterface_Failure_VolContainer_GettingPayloadCapacity)
{
    auto myIoi = dummyIoiHandleVolContainer;
    auto myResId = getResIdForVolContainer(myIoi);
    std::uint8_t serializedData[] = "someMetaDataAndPayload";
    std::uint8_t payloadData[] = "payload";
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = sizeof(payloadData);

    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decoder(serializedData, sizeof(serializedData)))
        .Times(1);
    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decode)
        .WillOnce(PopulateImportFormat(myContentProps, payloadData, sizeof(payloadData)));
    EXPECT_CALL(*ramC, GetContentProps).WillRepeatedly(ReturnAraCoreResultValue(dummyContentProps));
    EXPECT_CALL(*ramC, GetPayloadCapacity(myResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.ImportToIOInterface(myIoi,
                                                         serializedData,
                                                         CryptoObjectType::kUndefined,
                                                         false);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kInvalidArgument, res.Error());
}

TEST_F(KeyStorageProvider_UT, ImportToIOInterface_Failure_VolContainer_TargetIoiNotValid)
{
    auto myIoi = dummyIoiHandleVolContainer;
    auto myResId = getResIdForVolContainer(myIoi);
    std::uint8_t serializedData[] = "someMetaDataAndPayload";
    std::uint8_t payloadData[] = "payload";
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = sizeof(payloadData);

    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decoder(serializedData, sizeof(serializedData)))
        .Times(1);
    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decode)
        .WillOnce(PopulateImportFormat(myContentProps, payloadData, sizeof(payloadData)));
    EXPECT_CALL(*ramC, GetContentProps(myResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.ImportToIOInterface(myIoi,
                                                         serializedData,
                                                         CryptoObjectType::kUndefined,
                                                         false);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, ImportToIOInterface_Failure_ExpcectedTypeNotMatching)
{
    auto myIoi = dummyIoiHandleVolContainer;
    std::uint8_t serializedData[] = "someMetaDataAndPayload";
    std::uint8_t payloadData[] = "payload";
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = sizeof(payloadData);
    myContentProps.mObjectType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decoder(serializedData, sizeof(serializedData)))
        .Times(1);
    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decode)
        .WillOnce(PopulateImportFormat(myContentProps, payloadData, sizeof(payloadData)));

    auto res = sutKeyStorageProvider.ImportToIOInterface(myIoi,
                                                         serializedData,
                                                         CryptoObjectType::kPublicKey,
                                                         false);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kBadObjectType, res.Error());
}

TEST_F(KeyStorageProvider_UT, ImportToIOInterface_Failure_DecodingImportFormat)
{
    auto myIoi = dummyIoiHandleVolContainer;
    std::uint8_t serializedData[] = "someMetaDataAndPayload";
    std::uint8_t payloadData[] = "payload";
    auto myContentProps = dummyContentProps;
    myContentProps.mObjectSize = sizeof(payloadData);

    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decoder(serializedData, sizeof(serializedData)))
        .Times(1);
    EXPECT_CALL(*importfmt::test::p_mockDecoder, Decode).WillOnce(Return(false));

    auto res = sutKeyStorageProvider.ImportToIOInterface(myIoi,
                                                         serializedData,
                                                         CryptoObjectType::kUndefined,
                                                         false);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnexpectedValue, res.Error());
}

Matcher<const importfmt::Format&> MatchesImportFmt(const importfmt::Format& fmt)
{
    return AllOf(Field("contentProps", &importfmt::Format::contentProps, fmt.contentProps),
                 Field("encoding", &importfmt::Format::encoding, fmt.encoding),
                 Field("isExportable", &importfmt::Format::isExportable, fmt.isExportable),
                 Field("isSession", &importfmt::Format::isSession, fmt.isSession),
                 Field("payload", &importfmt::Format::payload, fmt.payload),
                 Field("payloadSize", &importfmt::Format::payloadSize, fmt.payloadSize));
}

TEST_F(KeyStorageProvider_UT, ExportFromIOInterface_Success_KeySlot)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;
    auto myContentProps = dummyContentProps;

    std::uint8_t expectedEncodedData[] = "someEncodedData";

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(Return(myIoiHandle.RuntimeVersion));
    EXPECT_CALL(*ksM, getResourceId(myIoiHandle.Id)).WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(myContentProps));
    EXPECT_CALL(*ramC, GetData(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoMaterialData));
    EXPECT_CALL(*importfmt::encoder::test::p_mockEncoder,
                Encode(MatchesImportFmt(dummyImportFormat), _, _, _))
        .WillOnce(DoAll(SetArrayArgument<1>(expectedEncodedData,
                                            expectedEncodedData + sizeof(expectedEncodedData)),
                        SetArgReferee<3>(sizeof(expectedEncodedData)),
                        Return(true)));

    auto res =
        sutKeyStorageProvider.ExportFromIOInterface(myIoiHandle, Serializable::kFormatDerEncoded);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(sizeof(expectedEncodedData), res.Value().size());
    for (auto i = 0U; i < sizeof(expectedEncodedData); ++i)
    {
        ASSERT_EQ(expectedEncodedData[i], static_cast<std::uint8_t>(res.Value()[i]));
    }
}

TEST_F(KeyStorageProvider_UT, ExportFromIOInterface_Failure_KeySlot_GettingResourceId)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(Return(myIoiHandle.RuntimeVersion));
    EXPECT_CALL(*ksM, getResourceId(myIoiHandle.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kRuntimeFault));

    auto res =
        sutKeyStorageProvider.ExportFromIOInterface(myIoiHandle, Serializable::kFormatDerEncoded);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kInvalidArgument, res.Error());
}

TEST_F(KeyStorageProvider_UT, ExportFromIOInterface_Failure_KeySlot_IoiInvalid)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(Return(myIoiHandle.RuntimeVersion + 1));

    auto res =
        sutKeyStorageProvider.ExportFromIOInterface(myIoiHandle, Serializable::kFormatDerEncoded);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, ExportFromIOInterface_Failure_KeySlot_CouldNotGetIoiVersion)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res =
        sutKeyStorageProvider.ExportFromIOInterface(myIoiHandle, Serializable::kFormatDerEncoded);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, ExportFromIOInterface_Failure_Encode)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;
    auto myContentProps = dummyContentProps;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(Return(myIoiHandle.RuntimeVersion));
    EXPECT_CALL(*ksM, getResourceId(myIoiHandle.Id)).WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(myContentProps));
    EXPECT_CALL(*ramC, GetData(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoMaterialData));
    EXPECT_CALL(*importfmt::encoder::test::p_mockEncoder,
                Encode(MatchesImportFmt(dummyImportFormat), _, _, _))
        .WillOnce(Return(false));

    auto res =
        sutKeyStorageProvider.ExportFromIOInterface(myIoiHandle, Serializable::kFormatDerEncoded);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kRuntimeFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, ExportFromIOInterface_Failure_GettingData)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;
    auto myContentProps = dummyContentProps;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(Return(myIoiHandle.RuntimeVersion));
    EXPECT_CALL(*ksM, getResourceId(myIoiHandle.Id)).WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(myContentProps));
    EXPECT_CALL(*ramC, GetData(dummyResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res =
        sutKeyStorageProvider.ExportFromIOInterface(myIoiHandle, Serializable::kFormatDerEncoded);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, ExportFromIOInterface_Failure_GettingContentProps)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(Return(myIoiHandle.RuntimeVersion));
    EXPECT_CALL(*ksM, getResourceId(myIoiHandle.Id)).WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res =
        sutKeyStorageProvider.ExportFromIOInterface(myIoiHandle, Serializable::kFormatDerEncoded);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, ExportFromIOInterface_Success_VolContainer_NoInstanceHandle)
{
    auto myIoiHandle = dummyIoiHandleVolContainer;
    auto myResId = getResIdForVolContainer(myIoiHandle);
    auto myContentProps = dummyContentProps;

    std::uint8_t expectedEncodedData[] = "someEncodedData";

    EXPECT_CALL(*ramC, GetContentProps(myResId)).WillOnce(ReturnAraCoreResultValue(myContentProps));
    EXPECT_CALL(*ramC, DuplicateElement(myResId, true))
        .WillOnce(ReturnAraCoreResultValue(dummyResId));
    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(myContentProps));
    EXPECT_CALL(*ramC, GetData(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoMaterialData));
    EXPECT_CALL(*importfmt::encoder::test::p_mockEncoder,
                Encode(MatchesImportFmt(dummyImportFormat), _, _, _))
        .WillOnce(DoAll(SetArrayArgument<1>(expectedEncodedData,
                                            expectedEncodedData + sizeof(expectedEncodedData)),
                        SetArgReferee<3>(sizeof(expectedEncodedData)),
                        Return(true)));

    auto res =
        sutKeyStorageProvider.ExportFromIOInterface(myIoiHandle, Serializable::kFormatDerEncoded);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(sizeof(expectedEncodedData), res.Value().size());
    for (auto i = 0U; i < sizeof(expectedEncodedData); ++i)
    {
        ASSERT_EQ(expectedEncodedData[i], static_cast<std::uint8_t>(res.Value()[i]));
    }
    ASSERT_EQ(dummyResId, myIoiHandle.InstanceHandle);
}

TEST_F(KeyStorageProvider_UT,
       ExportFromIOInterface_Failure_VolContainer_NoInstanceHandle_ErrorDuplicatingElement)
{
    auto myIoiHandle = dummyIoiHandleVolContainer;
    auto myResId = getResIdForVolContainer(myIoiHandle);
    auto myContentProps = dummyContentProps;

    EXPECT_CALL(*ramC, GetContentProps(myResId)).WillOnce(ReturnAraCoreResultValue(myContentProps));
    EXPECT_CALL(*ramC, DuplicateElement(myResId, true))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kResourceFault));

    auto res =
        sutKeyStorageProvider.ExportFromIOInterface(myIoiHandle, Serializable::kFormatDerEncoded);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kRuntimeFault, res.Error());
}

TEST_F(KeyStorageProvider_UT, ExportFromIOInterface_Success_VolContainer_WithInstanceHandle)
{
    auto myIoiHandle = dummyIoiHandleVolContainer;
    myIoiHandle.InstanceHandle = dummyResId;
    auto myResId = getResIdForVolContainer(myIoiHandle);
    auto myContentProps = dummyContentProps;
    std::uint8_t expectedEncodedData[] = "someEncodedData";

    EXPECT_CALL(*ramC, GetContentProps(myResId)).WillOnce(ReturnAraCoreResultValue(myContentProps));
    EXPECT_CALL(*ramC, GetContentProps(myIoiHandle.InstanceHandle))
        .WillOnce(ReturnAraCoreResultValue(myContentProps));
    EXPECT_CALL(*ramC, GetData(myIoiHandle.InstanceHandle))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoMaterialData));
    EXPECT_CALL(*importfmt::encoder::test::p_mockEncoder,
                Encode(MatchesImportFmt(dummyImportFormat), _, _, _))
        .WillOnce(DoAll(SetArrayArgument<1>(expectedEncodedData,
                                            expectedEncodedData + sizeof(expectedEncodedData)),
                        SetArgReferee<3>(sizeof(expectedEncodedData)),
                        Return(true)));

    auto res =
        sutKeyStorageProvider.ExportFromIOInterface(myIoiHandle, Serializable::kFormatDerEncoded);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(sizeof(expectedEncodedData), res.Value().size());
    for (auto i = 0U; i < sizeof(expectedEncodedData); ++i)
    {
        ASSERT_EQ(expectedEncodedData[i], static_cast<std::uint8_t>(res.Value()[i]));
    }
}

TEST_F(KeyStorageProvider_UT, ExportCryptoObject_Success)
{
    auto myContentProps = dummyContentProps;
    std::uint8_t expectedEncodedData[] = "someEncodedData";

    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(myContentProps));
    EXPECT_CALL(*ramC, GetData(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoMaterialData));
    EXPECT_CALL(*importfmt::encoder::test::p_mockEncoder,
                Encode(MatchesImportFmt(dummyImportFormat), _, _, _))
        .WillOnce(DoAll(SetArrayArgument<1>(expectedEncodedData,
                                            expectedEncodedData + sizeof(expectedEncodedData)),
                        SetArgReferee<3>(sizeof(expectedEncodedData)),
                        Return(true)));

    auto res =
        sutKeyStorageProvider.ExportCryptoObject(dummyResId, Serializable::kFormatDerEncoded);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(sizeof(expectedEncodedData), res.Value().size());
    for (auto i = 0U; i < sizeof(expectedEncodedData); ++i)
    {
        ASSERT_EQ(expectedEncodedData[i], static_cast<std::uint8_t>(res.Value()[i]));
    }
}

TEST_F(KeyStorageProvider_UT, ExportCryptoObject_Failure_ObjectNotExportable)
{
    auto myContentProps = dummyContentProps;
    myContentProps.mIsExportable = false;

    EXPECT_CALL(*ramC, GetContentProps(dummyResId))
        .WillOnce(ReturnAraCoreResultValue(myContentProps));

    auto res =
        sutKeyStorageProvider.ExportCryptoObject(dummyResId, Serializable::kFormatDerEncoded);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kIncompatibleObject, res.Error());
}

TEST_F(KeyStorageProvider_UT, ExportCryptoObject_Failure_RequestFormatNotSupported)
{
    auto res =
        sutKeyStorageProvider.ExportCryptoObject(dummyResId, Serializable::kFormatPemEncoded);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupportedFormat, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCryptoObject_Success_KeySlot)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;
    myIoiHandle.WriteAccess = true;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(Return(myIoiHandle.RuntimeVersion));
    EXPECT_CALL(*ksM, importToKeySlot(myIoiHandle.Id, dummyResId))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = sutKeyStorageProvider.SaveCryptoObject(myIoiHandle, dummyResId);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(dummyIoiHandleKeySlot.RuntimeVersion + 1, myIoiHandle.RuntimeVersion);
}

TEST_F(KeyStorageProvider_UT, SaveCryptoObject_Failure_KeySlot_ImportToKeySlotFailed)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;
    myIoiHandle.WriteAccess = true;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(Return(myIoiHandle.RuntimeVersion));
    EXPECT_CALL(*ksM, importToKeySlot(myIoiHandle.Id, dummyResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.SaveCryptoObject(myIoiHandle, dummyResId);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCryptoObject_Failure_KeySlot_IoINotWriteable)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(Return(myIoiHandle.RuntimeVersion));

    auto res = sutKeyStorageProvider.SaveCryptoObject(myIoiHandle, dummyResId);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCryptoObject_Failure_KeySlot_IoINotValid)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(Return(myIoiHandle.RuntimeVersion + 1));

    auto res = sutKeyStorageProvider.SaveCryptoObject(myIoiHandle, dummyResId);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kModifiedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCryptoObject_Failure_KeySlot_CouldNotGetIoIVersion)
{
    auto myIoiHandle = dummyIoiHandleKeySlot;

    EXPECT_CALL(*ksM, getRuntimeVersionOfKeySlot(myIoiHandle.Id))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.SaveCryptoObject(myIoiHandle, dummyResId);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

TEST_F(KeyStorageProvider_UT, SaveCryptoObject_Success_VolContainer)
{
    auto myIoiHandle = dummyIoiHandleVolContainer;
    myIoiHandle.WriteAccess = true;
    myIoiHandle.InstanceHandle = dummyResId;
    auto myTargetResId = getResIdForVolContainer(myIoiHandle);
    auto mySourceResId = dummyResId2;

    // Part of IsIOIntefaceValid check for VolContainer
    EXPECT_CALL(*ramC, GetContentProps(myTargetResId)).WillOnce(Return(dummyContentProps));
    EXPECT_CALL(*ramC, CopyElement(myTargetResId, mySourceResId))
        .WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ramC, DecrementRefCount(dummyResId)).WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*ramC, IncrementRefCount(mySourceResId)).WillOnce(ReturnAraCoreResultValue());

    auto res = sutKeyStorageProvider.SaveCryptoObject(myIoiHandle, mySourceResId);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(mySourceResId, myIoiHandle.InstanceHandle);
    ASSERT_EQ(dummyIoiHandleKeySlot.RuntimeVersion + 1, myIoiHandle.RuntimeVersion);
}

TEST_F(KeyStorageProvider_UT, SaveCryptoObject_Failure_VolContainer_ErrorCopingElement)
{
    auto myIoiHandle = dummyIoiHandleVolContainer;
    myIoiHandle.WriteAccess = true;
    myIoiHandle.InstanceHandle = dummyResId;
    auto myTargetResId = getResIdForVolContainer(myIoiHandle);
    auto mySourceResId = dummyResId2;

    // Part of IsIOIntefaceValid check for VolContainer
    EXPECT_CALL(*ramC, GetContentProps(myTargetResId)).WillOnce(Return(dummyContentProps));
    EXPECT_CALL(*ramC, CopyElement(myTargetResId, mySourceResId))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = sutKeyStorageProvider.SaveCryptoObject(myIoiHandle, mySourceResId);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, res.Error());
}

} // namespace test
} // namespace keystore
} // namespace crypto
} // namespace svc
