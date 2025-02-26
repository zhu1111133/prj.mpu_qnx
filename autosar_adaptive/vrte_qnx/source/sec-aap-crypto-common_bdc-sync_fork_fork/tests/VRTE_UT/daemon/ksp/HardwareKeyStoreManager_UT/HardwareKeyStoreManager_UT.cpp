//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "AraCoreResultHelper.hpp"
#include "MockCryptoProviderRegistry.hpp"
#include "MockIDeploymentConfigFileManager.hpp"
#include "MockIKeyManagerConfig.hpp"
#include "MockIRuntimeKeyContainer.hpp"
#include "MockPersistentKeyStorage.hpp"
#include "MockProviderFactory.hpp"
#include "ksp/deployment/HardwareKeyStoreManager.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
namespace test
{
using namespace ::testing;
using namespace ara::crypto;
using namespace svc::crypto::config;
using namespace svc::crypto::config::test;
using namespace svc::crypto::ksp;
using namespace svc::crypto::ksp::test;
using namespace svc::crypto::providers;
using namespace svc::crypto::providers::test;

Matcher<IKeyStorageProvider::CryptoObjectContainerProps>
MatchesCryptoMaterialInfo(const IKeyStorageProvider::CryptoObjectContainerProps& KeyInfo)
{
    return AllOf(
        Field("DeploymentType",
              &IKeyStorageProvider::CryptoObjectContainerProps::DeploymentType,
              KeyInfo.DeploymentType),
        Field("Format", &IKeyStorageProvider::CryptoObjectContainerProps::Format, KeyInfo.Format),
        Field("TargetProvider",
              &IKeyStorageProvider::CryptoObjectContainerProps::TargetProvider,
              KeyInfo.TargetProvider));
}

Matcher<IKeyStorageProvider::CryptoObjectContainerProps&>
MatchesCryptoMaterialInfoRef(const IKeyStorageProvider::CryptoObjectContainerProps& KeyInfo)
{
    return AllOf(
        Field("DeploymentType",
              &IKeyStorageProvider::CryptoObjectContainerProps::DeploymentType,
              KeyInfo.DeploymentType),
        Field("Format", &IKeyStorageProvider::CryptoObjectContainerProps::Format, KeyInfo.Format),
        Field("TargetProvider",
              &IKeyStorageProvider::CryptoObjectContainerProps::TargetProvider,
              KeyInfo.TargetProvider));
}

Matcher<IKeyStorageProvider::CryptoMaterialContentPropertiesType> MatchesCryptoContentProps(
    const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps)
{
    return AllOf(Field("mIsSession",
                       &IKeyStorageProvider::CryptoMaterialContentPropertiesType::mIsSession,
                       contentProps.mIsSession),
                 Field("mIsExportable",
                       &IKeyStorageProvider::CryptoMaterialContentPropertiesType::mIsExportable,
                       contentProps.mIsExportable),
                 Field("ContainerProps",
                       &IKeyStorageProvider::CryptoMaterialContentPropertiesType::ContainerProps,
                       MatchesCryptoMaterialInfo(contentProps.ContainerProps)),
                 Field("PayLoadSize",
                       &IKeyStorageProvider::CryptoMaterialContentPropertiesType::PayLoadSize,
                       contentProps.PayLoadSize));
}

Matcher<const ksp::IKeyStorageProvider::CryptoObject&>
MatchesCryptoObjectRef(const ksp::IKeyStorageProvider::CryptoObject& cryptoObject)
{
    return AllOf(Field("props",
                       &ksp::IKeyStorageProvider::CryptoObject::Props,
                       MatchesCryptoContentProps(cryptoObject.Props)),
                 Field("data",
                       &ksp::IKeyStorageProvider::CryptoObject::Data,
                       ElementsAreArray(cryptoObject.Data)));
}

Matcher<const ksp::IKeyStorageProvider::CryptoObject&>
MatchesCryptoObject(const ksp::IKeyStorageProvider::CryptoObject& cryptoObject)
{
    return AllOf(Field("props",
                       &ksp::IKeyStorageProvider::CryptoObject::Props,
                       MatchesCryptoContentProps(cryptoObject.Props)),
                 Field("data",
                       &ksp::IKeyStorageProvider::CryptoObject::Data,
                       ElementsAreArray(cryptoObject.Data)));
}

bool MatchCryptoObject(IKeyStorageProvider::CryptoObject arg,
                       IKeyStorageProvider::CryptoObject expectedValue)
{
    return ((arg.Props.mIsSession == expectedValue.Props.mIsSession) &&
            (arg.Props.mIsExportable == expectedValue.Props.mIsExportable) &&
            (arg.Props.PayLoadSize == expectedValue.Props.PayLoadSize) &&
            (arg.Props.ContainerProps.DeploymentType ==
             expectedValue.Props.ContainerProps.DeploymentType) &&
            (arg.Props.ContainerProps.Format == expectedValue.Props.ContainerProps.Format) &&
            (arg.Props.ContainerProps.TargetProvider ==
             expectedValue.Props.ContainerProps.TargetProvider) &&
            (arg.Data == expectedValue.Data) &&
            (arg.Props.mObjectType == expectedValue.Props.mObjectType) &&
            (arg.Props.mContentAllowedUsage == expectedValue.Props.mContentAllowedUsage) &&
            (arg.Props.mObjectSize == expectedValue.Props.mObjectSize) &&
            (arg.Props.mAlgId == expectedValue.Props.mAlgId));
}

bool MatchCryptoContentProps(IKeyStorageProvider::CryptoMaterialContentPropertiesType arg,
                             IKeyStorageProvider::CryptoMaterialContentPropertiesType expectedValue)
{
    return ((arg.ContainerProps.DeploymentType == expectedValue.ContainerProps.DeploymentType) &&
            (arg.ContainerProps.Format == expectedValue.ContainerProps.Format) &&
            (arg.ContainerProps.TargetProvider == expectedValue.ContainerProps.TargetProvider) &&
            (arg.mIsSession == expectedValue.mIsSession) &&
            (arg.mIsExportable == expectedValue.mIsExportable) &&
            (arg.PayLoadSize == expectedValue.PayLoadSize) &&
            (arg.mObjectType == expectedValue.mObjectType) &&
            (arg.mContentAllowedUsage == expectedValue.mContentAllowedUsage) &&
            (arg.mObjectSize == expectedValue.mObjectSize) && (arg.mAlgId == expectedValue.mAlgId));
}

class HardwareKeyStoreManager_UT : public testing::Test
{
public:
    HardwareKeyStoreManager_UT():
        mKeyConfig(static_cast<MockIKeyManagerConfig&>(config::GetInstance())),
        mCryptoRegistry(
            static_cast<MockCryptoProviderRegistry&>(CryptoProviderRegistryFactory::GetInstance())),
        runC(std::make_shared<MockIRuntimeKeyContainer>())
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
        dummyContentProps1.ContainerProps = dummyContainerProps;

        dummyContentProps2 = dummyContentProps1;

        dummyCryptoData.insert(dummyCryptoData.begin(), dummyData.begin(), dummyData.end());

        dummyCryptoObject.Props = dummyContentProps1;
        dummyCryptoObject.Data.insert(dummyCryptoObject.Data.begin(),
                                      dummyCryptoData.begin(),
                                      dummyCryptoData.end());

        dummyCryptoHandle = 3;
    }
    ~HardwareKeyStoreManager_UT()
    {
    }

protected:
    const ksp::KeySlotId dummyKeySlotId1 = 1;
    const ksp::KeySlotId dummyKeySlotId2 = 2;
    ResourceId dummyResourceId1 = 8;
    ResourceId dummyResourceId2 = 5;
    const std::uint32_t dummyUpdateCounter = 2;
    ksp::CryptoObjectHandleType dummyCryptoHandle;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps1{};
    keys::KeySlotPrototypeProps dummyKeySlotPrototypeProps1{};
    IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps2{};
    IKeyStorageProvider::CryptoObject dummyCryptoObject{};
    IKeyStorageProvider::CryptoObjectData dummyCryptoData{};

    const ara::core::Vector<std::uint8_t> dummyData{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    const IKeyStorageProvider::CryptoMaterialDataType dummyCryptoMaterialData{dummyData};

    IKeyStorageProvider::CryptoObjectContainerProps dummyContainerProps{
        ksp::KeyDeploymentType::HARDWARE,
        ksp::CryptoMaterialEncodingFormat::RAW,
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER};

    ara::crypto::CryptoErrc (MockPersistentKeyStorage::*ptr)(
        ksp::IKeyStorageProvider::CryptoObject&,
        const ksp::IKeyStorageProvider::CryptoObject&,
        std::uint32_t);
    MockIKeyManagerConfig& mKeyConfig;
    MockCryptoProviderRegistry& mCryptoRegistry;
    MockProviderFactory mFactory;
    MockIDeploymentConfigFileManager mDeploymentConfigManager;
    std::shared_ptr<MockIRuntimeKeyContainer> runC;
    HardwareKeyStoreManager HardKeyStoreManager{std::make_unique<config::DeploymentConfigFileManager>()};
};

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_WithoutKeyMetaDataUpdate)
{
    auto cryptoObject = dummyCryptoObject;
    cryptoObject.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;
    cryptoObject.Props.ContainerProps.DeploymentType = ksp::KeyDeploymentType::HARDWARE;

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(true));

    EXPECT_CALL(*pPersistentKeyM, UpdateKeySlot(_, _, _))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mDeploymentConfigManager,
                UpdateDeploymentFileConfig(dummyKeySlotId1, _, _, _, dummyUpdateCounter))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 false,
                                                 dummyUpdateCounter);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_WithKeyMetaDataUpdate)
{
    auto cryptoObject = dummyCryptoObject;

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, cryptoObject.Props.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(cryptoObject.Data.begin(), cryptoObject.Data.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(*pPersistentKeyM, UpdateKeySlot(_, _, dummyUpdateCounter))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(*runC, Insert(cryptoObject.Props, _, cryptoObject.Data.size(), true))
        .WillOnce(ReturnAraCoreResultValue(dummyResourceId1));

    EXPECT_CALL(mDeploymentConfigManager,
                UpdateDeploymentFileConfig(dummyKeySlotId1,
                                           cryptoObject.Props,
                                           _,
                                           cryptoObject.Data.size(),
                                           dummyUpdateCounter))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_UpdateDeploymentFileFailed_ProviderSpecificFormat)
{
    auto cryptoObject = dummyCryptoObject;
    cryptoObject.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, cryptoObject.Props.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(cryptoObject.Data.begin(), cryptoObject.Data.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(*pPersistentKeyM, UpdateKeySlot(_, _, dummyUpdateCounter))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mDeploymentConfigManager,
                UpdateDeploymentFileConfig(dummyKeySlotId1,
                                           cryptoObject.Props,
                                           _,
                                           cryptoObject.Data.size(),
                                           dummyUpdateCounter))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    EXPECT_CALL(*pPersistentKeyM, Clear(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_UpdateDeploymentFileFailed_PlainTextFormat)
{
    auto cryptoObject = dummyCryptoObject;

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, cryptoObject.Props.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(cryptoObject.Data.begin(), cryptoObject.Data.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(*pPersistentKeyM, UpdateKeySlot(_, _, dummyUpdateCounter))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(*runC, Insert(cryptoObject.Props, _, cryptoObject.Data.size(), true))
        .WillOnce(ReturnAraCoreResultValue(dummyResourceId1));

    EXPECT_CALL(mDeploymentConfigManager,
                UpdateDeploymentFileConfig(dummyKeySlotId1,
                                           cryptoObject.Props,
                                           _,
                                           cryptoObject.Data.size(),
                                           dummyUpdateCounter))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    EXPECT_CALL(*pPersistentKeyM, Clear(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*runC, DecrementRefCount(dummyResourceId1)).WillOnce(ReturnAraCoreResultValue());

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_UpdateRuntimeContainerFailed)
{
    auto cryptoObject = dummyCryptoObject;

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, cryptoObject.Props.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(cryptoObject.Data.begin(), cryptoObject.Data.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(*pPersistentKeyM, UpdateKeySlot(_, _, dummyUpdateCounter))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(*runC, Insert(cryptoObject.Props, _, cryptoObject.Data.size(), true))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    EXPECT_CALL(*pPersistentKeyM, Clear(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_UpdatePersistentKeySlotFailed)
{
    auto cryptoObject = dummyCryptoObject;

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, cryptoObject.Props.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(cryptoObject.Data.begin(), cryptoObject.Data.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(*pPersistentKeyM, UpdateKeySlot(_, _, dummyUpdateCounter))
        .WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(ara::crypto::CryptoErrc::kLogicFault)));

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_GetKeySlotPayloadFailed)
{
    auto cryptoObject = dummyCryptoObject;

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, cryptoObject.Props.PayLoadSize))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_EmptyKeySlotPayload)
{
    auto cryptoObject = dummyCryptoObject;
    cryptoObject.Props.PayLoadSize = 0;
    cryptoObject.Data.clear();

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props));

    EXPECT_CALL(*pPersistentKeyM, UpdateKeySlot(_, _, dummyUpdateCounter))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(*runC, Insert(cryptoObject.Props, _, cryptoObject.Data.size(), true))
        .WillOnce(ReturnAraCoreResultValue(dummyResourceId1));

    EXPECT_CALL(mDeploymentConfigManager,
                UpdateDeploymentFileConfig(dummyKeySlotId1,
                                           cryptoObject.Props,
                                           _,
                                           cryptoObject.Data.size(),
                                           dummyUpdateCounter))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_GetContentPropsFailed)
{
    auto cryptoObject = dummyCryptoObject;
    cryptoObject.Props.PayLoadSize = 0;

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_IsPayloadEmptyFailed)
{
    auto cryptoObject = dummyCryptoObject;

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_InvalidPersistentKeyStorage)
{
    auto cryptoObject = dummyCryptoObject;

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage()).WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_InvalidProviderFactory)
{
    auto cryptoObject = dummyCryptoObject;

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_InvalidTargetProvider)
{
    auto cryptoObject = dummyCryptoObject;

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(ara::crypto::ipc::crypto_providers::DUMMY_CP));

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_GetAssociatedProviderFailed)
{
    auto cryptoObject = dummyCryptoObject;

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kIncompatibleArguments);
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_InvalidSourceKeySlotFormat)
{
    auto cryptoObject = dummyCryptoObject;
    cryptoObject.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;
    cryptoObject.Props.ContainerProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, UpdateKeySlot_GetCryptoObjectFailed)
{
    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = HardKeyStoreManager.UpdateKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, CopyToKeySlot_ProviderSpecificFormat)
{
    auto cryptoObject = dummyCryptoObject;
    cryptoObject.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;
    cryptoObject.Props.ContainerProps.DeploymentType = ksp::KeyDeploymentType::HARDWARE;

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, cryptoObject.Props.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(cryptoObject.Data.begin(), cryptoObject.Data.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(*pPersistentKeyM, CopyToKeySlot(_, _, _))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(*runC, Insert(cryptoObject.Props, _, cryptoObject.Data.size(), true))
        .WillOnce(ReturnAraCoreResultValue(dummyResourceId1));

    EXPECT_CALL(mDeploymentConfigManager,
                UpdateDeploymentFileConfig(dummyKeySlotId1, _, _, _, dummyUpdateCounter))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = HardKeyStoreManager.CopyToKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 false,
                                                 dummyUpdateCounter);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(HardwareKeyStoreManager_UT, CopyToKeySlot_PlainTextFormat)
{
    auto cryptoObject = dummyCryptoObject;

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillRepeatedly(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, cryptoObject.Props.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(cryptoObject.Data.begin(), cryptoObject.Data.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(*pPersistentKeyM, UpdateKeySlot(_, _, _))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(*runC, Insert(cryptoObject.Props, _, cryptoObject.Data.size(), true))
        .WillOnce(ReturnAraCoreResultValue(dummyResourceId1));

    EXPECT_CALL(mDeploymentConfigManager,
                UpdateDeploymentFileConfig(dummyKeySlotId1, _, _, _, dummyUpdateCounter))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = HardKeyStoreManager.CopyToKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 false,
                                                 dummyUpdateCounter);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(HardwareKeyStoreManager_UT, CopyToKeySlot_UnsupportedSourceKeySlotFormat)
{
    auto cryptoObject = dummyCryptoObject;
    cryptoObject.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::UNDEFINED;
    cryptoObject.Props.ContainerProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    auto res = HardKeyStoreManager.CopyToKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, CopyToKeySlot_GetCryptoObjectFailed)
{
    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kRuntimeFault));

    auto res = HardKeyStoreManager.CopyToKeySlot(dummyKeySlotId1,
                                                 runC,
                                                 dummyCryptoHandle,
                                                 true,
                                                 dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, ImportKey)
{
    auto cryptoObject = dummyCryptoObject;
    cryptoObject.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;
    cryptoObject.Props.ContainerProps.DeploymentType = ksp::KeyDeploymentType::HARDWARE;

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillRepeatedly(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(mKeyConfig, getAssociatedProviderHandle(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props.ContainerProps.TargetProvider));

    EXPECT_CALL(mCryptoRegistry, GetFactory(cryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject.Props));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, cryptoObject.Props.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(cryptoObject.Data.begin(), cryptoObject.Data.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(*pPersistentKeyM, ImportToKeySlot(_, _, _))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    EXPECT_CALL(*runC, Insert(cryptoObject.Props, _, cryptoObject.Data.size(), true))
        .WillOnce(ReturnAraCoreResultValue(dummyResourceId1));

    EXPECT_CALL(mDeploymentConfigManager,
                UpdateDeploymentFileConfig(dummyKeySlotId1, _, _, _, dummyUpdateCounter))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = HardKeyStoreManager.ImportKey(dummyKeySlotId1,
                                             runC,
                                             dummyCryptoHandle,
                                             false,
                                             dummyUpdateCounter);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(HardwareKeyStoreManager_UT, ImportKey_UnsupportedSourceKeySlotFormat)
{
    auto cryptoObject = dummyCryptoObject;

    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObject));

    auto res = HardKeyStoreManager.ImportKey(dummyKeySlotId1,
                                             runC,
                                             dummyCryptoHandle,
                                             true,
                                             dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, ImportKey_GetCryptoObjectFailed)
{
    EXPECT_CALL(*runC, GetCryptoObject(dummyCryptoHandle))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kRuntimeFault));

    auto res = HardKeyStoreManager.ImportKey(dummyKeySlotId1,
                                             runC,
                                             dummyCryptoHandle,
                                             true,
                                             dummyUpdateCounter);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, IsKeySlotEmpty_KeySlotNotEmpty)
{
    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyCryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, IsKeySlotEmpty(MatchesCryptoObjectRef(dummyCryptoObject)))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));

    auto res = HardKeyStoreManager.IsKeySlotEmpty(dummyKeySlotId1);

    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value());
}

TEST_F(HardwareKeyStoreManager_UT, IsKeySlotEmpty_KeySlotEmpty)
{
    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyCryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, IsKeySlotEmpty(MatchesCryptoObjectRef(dummyCryptoObject)))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));

    auto res = HardKeyStoreManager.IsKeySlotEmpty(dummyKeySlotId1);

    ASSERT_TRUE(res.HasValue());
    ASSERT_FALSE(res.Value());
}

TEST_F(HardwareKeyStoreManager_UT, IsKeySlotEmpty_KeySlotDeploymentPayloadEmpty)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(true));

    auto res = HardKeyStoreManager.IsKeySlotEmpty(dummyKeySlotId1);

    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value());
}

TEST_F(HardwareKeyStoreManager_UT, IsKeySlotEmpty_FailedGettingKeySlotState)
{
    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyCryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, IsKeySlotEmpty(MatchesCryptoObjectRef(dummyCryptoObject)))
        .WillOnce(Return(ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault)));

    auto res = HardKeyStoreManager.IsKeySlotEmpty(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, IsKeySlotEmpty_InValidPersistentKeyManager)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyCryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage()).WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.IsKeySlotEmpty(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, IsKeySlotEmpty_InValidProviderFactory)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyCryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.IsKeySlotEmpty(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, IsKeySlotEmpty_GetPayloadDataFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = HardKeyStoreManager.IsKeySlotEmpty(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, IsKeySlotEmpty_GetContentPropsFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = HardKeyStoreManager.IsKeySlotEmpty(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, IsKeySlotEmpty_IsPayloadEmptyFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = HardKeyStoreManager.IsKeySlotEmpty(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, Clear_PopulatedKeySlot)
{
    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyCryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, Clear(MatchesCryptoObjectRef(dummyCryptoObject)))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(mDeploymentConfigManager, Clear(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = HardKeyStoreManager.Clear(dummyKeySlotId1);

    ASSERT_TRUE(res.HasValue());
}

TEST_F(HardwareKeyStoreManager_UT, Clear_EmptyKeySlot)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(true));

    EXPECT_CALL(mDeploymentConfigManager, Clear(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = HardKeyStoreManager.Clear(dummyKeySlotId1);

    ASSERT_TRUE(res.HasValue());
}

TEST_F(HardwareKeyStoreManager_UT, Clear_ClearDeploymentConfigFileFailed)
{
    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyCryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, Clear(MatchesCryptoObjectRef(dummyCryptoObject)))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(mDeploymentConfigManager, Clear(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kRuntimeFault));

    auto res = HardKeyStoreManager.Clear(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, Clear_ClearPersistentKeyStorageFailed)
{
    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyCryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, Clear(MatchesCryptoObjectRef(dummyCryptoObject)))
        .WillOnce(
            Return(ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kRuntimeFault)));

    auto res = HardKeyStoreManager.Clear(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, Clear_InvalidPersistentKeyManager)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyCryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage()).WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.Clear(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, Clear_InvalidProviderFactory)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyCryptoObject.Props.ContainerProps.TargetProvider))
        .WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.Clear(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, Clear_GetPayLoadDataFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = HardKeyStoreManager.Clear(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, Clear_GetContentPropsFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = HardKeyStoreManager.Clear(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, Clear_IsPayloadEmptyFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = HardKeyStoreManager.Clear(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, Clear_DeploymentConfigFileEmptySlotFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(true));

    EXPECT_CALL(mDeploymentConfigManager, Clear(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kRuntimeFault));

    auto res = HardKeyStoreManager.Clear(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetContentProps)
{
    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, GetContentProps(MatchesCryptoObjectRef(dummyCryptoObject)))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    auto res = HardKeyStoreManager.GetContentProps(dummyKeySlotId1);

    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(MatchCryptoContentProps(dummyContentProps1, res.Value()));
}

TEST_F(HardwareKeyStoreManager_UT, GetContentPropsFailed)
{
    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, GetContentProps(MatchesCryptoObject(dummyCryptoObject)))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
                FromError(ara::crypto::CryptoErrc::kRuntimeFault)));

    auto res = HardKeyStoreManager.GetContentProps(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetContentProps_InvalidPersistentKeyStorage)
{
    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage()).WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.GetContentProps(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetContentProps_InvalidProviderFactory)
{
    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.GetContentProps(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetContentProps_GetPayloadDataFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kRuntimeFault));

    auto res = HardKeyStoreManager.GetContentProps(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetContentProps_GetDeploymentContentPropsFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kRuntimeFault));

    auto res = HardKeyStoreManager.GetContentProps(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetPlainTextKey)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, GetPlainTextKey(_))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoObject));

    auto res = HardKeyStoreManager.GetPlainTextKey(dummyKeySlotId1, CryptoObj);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(CryptoObj.Data, dummyCryptoObject.Data);
}

TEST_F(HardwareKeyStoreManager_UT, GetPlainTextKeyFailed)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, GetPlainTextKey(_))
        .WillOnce(
            Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(ara::crypto::CryptoErrc::kRuntimeFault)));

    auto res = HardKeyStoreManager.GetPlainTextKey(dummyKeySlotId1, CryptoObj);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetPlainTextKey_InvalidPersistentKeyManager)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage()).WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.GetPlainTextKey(dummyKeySlotId1, CryptoObj);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetPlainTextKey_InvalidProviderFactory)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(
            SetArrayArgument<1>(dummyCryptoMaterialData.begin(), dummyCryptoMaterialData.end()),
            ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.GetPlainTextKey(dummyKeySlotId1, CryptoObj);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetPlainTextKey_GetDeploymentPayloadDataFailed)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = HardKeyStoreManager.GetPlainTextKey(dummyKeySlotId1, CryptoObj);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetPlainTextKey_GetDeploymentContentPropsFailed)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = HardKeyStoreManager.GetPlainTextKey(dummyKeySlotId1, CryptoObj);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, ExportKey)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(dummyCryptoData.begin(), dummyCryptoData.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, ExportKey(MatchesCryptoObjectRef(dummyCryptoObject)))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoObject));

    auto res = HardKeyStoreManager.ExportKey(dummyKeySlotId1, CryptoObj);

    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(MatchCryptoObject(dummyCryptoObject, CryptoObj));
}

TEST_F(HardwareKeyStoreManager_UT, ExportKeyFailed)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(dummyCryptoData.begin(), dummyCryptoData.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, ExportKey(MatchesCryptoObjectRef(dummyCryptoObject)))
        .WillOnce(
            Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(ara::crypto::CryptoErrc::kRuntimeFault)));

    auto res = HardKeyStoreManager.ExportKey(dummyKeySlotId1, CryptoObj);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, ExportKey_InvalidPersistentKeyManager)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(dummyCryptoData.begin(), dummyCryptoData.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage()).WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.ExportKey(dummyKeySlotId1, CryptoObj);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, ExportKey_InvalidProviderFactory)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(dummyCryptoData.begin(), dummyCryptoData.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.ExportKey(dummyKeySlotId1, CryptoObj);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, ExportKey_GetDeploymentPayLoadDataFailed)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kRuntimeFault));

    auto res = HardKeyStoreManager.ExportKey(dummyKeySlotId1, CryptoObj);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, ExportKey_GetDeploymentContentPropsFailed)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kRuntimeFault));

    auto res = HardKeyStoreManager.ExportKey(dummyKeySlotId1, CryptoObj);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetUpdateCounter)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetUpdateCounter(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyUpdateCounter));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(dummyCryptoData.begin(), dummyCryptoData.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, GetUpdateCounter(MatchesCryptoObjectRef(dummyCryptoObject)))
        .WillOnce(
            DoAll(ReturnAraCoreResultValue(dummyUpdateCounter)));

    auto res = HardKeyStoreManager.GetUpdateCounter(dummyKeySlotId1);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(res.Value(), dummyUpdateCounter);
}

TEST_F(HardwareKeyStoreManager_UT, GetUpdateCounterFailed)
{
    IKeyStorageProvider::CryptoObject CryptoObj{};

    std::unique_ptr<MockPersistentKeyStorage> PersistentKeyM;
    PersistentKeyM = std::make_unique<MockPersistentKeyStorage>();

    MockPersistentKeyStorage* pPersistentKeyM = PersistentKeyM.get();

    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetUpdateCounter(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyUpdateCounter));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(dummyCryptoData.begin(), dummyCryptoData.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage())
        .WillOnce(Return(ByMove(std::move(PersistentKeyM))));

    EXPECT_CALL(*pPersistentKeyM, GetUpdateCounter(MatchesCryptoObjectRef(dummyCryptoObject)))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault)));

    auto res = HardKeyStoreManager.GetUpdateCounter(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetUpdateCounter_InvalidPersistentKeyManager)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetUpdateCounter(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyUpdateCounter));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(dummyCryptoData.begin(), dummyCryptoData.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(Return(&mFactory));

    EXPECT_CALL(mFactory, CreatePersistentKeyStorage()).WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.GetUpdateCounter(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetUpdateCounter_InvalidProviderFactory)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetUpdateCounter(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyUpdateCounter));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(DoAll(SetArrayArgument<1>(dummyCryptoData.begin(), dummyCryptoData.end()),
                        ReturnAraCoreResultValue()));

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyContentProps1.ContainerProps.TargetProvider))
        .WillOnce(ReturnNull());

    auto res = HardKeyStoreManager.GetUpdateCounter(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetUpdateCounter_GetDeploymentPayloadDataFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetUpdateCounter(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyUpdateCounter));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps1));

    EXPECT_CALL(mDeploymentConfigManager,
                GetPayloadData(dummyKeySlotId1, _, dummyContentProps1.PayLoadSize))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kRuntimeFault));

    auto res = HardKeyStoreManager.GetUpdateCounter(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetUpdateCounter_GetDeploymentContentPropsFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetUpdateCounter(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyUpdateCounter));

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kRuntimeFault));

    auto res = HardKeyStoreManager.GetUpdateCounter(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetUpdateCounter_GetDeploymentUpdateCounterFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(false));

    EXPECT_CALL(mDeploymentConfigManager, GetUpdateCounter(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kRuntimeFault));

    auto res = HardKeyStoreManager.GetUpdateCounter(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetUpdateCounter_EmptyPayload)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(true));

    EXPECT_CALL(mDeploymentConfigManager, GetUpdateCounter(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultValue(dummyUpdateCounter));

    auto res = HardKeyStoreManager.GetUpdateCounter(dummyKeySlotId1);

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(res.Value(), dummyUpdateCounter);
}

TEST_F(HardwareKeyStoreManager_UT, GetUpdateCounter_IsPayloadEmptyFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId1))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kRuntimeFault));

    auto res = HardKeyStoreManager.GetUpdateCounter(dummyKeySlotId1);

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(HardwareKeyStoreManager_UT, GetCryptoMaterial)
{
    std::vector<std::uint8_t> payload(dummyCryptoData.size());

    EXPECT_CALL(mDeploymentConfigManager, GetPayloadData(dummyKeySlotId1, _, _))
        .WillOnce(DoAll(SetArrayArgument<1>(dummyCryptoData.begin(), dummyCryptoData.end()),
                        ReturnAraCoreResultValue()));

    auto res =
        HardKeyStoreManager.GetCryptoMaterial(dummyKeySlotId1, payload.data(), payload.size());

    ASSERT_TRUE(res.HasValue());
    ASSERT_EQ(payload, dummyCryptoData);
}

TEST_F(HardwareKeyStoreManager_UT, GetCryptoMaterialFailed)
{
    std::vector<std::uint8_t> payload(dummyCryptoData.size());

    EXPECT_CALL(mDeploymentConfigManager, GetPayloadData(dummyKeySlotId1, _, _))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res =
        HardKeyStoreManager.GetCryptoMaterial(dummyKeySlotId1, payload.data(), payload.size());

    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

} // namespace test
} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
