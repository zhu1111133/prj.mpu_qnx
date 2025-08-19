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
/// @file
/// @brief     Unit test  for KeySlotManager class
/// @author    VRTE security team
/// @copyright 2021
///

#include <utility>

#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "ara/crypto/common/crypto_error_domain.h"

#include "ksp/KeySlotManager.hpp"

#include "MockIDeploymentManager.hpp"
#include "MockIMemoryManager.hpp"
#include "MockIPersistantKeyManager.hpp"
#include "MockIRuntimeKeyContainer.hpp"
#include "StubConfigFactoryEcucfg.hpp"

#include "AraCoreResultHelper.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace test
{
using namespace ara::crypto;
using namespace svc::crypto::test;
using namespace svc::crypto::config::test;
using namespace svc::crypto::ksp::deployment::test;

/// @brief Unit Test of class KeySlotManager
///
/// @defgroup KeySlotManager_Unit_Test KeySlotManager Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: KeySlotManager Unit Test
///      :id: TS_UNIT_KEYSLOTMANAGER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_KEYSLOTMANAGER
///
///      **Test Scope**
///
///      | Verify the behaviour of KeySlotManager. This tests all elements and methods of the class.
///
///      **Test Design**
///
///      Google test with interfaces for class KeySlotManager.
///
/// @endverbatim

MATCHER_P(MatchContainerProps, expectedValue, "")
{
    return ((arg.DeploymentType == expectedValue.DeploymentType) &&
            (arg.Format == expectedValue.Format) &&
            (arg.TargetProvider == expectedValue.TargetProvider));
}

class KeySlotManager_UT : public ::testing::Test
{
protected:
    std::shared_ptr<MockIDeploymentManager> depM;
    std::shared_ptr<MockIRuntimeKeyContainer> runC;
    std::shared_ptr<MockIPersistantKeyManager> perM;
    MockIKeyManagerConfig& keyC;
    KeySlotManager ksm;

public:
    KeySlotManager_UT():
        depM(new MockIDeploymentManager),
        runC(new MockIRuntimeKeyContainer),
        perM(new MockIPersistantKeyManager),
        keyC(static_cast<MockIKeyManagerConfig&>(svc::crypto::config::GetInstance())),
        ksm(depM, runC)
    {
        dummyKeySlotPrototypeProps1.mAlgId = 1;
        dummyKeySlotPrototypeProps1.mSlotCapacity = 10;
        dummyKeySlotPrototypeProps1.mObjectType = CryptoObjectType::kSymmetricKey;
        dummyKeySlotPrototypeProps1.mAllowContentTypeChange = true;
        dummyKeySlotPrototypeProps1.mMaxUpdateAllowed = 10;
        dummyKeySlotPrototypeProps1.mExportAllowed = true;
        dummyKeySlotPrototypeProps1.mContentAllowedUsage = 0xFFFFFFFF; // Allow everything

        dummyContentProps1.mIsSession = false;
        dummyContentProps1.mIsExportable = false;
        dummyContentProps1.mAlgId = 1;
        dummyContentProps1.mObjectSize = 10;
        dummyContentProps1.mObjectType = CryptoObjectType::kSymmetricKey;
        dummyContentProps1.mContentAllowedUsage = 1;
        dummyContentProps1.PayLoadSize = 10;
    };

    ~KeySlotManager_UT()
    {
        // Destroy (and re-create) static MockObject to force verification
        svc::crypto::config::resetInstance();
    }

    const ara::core::InstanceSpecifier dummyKeySlot1Ispec{"dummyKeySlot1"};
    const ara::core::InstanceSpecifier dummyKeySlot2Ispec{"dummyKeySlot2"};
    const ksp::KeySlotId dummyKeySlotId1 = 1;
    const ksp::KeySlotId dummyKeySlotId2 = 2;
    const ResourceId dummyResId1 = 3;
    const ResourceId dummyResId2 = 4;
    const std::uint32_t dummyKeySlotUpdateCounterStart = 1;
    const CryptoObjectUid a{{0, 0}, 0};
    // See Ctor for values -> CryptoMaterialContentPropertiesType is a derived struct thus
    // brace-close init list is not possible (for < C++17)
    IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps1{};
    keys::KeySlotPrototypeProps dummyKeySlotPrototypeProps1{};
    IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps2{};
    ara::crypto::CryptoObjectType expectedType;

    // Within these methods we use RetiresOnSaturation to not influence any EXPECT_CALL expecations
    // made outside of this functions
    void PopulateDummyKeySlot1()
    {
        EXPECT_CALL(keyC, getKeySlotId)
            .WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1))
            .RetiresOnSaturation();
        EXPECT_CALL(*runC,
                    AllocateElement(MatchContainerProps(dummyContentProps1.ContainerProps),
                                    dummyContentProps1.PayLoadSize))
            .WillOnce(ReturnAraCoreResultValue(dummyResId1))
            .RetiresOnSaturation();
        EXPECT_CALL(*runC, SetKeyObjectData(dummyResId1, dummyContentProps1, _, _))
            .WillOnce(Return(ara::core::Result<void>::FromValue()))
            .RetiresOnSaturation();
        EXPECT_CALL(*perM, GetCryptoMaterial(dummyKeySlotId1, _, _))
            .WillOnce(ReturnAraCoreResultValue())
            .RetiresOnSaturation();
        EXPECT_CALL(*runC, MarkElementReadOnly(dummyResId1))
            .WillOnce(ReturnAraCoreResultValue())
            .RetiresOnSaturation();
        EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager)
            .WillOnce(ReturnAraCoreResultValue(perM))
            .RetiresOnSaturation();
        EXPECT_CALL(*perM, IsKeySlotEmpty)
            .WillOnce(ReturnAraCoreResultValue(false))
            .RetiresOnSaturation();
        EXPECT_CALL(*perM, GetContentProps(dummyKeySlotId1))
            .WillOnce(ReturnAraCoreResultValue(dummyContentProps1))
            .RetiresOnSaturation();
        EXPECT_CALL(*perM, GetUpdateCounter(dummyKeySlotId1))
            .WillOnce(ReturnAraCoreResultValue(dummyKeySlotUpdateCounterStart))
            .RetiresOnSaturation();

        auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
        ASSERT_TRUE(loadedKeyId.HasValue());
        EXPECT_EQ(loadedKeyId.Value(), dummyKeySlotId1);

        auto resId = ksm.getResourceId(dummyKeySlotId1);
        ASSERT_TRUE(resId.HasValue());
        EXPECT_EQ(resId.Value(), dummyResId1);
    }

    void AttemptImport(const keys::KeySlotPrototypeProps& protoProps,
                       const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                       ara::core::Result<void> expectedResult)
    {
        ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());
        auto getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
        ASSERT_TRUE(getVersionResult.HasValue());
        auto version = getVersionResult.Value();

        auto openRes = ksm.openKeySlot(dummyKeySlotId1, true);
        ASSERT_TRUE(openRes.HasValue());

        EXPECT_CALL(keyC, getPrototypeProps(dummyKeySlotId1))
            .WillOnce(ReturnAraCoreResultValue(protoProps))
            .RetiresOnSaturation();
        EXPECT_CALL(*runC, GetContentProps(dummyResId2))
            .WillOnce(ReturnAraCoreResultValue(contentProps))
            .RetiresOnSaturation();
        EXPECT_CALL(*depM,
                    CheckCryptoDeploymentCompatibility(
                        An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                        An<svc::crypto::ksp::KeySlotId>()))
            .WillOnce(ReturnAraCoreResultValue(true))
            .RetiresOnSaturation();

        std::uint8_t myData = 1;
        ksp::IKeyStorageProvider::CryptoMaterialDataType myDataSpan(&myData, sizeof(myData));
        if (expectedResult.HasValue())
        {
            EXPECT_CALL(*perM,
                        ImportKey(dummyKeySlotId1, _, _, _, dummyKeySlotUpdateCounterStart + 1))
                .WillOnce(ReturnAraCoreResultValue())
                .RetiresOnSaturation();

            EXPECT_CALL(*runC, DecrementRefCount(dummyResId1)).RetiresOnSaturation();
            EXPECT_CALL(*runC, IncrementRefCount(dummyResId2)).RetiresOnSaturation();
        }

        auto res = ksm.importToKeySlot(dummyKeySlotId1, dummyResId2);

        getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
        ASSERT_TRUE(getVersionResult.HasValue());

        if (expectedResult.HasValue())
        {
            ASSERT_TRUE(res.HasValue());

            auto resId = ksm.getResourceId(dummyKeySlotId1);
            ASSERT_TRUE(resId.HasValue());
            EXPECT_EQ(resId.Value(), dummyResId2);

            ASSERT_EQ(version + 1, getVersionResult.Value());
        }
        else
        {
            ASSERT_FALSE(res.HasValue());
            ASSERT_EQ(res.Error(), expectedResult.Error());

            ASSERT_EQ(version, getVersionResult.Value());
        }
    }
};

TEST_F(KeySlotManager_UT, loadKeySlot_ByISpec_Success)
{
    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());
}

TEST_F(KeySlotManager_UT, loadKeySlot_ByISpec_Failure_NotInConfig)
{
    ara::core::InstanceSpecifier nonExistingISpec("nonExisting");
    EXPECT_CALL(keyC, getKeySlotId)
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto res = ksm.loadKeySlot(nonExistingISpec, 0);

    ASSERT_FALSE(res.HasValue());
    EXPECT_EQ(res.Error(), CryptoErrc::kUnreservedResource);
}

TEST_F(KeySlotManager_UT, loadKeySlot_ByISpec_GetPersistentKeyManager_Failed)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));

    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnreservedResource));

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_FALSE(loadedKeyId.HasValue());
    EXPECT_EQ(loadedKeyId.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(KeySlotManager_UT, loadKeySlot_ByISpec_Success_Empty)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));
    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*perM, IsKeySlotEmpty).WillOnce(ReturnAraCoreResultValue(true));

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());
    EXPECT_EQ(loadedKeyId.Value(), dummyKeySlotId1);

    auto resId = ksm.getResourceId(dummyKeySlotId1);
    ASSERT_TRUE(resId.HasValue());
    EXPECT_EQ(resId.Value(), 0);
}

// api::utils::getFileName: Naming
TEST_F(KeySlotManager_UT, loadKeySlot_ByISpec_Failure_CouldNotMarkReadOnly)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));
    EXPECT_CALL(*perM, IsKeySlotEmpty).WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*runC,
                AllocateElement(MatchContainerProps(dummyContentProps1.ContainerProps),
                                dummyContentProps1.PayLoadSize))
        .WillOnce(ReturnAraCoreResultValue(dummyResId1));
    EXPECT_CALL(*perM, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));
    EXPECT_CALL(*runC, SetKeyObjectData(dummyResId1, dummyContentProps1, _, _))
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .RetiresOnSaturation();
    EXPECT_CALL(*perM, GetCryptoMaterial(dummyKeySlotId1, _, _))
        .WillOnce(ReturnAraCoreResultValue())
        .RetiresOnSaturation();
    EXPECT_CALL(*runC, MarkElementReadOnly(dummyResId1))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));
    EXPECT_CALL(*runC, DecrementRefCount(dummyResId1)).WillOnce(ReturnAraCoreResultValue());

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());

    auto resId = ksm.getResourceId(dummyKeySlotId1);
    ASSERT_TRUE(resId.HasValue());
    EXPECT_EQ(resId.Value(), 0);
}

TEST_F(KeySlotManager_UT, loadKeySlot_ByISpec_Failure_CouldNotPopulateFromKeySlot)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));
    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*perM, IsKeySlotEmpty).WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*perM, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));
    EXPECT_CALL(*runC,
                AllocateElement(MatchContainerProps(dummyContentProps1.ContainerProps),
                                dummyContentProps1.PayLoadSize))
        .WillOnce(ReturnAraCoreResultValue(dummyResId1));
    EXPECT_CALL(*runC, SetKeyObjectData(dummyResId1, dummyContentProps1, _, _))
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .RetiresOnSaturation();
    EXPECT_CALL(*perM, GetCryptoMaterial(dummyKeySlotId1, _, _))
        .WillOnce(ReturnAraCoreResultValue())
        .RetiresOnSaturation();
    EXPECT_CALL(*runC, DecrementRefCount(dummyResId1)).WillOnce(ReturnAraCoreResultValue());

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());

    auto resId = ksm.getResourceId(dummyKeySlotId1);
    ASSERT_TRUE(resId.HasValue());
    EXPECT_EQ(resId.Value(), 0);
}

TEST_F(KeySlotManager_UT, loadKeySlot_ByISpec_Failure_CouldNotGetCryptoMaterial)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));
    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*perM, IsKeySlotEmpty).WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*perM, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));
    EXPECT_CALL(*runC,
                AllocateElement(MatchContainerProps(dummyContentProps1.ContainerProps),
                                dummyContentProps1.PayLoadSize))
        .WillOnce(ReturnAraCoreResultValue(dummyResId1));
    EXPECT_CALL(*perM, GetCryptoMaterial(dummyKeySlotId1, _, _))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault))
        .RetiresOnSaturation();
    EXPECT_CALL(*runC, DecrementRefCount(dummyResId1)).WillOnce(ReturnAraCoreResultValue());

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());

    auto resId = ksm.getResourceId(dummyKeySlotId1);
    ASSERT_TRUE(resId.HasValue());
    EXPECT_EQ(resId.Value(), 0);
}

TEST_F(KeySlotManager_UT, loadKeySlot_ByISpec_Failure_CouldNotSetKeyObjectData)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));
    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*perM, IsKeySlotEmpty).WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*perM, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));
    EXPECT_CALL(*runC,
                AllocateElement(MatchContainerProps(dummyContentProps1.ContainerProps),
                                dummyContentProps1.PayLoadSize))
        .WillOnce(ReturnAraCoreResultValue(dummyResId1));
    EXPECT_CALL(*runC, SetKeyObjectData(dummyResId1, dummyContentProps1, _, _))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault))
        .RetiresOnSaturation();

    EXPECT_CALL(*runC, DecrementRefCount(dummyResId1)).WillOnce(ReturnAraCoreResultValue());

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());

    auto resId = ksm.getResourceId(dummyKeySlotId1);
    ASSERT_TRUE(resId.HasValue());
    EXPECT_EQ(resId.Value(), 0);
}

TEST_F(KeySlotManager_UT, loadKeySlot_ByISpec_Failure_CouldNotAllocateElement)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));
    EXPECT_CALL(*perM, IsKeySlotEmpty).WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*perM, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));
    EXPECT_CALL(*runC,
                AllocateElement(MatchContainerProps(dummyContentProps1.ContainerProps),
                                dummyContentProps1.PayLoadSize))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kInsufficientResource));

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());

    auto resId = ksm.getResourceId(dummyKeySlotId1);
    ASSERT_TRUE(resId.HasValue());
    EXPECT_EQ(resId.Value(), 0);
}

TEST_F(KeySlotManager_UT, loadKeySlot_ByISpec_Failure_CouldNotGetContentProps)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));
    EXPECT_CALL(*perM, IsKeySlotEmpty).WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*perM, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());

    auto resId = ksm.getResourceId(dummyKeySlotId1);
    ASSERT_TRUE(resId.HasValue());
    EXPECT_EQ(resId.Value(), 0);
}

TEST_F(KeySlotManager_UT, loadKeySlot_ByISpec_Failure_CloudNotGetKeySlotEmpty)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));
    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*perM, IsKeySlotEmpty)
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());

    auto resId = ksm.getResourceId(dummyKeySlotId1);
    ASSERT_TRUE(resId.HasValue());
    EXPECT_EQ(resId.Value(), 0);
}

TEST_F(KeySlotManager_UT, RefCounting_Via_IncAndDec)
{
    MockFunction<void(void)> checkSequence;
    {
        InSequence seq;

        EXPECT_CALL(checkSequence, Call());
        EXPECT_CALL(*runC, DecrementRefCount(dummyResId1)).WillOnce(ReturnAraCoreResultValue());
    }

    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    ksm.incrementRefCount(dummyKeySlotId1);
    ksm.decrementRefCount(dummyKeySlotId1);
    checkSequence.Call();
    ksm.decrementRefCount(dummyKeySlotId1);
}

TEST_F(KeySlotManager_UT, RefCounting_Via_OpenClose)
{
    MockFunction<void(void)> checkSequence;
    {
        InSequence seq;

        EXPECT_CALL(checkSequence, Call());
        EXPECT_CALL(*runC, DecrementRefCount(dummyResId1)).WillOnce(ReturnAraCoreResultValue());
    }

    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    ksm.openKeySlot(dummyKeySlotId1, false);
    ksm.closeKeySlot(dummyKeySlotId1, false);
    checkSequence.Call();
    ksm.closeKeySlot(dummyKeySlotId1, false);
}

TEST_F(KeySlotManager_UT, RefCounting_Via_LoadKeySlot)
{
    MockFunction<void(void)> checkSequence;
    {
        InSequence seq;

        EXPECT_CALL(checkSequence, Call());
        EXPECT_CALL(*runC, DecrementRefCount(dummyResId1)).WillOnce(ReturnAraCoreResultValue());
    }

    EXPECT_CALL(*perM, IsKeySlotEmpty(dummyKeySlotId1)).WillOnce(ReturnAraCoreResultValue());

    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    ksm.loadKeySlot(dummyKeySlotId1);
    ksm.closeKeySlot(dummyKeySlotId1, false);
    checkSequence.Call();
    ksm.closeKeySlot(dummyKeySlotId1, false);
}

TEST_F(KeySlotManager_UT, IncrementRefCount_Failure_NotInTable)
{
    ksm.incrementRefCount(dummyKeySlotId1);
}

TEST_F(KeySlotManager_UT, DecrementRefCount_Failure_NotInTable)
{
    ksm.decrementRefCount(dummyKeySlotId1);
}

TEST_F(KeySlotManager_UT, OpenKeySlot_CloseKeySlot_CorrectBusyStates)
{
    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    auto res = ksm.openKeySlot(dummyKeySlotId1, true);
    ASSERT_TRUE(res.HasValue());

    res = ksm.openKeySlot(dummyKeySlotId1, true);
    ASSERT_FALSE(res.HasValue());

    res = ksm.openKeySlot(dummyKeySlotId1, false);
    ASSERT_TRUE(res.HasValue());

    ksm.closeKeySlot(dummyKeySlotId1, true);
    ksm.closeKeySlot(dummyKeySlotId1, false);

    res = ksm.openKeySlot(dummyKeySlotId1, true);
    ASSERT_TRUE(res.HasValue());

    ksm.closeKeySlot(dummyKeySlotId1, true);
}

TEST_F(KeySlotManager_UT, OpenKeySlot_Failure_NotInTable)
{
    auto res = ksm.openKeySlot(dummyKeySlotId1, false);
    ASSERT_FALSE(res.HasValue());
}

TEST_F(KeySlotManager_UT, CloseKeySlot_Failure_NotInTable)
{
    ksm.closeKeySlot(dummyKeySlotId1, false);
}

TEST_F(KeySlotManager_UT, GetResourceId_Failure_NotInTable)
{
    auto res = ksm.getResourceId(dummyKeySlotId1);
    ASSERT_FALSE(res.HasValue());
    EXPECT_EQ(res.Error(), CryptoErrc::kUnreservedResource);
}

TEST_F(KeySlotManager_UT, Clear_Success)
{
    EXPECT_CALL(*perM, Clear(dummyKeySlotId1)).WillOnce(ReturnAraCoreResultValue());
    EXPECT_CALL(*runC, DecrementRefCount(dummyResId1));

    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());
    auto getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
    ASSERT_TRUE(getVersionResult.HasValue());
    auto version = getVersionResult.Value();

    auto clearResult = ksm.Clear(dummyKeySlotId1);
    ASSERT_TRUE(clearResult.HasValue());
    getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
    ASSERT_TRUE(getVersionResult.HasValue());
    ASSERT_EQ(version + 1, getVersionResult.Value());
}

TEST_F(KeySlotManager_UT, Clear_Failure_ErrorByConfig)
{
    EXPECT_CALL(*perM, Clear(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kRuntimeFault));

    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());
    auto getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
    ASSERT_TRUE(getVersionResult.HasValue());
    auto version = getVersionResult.Value();

    auto clearResult = ksm.Clear(dummyKeySlotId1);
    ASSERT_FALSE(clearResult.HasValue());
    getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
    ASSERT_TRUE(getVersionResult.HasValue());
    ASSERT_EQ(version, getVersionResult.Value());
}

TEST_F(KeySlotManager_UT, Clear_Failure_KeySlotBusy)
{
    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());
    auto getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
    ASSERT_TRUE(getVersionResult.HasValue());
    auto version = getVersionResult.Value();

    auto makeKeySlotBusy = ksm.openKeySlot(dummyKeySlotId1, true);
    ASSERT_TRUE(makeKeySlotBusy.HasValue());

    auto clearResult = ksm.Clear(dummyKeySlotId1);
    ASSERT_FALSE(clearResult.HasValue());
    getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
    ASSERT_TRUE(getVersionResult.HasValue());
    ASSERT_EQ(version, getVersionResult.Value());
}

TEST_F(KeySlotManager_UT, Clear_Failure_NotInTable)
{
    auto res = ksm.Clear(dummyKeySlotId1);
    ASSERT_FALSE(res.HasValue());
}

TEST_F(KeySlotManager_UT, loadKey_Success_alreadyCached)
{
    EXPECT_CALL(*perM, IsKeySlotEmpty).WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*runC, GetContentProps(dummyResId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));
    EXPECT_CALL(*runC, IncrementRefCount(dummyResId1));

    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());
    auto res = ksm.loadKey(dummyKeySlotId1, expectedType);
    ASSERT_TRUE(res.HasValue());
    EXPECT_EQ(res.Value(), dummyResId1);
}

TEST_F(KeySlotManager_UT, loadKey_Success_notCached)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));

    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager).WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*perM, IsKeySlotEmpty)
        .WillOnce(ReturnAraCoreResultValue(true))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(*perM, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));
    EXPECT_CALL(*runC,
                AllocateElement(MatchContainerProps(dummyContentProps1.ContainerProps),
                                dummyContentProps1.PayLoadSize))
        .WillOnce(ReturnAraCoreResultValue(dummyResId1));
    EXPECT_CALL(*runC, SetKeyObjectData(dummyResId1, dummyContentProps1, _, _))
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .RetiresOnSaturation();
    EXPECT_CALL(*perM, GetCryptoMaterial(dummyKeySlotId1, _, _))
        .WillOnce(ReturnAraCoreResultValue())
        .RetiresOnSaturation();
    EXPECT_CALL(*runC, MarkElementReadOnly(dummyResId1)).WillOnce(ReturnAraCoreResultValue());

    EXPECT_CALL(*perM, GetUpdateCounter)
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotUpdateCounterStart));

    EXPECT_CALL(*runC, IncrementRefCount(dummyResId1));

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());
    EXPECT_EQ(loadedKeyId.Value(), dummyKeySlotId1);

    auto res = ksm.loadKey(dummyKeySlotId1, expectedType);
    ASSERT_TRUE(res.HasValue());
    EXPECT_EQ(res.Value(), dummyResId1);
}

TEST_F(KeySlotManager_UT, loadKey_Failure_alreadyCached_different_type)
{
    EXPECT_CALL(*perM, IsKeySlotEmpty).WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*runC, GetContentProps(dummyResId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());
    auto res = ksm.loadKey(dummyKeySlotId1, CryptoObjectType::kPrivateKey);
    ASSERT_FALSE(res.HasValue());
    EXPECT_EQ(res.Error(), CryptoErrc::kIncompatibleObject) << res.Error().Message();
}

TEST_F(KeySlotManager_UT, loadKey_Failure_notCached_Different_Type)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));

    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager).WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*perM, IsKeySlotEmpty)
        .WillOnce(ReturnAraCoreResultValue(true))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(*perM, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());
    EXPECT_EQ(loadedKeyId.Value(), dummyKeySlotId1);

    auto res = ksm.loadKey(dummyKeySlotId1, CryptoObjectType::kPrivateKey);
    ASSERT_FALSE(res.HasValue());
    EXPECT_EQ(res.Error(), CryptoErrc::kIncompatibleObject) << res.Error().Message();
}

TEST_F(KeySlotManager_UT, loadKey_alreadyCached_contentProps_Failure)
{
    EXPECT_CALL(*perM, IsKeySlotEmpty).WillOnce(ReturnAraCoreResultValue(false));
    EXPECT_CALL(*runC, GetContentProps(dummyResId1))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kRuntimeFault));

    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());
    auto res = ksm.loadKey(dummyKeySlotId1, expectedType);
    ASSERT_FALSE(res.HasValue());
    EXPECT_EQ(res.Error(), CryptoErrc::kRuntimeFault) << res.Error().Message();
}

TEST_F(KeySlotManager_UT, loadKey_notCached_ContentProps_Failure)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));

    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager).WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*perM, IsKeySlotEmpty)
        .WillOnce(ReturnAraCoreResultValue(true))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(*perM, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kRuntimeFault));

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());
    EXPECT_EQ(loadedKeyId.Value(), dummyKeySlotId1);

    auto res = ksm.loadKey(dummyKeySlotId1, expectedType);
    ASSERT_FALSE(res.HasValue());
    EXPECT_EQ(res.Error(), CryptoErrc::kRuntimeFault) << res.Error().Message();
}

TEST_F(KeySlotManager_UT, loadKey_Failure_errorDuringLoadToRam)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));

    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager).WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*perM, IsKeySlotEmpty)
        .WillOnce(ReturnAraCoreResultValue(true))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(*perM, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kEmptyContainer));

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());
    EXPECT_EQ(loadedKeyId.Value(), dummyKeySlotId1);

    auto res = ksm.loadKey(dummyKeySlotId1, expectedType);
    ASSERT_FALSE(res.HasValue());
}

TEST_F(KeySlotManager_UT, loadKey_Failure_empty)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));
    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager).WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*perM, IsKeySlotEmpty)
        .WillOnce(ReturnAraCoreResultValue(true))
        .WillOnce(ReturnAraCoreResultValue(true));

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());
    EXPECT_EQ(loadedKeyId.Value(), dummyKeySlotId1);

    auto res = ksm.loadKey(dummyKeySlotId1, expectedType);
    ASSERT_FALSE(res.HasValue());
    EXPECT_EQ(res.Error(), CryptoErrc::kEmptyContainer);
}

TEST_F(KeySlotManager_UT, loadKey_Failure_couldNotGetEmptyStatus)
{
    EXPECT_CALL(keyC, getKeySlotId).WillOnce(ReturnAraCoreResultValue(dummyKeySlotId1));
    EXPECT_CALL(*depM, GetPersistentKeyDeploymentManager).WillOnce(ReturnAraCoreResultValue(perM));
    EXPECT_CALL(*perM, IsKeySlotEmpty)
        .WillOnce(ReturnAraCoreResultValue(true))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kRuntimeFault));

    auto loadedKeyId = ksm.loadKeySlot(dummyKeySlot1Ispec, 0);
    ASSERT_TRUE(loadedKeyId.HasValue());
    EXPECT_EQ(loadedKeyId.Value(), dummyKeySlotId1);

    auto res = ksm.loadKey(dummyKeySlotId1, expectedType);
    ASSERT_FALSE(res.HasValue());
    EXPECT_EQ(res.Error(), CryptoErrc::kRuntimeFault);
}

TEST_F(KeySlotManager_UT, loadKey_Failure_notInTable)
{
    auto res = ksm.loadKey(dummyKeySlotId1, expectedType);
    ASSERT_FALSE(res.HasValue());
    EXPECT_EQ(res.Error(), CryptoErrc::kUnreservedResource);
}

TEST_F(KeySlotManager_UT, importToKeySlot_Success)
{
    auto myProtoProps = dummyKeySlotPrototypeProps1;
    auto myContentProps = dummyContentProps1;

    ASSERT_NO_FATAL_FAILURE(
        AttemptImport(myProtoProps, myContentProps, ara::core::Result<void>::FromValue()));
}

TEST_F(KeySlotManager_UT, importToKeySlot_Failure_insufficientCapacity)
{
    auto myProtoProps = dummyKeySlotPrototypeProps1;
    myProtoProps.mSlotCapacity = 1;
    auto myContentProps = dummyContentProps1;

    ASSERT_NO_FATAL_FAILURE(
        AttemptImport(myProtoProps,
                      myContentProps,
                      ara::core::Result<void>::FromError(CryptoErrc::kInsufficientCapacity)));
}

TEST_F(KeySlotManager_UT, importToKeySlot_Failure_updateCounterExceeded)
{
    auto myProtoProps = dummyKeySlotPrototypeProps1;
    myProtoProps.mMaxUpdateAllowed = 1;
    auto myContentProps = dummyContentProps1;

    ASSERT_NO_FATAL_FAILURE(
        AttemptImport(myProtoProps,
                      myContentProps,
                      ara::core::Result<void>::FromError(CryptoErrc::kContentRestrictions)));
}

TEST_F(KeySlotManager_UT, importToKeySlot_Failure_objectIsSession)
{
    auto myProtoProps = dummyKeySlotPrototypeProps1;
    auto myContentProps = dummyContentProps1;
    myContentProps.mIsSession = true;

    ASSERT_NO_FATAL_FAILURE(
        AttemptImport(myProtoProps,
                      myContentProps,
                      ara::core::Result<void>::FromError(CryptoErrc::kIncompatibleObject)));
}

TEST_F(KeySlotManager_UT, importToKeySlot_Success_KeySlotDoesNotAllowExport)
{
    auto myProtoProps = dummyKeySlotPrototypeProps1;
    auto myContentProps = dummyContentProps1;
    myContentProps.mIsExportable = true;
    myProtoProps.mExportAllowed = false;

    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    auto getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
    ASSERT_TRUE(getVersionResult.HasValue());
    auto version = getVersionResult.Value();

    auto openRes = ksm.openKeySlot(dummyKeySlotId1, true);
    ASSERT_TRUE(openRes.HasValue());

    EXPECT_CALL(keyC, getPrototypeProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(myProtoProps))
        .RetiresOnSaturation();

    EXPECT_CALL(*runC, GetContentProps(dummyResId2))
        .WillOnce(ReturnAraCoreResultValue(myContentProps));

    EXPECT_CALL(*depM,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<svc::crypto::ksp::KeySlotId>()))
        .WillOnce(ReturnAraCoreResultValue(true))
        .RetiresOnSaturation();

    std::uint8_t myData = 1;
    ksp::IKeyStorageProvider::CryptoMaterialDataType myDataSpan(&myData, sizeof(myData));
    EXPECT_CALL(*perM, ImportKey(dummyKeySlotId1, _, _, _, dummyKeySlotUpdateCounterStart + 1))
        .WillOnce(ReturnAraCoreResultValue())
        .RetiresOnSaturation();

    EXPECT_CALL(*runC, DecrementRefCount(dummyResId1));
    EXPECT_CALL(*runC, IncrementRefCount(dummyResId2));

    auto res = ksm.importToKeySlot(dummyKeySlotId1, dummyResId2);

    getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
    ASSERT_TRUE(getVersionResult.HasValue());
    ASSERT_TRUE(res.HasValue());

    auto resId = ksm.getResourceId(dummyKeySlotId1);
    ASSERT_TRUE(resId.HasValue());
    EXPECT_EQ(resId.Value(), dummyResId2);

    ASSERT_EQ(version + 1, getVersionResult.Value());
}

TEST_F(KeySlotManager_UT, importToKeySlot_Failure_noContentChangeAlgIdNotMatching)
{
    auto myProtoProps = dummyKeySlotPrototypeProps1;
    myProtoProps.mAllowContentTypeChange = false;
    auto myContentProps = dummyContentProps1;
    myContentProps.mAlgId = 2;

    ASSERT_NO_FATAL_FAILURE(
        AttemptImport(myProtoProps, myContentProps, ara::core::Result<void>::FromValue()));
}

TEST_F(KeySlotManager_UT, importToKeySlot_Failure_noContentChange_TypeNotMatching)
{
    auto myProtoProps = dummyKeySlotPrototypeProps1;
    myProtoProps.mAllowContentTypeChange = false;
    auto myContentProps = dummyContentProps1;
    myContentProps.mObjectType = CryptoObjectType::kPrivateKey;

    ASSERT_NO_FATAL_FAILURE(
        AttemptImport(myProtoProps,
                      myContentProps,
                      ara::core::Result<void>::FromError(CryptoErrc::kContentRestrictions)));
}

TEST_F(KeySlotManager_UT, importToKeySlot_Success_noContentChange_FlagsNotAllowed)
{
    auto myProtoProps = dummyKeySlotPrototypeProps1;
    myProtoProps.mAllowContentTypeChange = false;
    myProtoProps.mContentAllowedUsage = 0x0; // Allow nothing
    auto myContentProps = dummyContentProps1;

    ASSERT_NO_FATAL_FAILURE(
        AttemptImport(myProtoProps, myContentProps, ara::core::Result<void>::FromValue()));
}

TEST_F(KeySlotManager_UT, importToKeySlot_Failure_notInTable)
{
    auto res = ksm.importToKeySlot(dummyKeySlotId1, dummyResId2);
    ASSERT_FALSE(res.HasValue());
}

TEST_F(KeySlotManager_UT, importToKeySlot_Failure_notOpenedWriteable)
{
    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    auto res = ksm.importToKeySlot(dummyKeySlotId1, dummyResId2);
    ASSERT_FALSE(res.HasValue());
}

TEST_F(KeySlotManager_UT, importToKeySlot_Failure_errorGettingContentProps)
{
    auto myProtoProps = keys::KeySlotPrototypeProps();
    EXPECT_CALL(keyC, getPrototypeProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(myProtoProps));

    EXPECT_CALL(*runC, GetContentProps(dummyResId2))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    auto openRes = ksm.openKeySlot(dummyKeySlotId1, true);
    ASSERT_TRUE(openRes.HasValue());

    auto res = ksm.importToKeySlot(dummyKeySlotId1, dummyResId2);
    ASSERT_FALSE(res.HasValue());
}

TEST_F(KeySlotManager_UT, importToKeySlot_Failure_errorGettingProtoProps)
{
    EXPECT_CALL(keyC, getPrototypeProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnreservedResource));

    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    auto openRes = ksm.openKeySlot(dummyKeySlotId1, true);
    ASSERT_TRUE(openRes.HasValue());

    auto res = ksm.importToKeySlot(dummyKeySlotId1, dummyResId2);
    ASSERT_FALSE(res.HasValue());
}

TEST_F(KeySlotManager_UT, importToKeySlot_Failure_errorUpdatingKeyslot)
{
    auto myProtoProps = dummyKeySlotPrototypeProps1;
    auto myContentProps = dummyContentProps1;

    EXPECT_CALL(*perM, ImportKey(dummyKeySlotId1, _, _, _, dummyKeySlotUpdateCounterStart + 1))
        .WillOnce(ReturnAraCoreResultError(CryptoErrc::kUnsupported))
        .RetiresOnSaturation();

    ASSERT_NO_FATAL_FAILURE(
        AttemptImport(myProtoProps,
                      myContentProps,
                      ara::core::Result<void>::FromError(CryptoErrc::kUnsupported)));
}

TEST_F(KeySlotManager_UT, getRuntimeVersion_Failure_NotInTable)
{
    auto res = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
    ASSERT_FALSE(res.HasValue());
}

TEST_F(KeySlotManager_UT, copyToKeySlot_Success)
{
    // Initial test conditions
    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    auto openRes = ksm.openKeySlot(dummyKeySlotId1, true);
    ASSERT_TRUE(openRes.HasValue());

    auto getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
    ASSERT_TRUE(getVersionResult.HasValue());
    auto version = getVersionResult.Value();

    // start of the test case
    EXPECT_CALL(keyC, getPrototypeProps(dummyKeySlotId1))
        .Times(1)
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotPrototypeProps1))
        .RetiresOnSaturation();

    EXPECT_CALL(*runC, GetContentProps(dummyResId2))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1))
        .RetiresOnSaturation();

    EXPECT_CALL(*depM,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<svc::crypto::ksp::KeySlotId>()))
        .WillOnce(ReturnAraCoreResultValue(true))
        .RetiresOnSaturation();

    EXPECT_CALL(*perM, CopyToKeySlot(dummyKeySlotId1, _, _, _, dummyKeySlotUpdateCounterStart + 1))
        .WillOnce(ReturnAraCoreResultValue());

    EXPECT_CALL(*runC, DecrementRefCount(dummyResId1)).RetiresOnSaturation();
    EXPECT_CALL(*runC, IncrementRefCount(dummyResId2)).RetiresOnSaturation();

    auto res = ksm.copyToKeySlot(dummyKeySlotId1, dummyResId2);
    ASSERT_TRUE(res.HasValue());

    getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
    ASSERT_TRUE(getVersionResult.HasValue());

    auto resId = ksm.getResourceId(dummyKeySlotId1);
    ASSERT_TRUE(resId.HasValue());
    EXPECT_EQ(resId.Value(), dummyResId2);

    ASSERT_EQ(version + 1, getVersionResult.Value());
}

TEST_F(KeySlotManager_UT, copyToKeySlot_IncompatibleDeployment)
{
    // Initial test conditions
    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    auto openRes = ksm.openKeySlot(dummyKeySlotId1, true);
    ASSERT_TRUE(openRes.HasValue());

    // start of the test case
    EXPECT_CALL(keyC, getPrototypeProps(dummyKeySlotId1))
        .Times(1)
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotPrototypeProps1))
        .RetiresOnSaturation();

    EXPECT_CALL(*runC, GetContentProps(dummyResId2))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1))
        .RetiresOnSaturation();

    EXPECT_CALL(*depM,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<svc::crypto::ksp::KeySlotId>()))
        .WillOnce(ReturnAraCoreResultValue(false))
        .RetiresOnSaturation();

    auto res = ksm.copyToKeySlot(dummyKeySlotId1, dummyResId2);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(KeySlotManager_UT, copyToKeySlot_CheckDeploymentCompatibilityFailed)
{
    // Initial test conditions
    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    auto openRes = ksm.openKeySlot(dummyKeySlotId1, true);
    ASSERT_TRUE(openRes.HasValue());

    // start of the test case
    EXPECT_CALL(keyC, getPrototypeProps(dummyKeySlotId1))
        .Times(1)
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotPrototypeProps1))
        .RetiresOnSaturation();

    EXPECT_CALL(*runC, GetContentProps(dummyResId2))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1))
        .RetiresOnSaturation();

    EXPECT_CALL(*depM,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<svc::crypto::ksp::KeySlotId>()))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault))
        .RetiresOnSaturation();

    auto res = ksm.copyToKeySlot(dummyKeySlotId1, dummyResId2);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(KeySlotManager_UT, saveToKeySlot_Success)
{
    // Initial test conditions
    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    auto openRes = ksm.openKeySlot(dummyKeySlotId1, true);
    ASSERT_TRUE(openRes.HasValue());

    auto getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
    ASSERT_TRUE(getVersionResult.HasValue());
    auto version = getVersionResult.Value();

    // start of the test case
    EXPECT_CALL(keyC, getPrototypeProps(dummyKeySlotId1))
        .Times(1)
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotPrototypeProps1))
        .RetiresOnSaturation();

    EXPECT_CALL(*runC, GetContentProps(dummyResId2))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1))
        .RetiresOnSaturation();

    EXPECT_CALL(*depM,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<svc::crypto::ksp::KeySlotId>()))
        .WillOnce(ReturnAraCoreResultValue(true))
        .RetiresOnSaturation();

    EXPECT_CALL(*perM, UpdateKeySlot(dummyKeySlotId1, _, _, _, dummyKeySlotUpdateCounterStart + 1))
        .WillOnce(ReturnAraCoreResultValue());

    EXPECT_CALL(*runC, DecrementRefCount(dummyResId1)).RetiresOnSaturation();
    EXPECT_CALL(*runC, IncrementRefCount(dummyResId2)).RetiresOnSaturation();

    auto res = ksm.saveToKeySlot(dummyKeySlotId1, dummyResId2);
    ASSERT_TRUE(res.HasValue());

    getVersionResult = ksm.getRuntimeVersionOfKeySlot(dummyKeySlotId1);
    ASSERT_TRUE(getVersionResult.HasValue());

    auto resId = ksm.getResourceId(dummyKeySlotId1);
    ASSERT_TRUE(resId.HasValue());
    EXPECT_EQ(resId.Value(), dummyResId2);

    ASSERT_EQ(version + 1, getVersionResult.Value());
}

TEST_F(KeySlotManager_UT, saveToKeySlot_IncompatibleDeployment)
{
    // Initial test conditions
    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    auto openRes = ksm.openKeySlot(dummyKeySlotId1, true);
    ASSERT_TRUE(openRes.HasValue());

    // start of the test case
    EXPECT_CALL(keyC, getPrototypeProps(dummyKeySlotId1))
        .Times(1)
        .WillOnce(ReturnAraCoreResultValue(dummyKeySlotPrototypeProps1))
        .RetiresOnSaturation();

    EXPECT_CALL(*runC, GetContentProps(dummyResId2))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1))
        .RetiresOnSaturation();

    EXPECT_CALL(*depM,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<svc::crypto::ksp::KeySlotId>()))
        .WillOnce(ReturnAraCoreResultValue(false))
        .RetiresOnSaturation();

    auto res = ksm.saveToKeySlot(dummyKeySlotId1, dummyResId2);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(KeySlotManager_UT, isKeySlotEmpty_KeySlotNotEmpty)
{
    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    EXPECT_CALL(*perM, IsKeySlotEmpty(dummyKeySlotId1)).WillOnce(ReturnAraCoreResultValue(false));

    auto res = ksm.isKeySlotEmpty(dummyKeySlotId1);
    ASSERT_TRUE(res.HasValue());
    ASSERT_FALSE(res.Value());
}

TEST_F(KeySlotManager_UT, isKeySlotEmpty_KeySlotEmpty)
{
    ASSERT_NO_FATAL_FAILURE(PopulateDummyKeySlot1());

    EXPECT_CALL(*perM, IsKeySlotEmpty(dummyKeySlotId1)).WillOnce(ReturnAraCoreResultValue(true));

    auto res = ksm.isKeySlotEmpty(dummyKeySlotId1);
    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value());
}

TEST_F(KeySlotManager_UT, isKeySlotEmpty_KeySlotNotFound)
{
    auto res = ksm.isKeySlotEmpty(dummyKeySlotId1);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

} // namespace test
} // namespace ksp
} // namespace crypto
} // namespace svc
