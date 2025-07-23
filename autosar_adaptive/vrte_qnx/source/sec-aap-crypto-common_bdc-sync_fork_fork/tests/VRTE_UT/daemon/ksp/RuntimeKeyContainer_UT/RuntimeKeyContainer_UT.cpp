//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022 Robert Bosch GmbH/ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

/// @file	   RuntimeKeyContainer_UT.cpp
/// @brief     Unit test  for RuntimeKeyContainer class
/// @author    VRTE security team
/// @copyright 2022
///

#include "gmock/gmock.h"
#include <gtest/gtest.h>

#define private public
#include "ksp/RuntimeKeyContainer.hpp"
#undef private
#include "../mocks/MockIKeyManagerConfig.hpp" /* This inclusion is needed in future when remaining implementation will be done. (same for line no. 64 and 71)*/
#include "MockIDeploymentManager.hpp"
#include "MockIMemoryManager.hpp"
#include "MockIPersistantKeyManager.hpp"
#include "MockIRuntimeObject.hpp"

namespace svc
{
namespace crypto
{
namespace test
{
using namespace svc::crypto::ksp::test;
using namespace svc::crypto::config::test;
using namespace svc::crypto::ksp::deployment::test;

MATCHER_P(MatchContainerProps, expectedValue, "")
{
    return ((arg.DeploymentType == expectedValue.DeploymentType) &&
            (arg.Format == expectedValue.Format) &&
            (arg.TargetProvider == expectedValue.TargetProvider));
}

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

Matcher<IKeyStorageProvider::CryptoObject>
MatchesCryptoObject(const IKeyStorageProvider::CryptoObject& cryptoObject)
{
    return AllOf(Field("props",
                       &IKeyStorageProvider::CryptoObject::Props,
                       MatchesCryptoContentProps(cryptoObject.Props)),
                 Field("data",
                       &IKeyStorageProvider::CryptoObject::Data,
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

bool MatchCryptoContainerProps(IKeyStorageProvider::CryptoObjectContainerProps arg,
                               IKeyStorageProvider::CryptoObjectContainerProps expectedValue)
{
    return ((arg.DeploymentType == expectedValue.DeploymentType) &&
            (arg.Format == expectedValue.Format) &&
            (arg.TargetProvider == expectedValue.TargetProvider));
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

/// @brief Unit Test of class RuntimeKeyContainer
///
/// @defgroup RuntimeKeyContainer_Unit_Test RuntimeKeyContainer Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: RuntimeKeyContainer Unit Test
///      :id: TS_UNIT_RUNTIMEKEYCONTAINER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_RUNTIMEKEYCONTAINER
///
///      **Test Scope**
///
///      | Verify the behaviour of RuntimeKeyContainer. This tests all elements and methods of the
///      class.
///
///      **Test Design**
///
///      Google test with interfaces for class RuntimeKeyContainer.
///
///      **Test Result Overview**
///
///      | Zero failed tests.
///
/// @endverbatim
class RuntimeKeyContainer_UT : public ::testing::Test
{
public:
    RuntimeKeyContainer_UT()
    {
        dummyContentProps.mAlgId = 1;
        dummyContentProps.mContentAllowedUsage = 1;
        dummyContentProps.mIsExportable = true;
        dummyContentProps.mIsSession = false;
        dummyContentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
        dummyContentProps.mObjectUid = {{1, 2}, 3};
        dummyContentProps.mObjectSize = 128;
        dummyContentProps.PayLoadSize = 128;
        dummyContentProps.ContainerProps = dummyMaterialInfo;

        dummyCryptoObject.Props = dummyContentProps;
        dummyCryptoObject.Data.insert(dummyCryptoObject.Data.end(),
                                      dummyCryptoMaterialData.begin(),
                                      dummyCryptoMaterialData.end());

        pDeploymentManager = std::make_shared<MockIDeploymentManager>();
        pRuntimeManager = std::make_shared<MockIRuntimeObject>();
        pRuntimeKeyContainer = std::make_shared<RuntimeKeyContainer>(pDeploymentManager);
    }
    virtual ~RuntimeKeyContainer_UT()
    {
    }

protected:
    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo{
        ksp::KeyDeploymentType::FILESYSTEM,
        ksp::CryptoMaterialEncodingFormat::RAW,
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER};
    IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps;

    const ara::core::Vector<std::uint8_t> dummyData{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    const IKeyStorageProvider::CryptoObjectData dummyCryptoMaterialData{dummyData};

    ksp::IKeyStorageProvider::CryptoObject dummyCryptoObject;

    std::shared_ptr<MockIDeploymentManager> pDeploymentManager;
    std::shared_ptr<MockIRuntimeObject> pRuntimeManager;
    std::shared_ptr<RuntimeKeyContainer> pRuntimeKeyContainer;
};

TEST_F(RuntimeKeyContainer_UT, Insert_AllocateElementFailed)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    std::uint8_t* keyData = new std::uint8_t();
    /* Here we set the Key size to be above the Maximum Allowed size
    to make  AllocateElement() Fails */
    size_t keyDataSize = IRuntimeKeyContainer::MAX_KEY_SIZE + 1;
    bool isReadOnly = false;

    auto retVal = pRuntimeKeyContainer->Insert(contentProps, keyData, keyDataSize, isReadOnly);

    ASSERT_FALSE(retVal.HasValue());
    ASSERT_TRUE(retVal.CheckError(ara::crypto::CryptoErrc::kInsufficientCapacity));
    delete keyData;
}

TEST_F(RuntimeKeyContainer_UT, AllocateElement_ExceedingMaxKeySize)
{
    size_t len = IRuntimeKeyContainer::MAX_KEY_SIZE + 1;

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
}

TEST_F(RuntimeKeyContainer_UT, AllocateElement_Failed_Overflow_ResouceHandle)
{
    size_t len = 30;
    pRuntimeKeyContainer->m_runningResourceIdCounter = 0x8000'0000;

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(RuntimeKeyContainer_UT, AllocateElement_Failed_GetRuntimeKeyDeploymentManager)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnreservedResource));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, AllocateElement_Failed_Allocating_Memory_Error)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource)));
    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(RuntimeKeyContainer_UT, AllocateElement_SUCCESS)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));
    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());
    ASSERT_EQ(retVal.Value(), pRuntimeKeyContainer->m_runningResourceIdCounter);
}

TEST_F(RuntimeKeyContainer_UT, Insert_ReadOnly_True)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps = {};
    size_t len = 30;
    std::uint8_t* var = new std::uint8_t[len];
    bool isReadOnly = true;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(contentProps.ContainerProps)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));

    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(contentProps.ContainerProps), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    EXPECT_CALL(*pRuntimeManager, GetContainerInfo())
        .WillOnce(ReturnAraCoreResultValue(contentProps.ContainerProps));

    EXPECT_CALL(*pDeploymentManager,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>()))
        .WillOnce(ReturnAraCoreResultValue(true));

    EXPECT_CALL(*pRuntimeManager, SetDataInRuntimeHandle)
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retValue = pRuntimeKeyContainer->Insert(contentProps, var, len, isReadOnly);

    ASSERT_TRUE(retValue.HasValue());
    ASSERT_TRUE(pRuntimeKeyContainer->m_ResourceTable[retValue.Value()].readOnly);
    ASSERT_TRUE(MatchCryptoContainerProps(
        pRuntimeKeyContainer->m_ResourceTable[retValue.Value()].contentProps.ContainerProps,
        contentProps.ContainerProps));
    delete[] var;
}

TEST_F(RuntimeKeyContainer_UT, Insert_SetValue_Failure)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps = {};
    size_t len = 30;
    std::uint8_t* var = new std::uint8_t[len];
    bool isReadOnly = true;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(contentProps.ContainerProps)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));

    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(contentProps.ContainerProps), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    EXPECT_CALL(*pRuntimeManager, GetContainerInfo())
        .WillOnce(ReturnAraCoreResultValue(contentProps.ContainerProps));

    EXPECT_CALL(*pDeploymentManager,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>()))
        .WillOnce(ReturnAraCoreResultValue(true));

    /* Using SetDataInRuntimeHandle() to make SetValue() Function fails */
    EXPECT_CALL(*pRuntimeManager, SetDataInRuntimeHandle)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource)));

    auto retValue = pRuntimeKeyContainer->Insert(contentProps, var, len, isReadOnly);

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
    delete[] var;
}

TEST_F(RuntimeKeyContainer_UT, Insert_ReadOnly_False)
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps = {};
    size_t len = 30;
    std::uint8_t* var = new std::uint8_t[len];
    bool isReadOnly = false;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(contentProps.ContainerProps)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));

    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(contentProps.ContainerProps), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    EXPECT_CALL(*pRuntimeManager, GetContainerInfo())
        .WillOnce(ReturnAraCoreResultValue(contentProps.ContainerProps));

    EXPECT_CALL(*pDeploymentManager,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>()))
        .WillOnce(ReturnAraCoreResultValue(true));

    EXPECT_CALL(*pRuntimeManager, SetDataInRuntimeHandle).WillOnce(ReturnAraCoreResultValue());

    auto retValue = pRuntimeKeyContainer->Insert(contentProps, var, len, isReadOnly);

    ASSERT_TRUE(retValue.HasValue());
    ASSERT_FALSE(pRuntimeKeyContainer->m_ResourceTable[retValue.Value()].readOnly);
    delete[] var;
}

TEST_F(RuntimeKeyContainer_UT, DuplicateElement_NotFoundResourceId)
{
    ResourceId resourceId = 100;
    bool isReadOnly = false;

    auto retVal = pRuntimeKeyContainer->DuplicateElement(resourceId, isReadOnly);

    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, DuplicateElement_TRUE)
{
    size_t len = 30;
    bool isReadOnly = false;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    auto retValue = pRuntimeKeyContainer->DuplicateElement(retVal.Value(), isReadOnly);

    ASSERT_TRUE(retValue.HasValue());
    ASSERT_EQ(pRuntimeKeyContainer->m_ResourceTable[retValue.Value()].readOnly, isReadOnly);
    ASSERT_TRUE(MatchCryptoContainerProps(
        pRuntimeKeyContainer->m_ResourceTable[retValue.Value()].contentProps.ContainerProps,
        pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].contentProps.ContainerProps));
}

TEST_F(RuntimeKeyContainer_UT, DuplicateElement_DuplicateRuntimeHandle_Failure)
{
    size_t len = 30;
    bool isReadOnly = false;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));

    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());

    EXPECT_CALL(*pRuntimeManager, DuplicateRuntimeHandle())
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kInsufficientResource));

    auto retValue = pRuntimeKeyContainer->DuplicateElement(retVal.Value(), isReadOnly);

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(RuntimeKeyContainer_UT, DuplicateElement_InvalidDataHandler)
{
    size_t len = 30;
    bool isReadOnly = false;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());

    auto res = pRuntimeKeyContainer->m_ResourceTable.find(retVal.Value());
    if (res != pRuntimeKeyContainer->m_ResourceTable.end())
    {
        res->second.dataHandler = nullptr;
    }

    auto retValue = pRuntimeKeyContainer->DuplicateElement(retVal.Value(), isReadOnly);

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, DuplicateElement_ResourceIdCounterOverflow)
{
    size_t len = 30;
    pRuntimeKeyContainer->m_runningResourceIdCounter =
        RuntimeKeyContainer::MAX_ALLOWED_HANDLEID - 1;
    bool isReadOnly = true;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());

    auto retValue = pRuntimeKeyContainer->DuplicateElement(retVal.Value(), isReadOnly);

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(RuntimeKeyContainer_UT, GetData_Resouceid_Failure)
{
    ResourceId resourceId = 100;

    auto retVal = pRuntimeKeyContainer->GetData(resourceId);

    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, GetData_ResourceBusy)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());

    auto retValue = pRuntimeKeyContainer->GetData(retVal.Value());

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kBusyResource);
}

TEST_F(RuntimeKeyContainer_UT, GetData_GetDataFromRuntimeHandleFailure)
{
    size_t len = 30;
    std::uint8_t* var = new std::uint8_t[len];
    ksp::IKeyStorageProvider::CryptoMaterialDataType retData(var, var + len);

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());
    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    EXPECT_CALL(*pRuntimeManager, GetDataFromRuntimeHandle)
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kEmptyContainer));

    auto retValue = pRuntimeKeyContainer->GetData(retVal.Value());

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
    delete[] var;
}

TEST_F(RuntimeKeyContainer_UT, GetData_InvalidDataHandler)
{
    size_t len = 30;
    std::uint8_t* var = new std::uint8_t[len];
    ksp::IKeyStorageProvider::CryptoMaterialDataType retData(var, var + len);

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());
    auto res = pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].dataHandler = nullptr;

    auto retValue = pRuntimeKeyContainer->GetData(retVal.Value());

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
    delete[] var;
}

TEST_F(RuntimeKeyContainer_UT, GetData_SUCCESS)
{
    size_t len = 30;
    std::uint8_t* var = new std::uint8_t[len];
    ksp::IKeyStorageProvider::CryptoMaterialDataType retData(var, var + len);

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    EXPECT_CALL(*pRuntimeManager, GetDataFromRuntimeHandle)
        .WillOnce(ReturnAraCoreResultValue(retData));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());
    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    auto retValue = pRuntimeKeyContainer->GetData(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    for (uint8_t i = 0; i < len; i++)
    {
        ASSERT_EQ(var[i], retData[i]);
    }
    delete[] var;
}

TEST_F(RuntimeKeyContainer_UT, FindPublicKey_Resouceid_Failure)
{
    ResourceId resourceId = 100;

    auto retVal = pRuntimeKeyContainer->FindPublicKey(resourceId);

    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, FindPublicKey_Failure_NotPrivateKey)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = pRuntimeKeyContainer->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.contentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;

    auto retValue = pRuntimeKeyContainer->FindPublicKey(retVal.Value());

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kBadObjectType);
}

TEST_F(RuntimeKeyContainer_UT, FindPublicKey_Failure_NoMatchingPublicKey)
{
    size_t len1 = 30;
    size_t len2 = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillRepeatedly(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len1))
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len1);
    auto retVal2 = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len2);

    ASSERT_TRUE(retVal.HasValue());
    ASSERT_TRUE(retVal2.HasValue());
    auto iter = pRuntimeKeyContainer->m_ResourceTable.find(retVal2.Value());
    auto& resource = iter->second;
    resource.contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

    auto retValue = pRuntimeKeyContainer->FindPublicKey(retVal2.Value());

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kBadObjectType);
}

TEST_F(RuntimeKeyContainer_UT, FindPublicKey_SUCCESS)
{
    size_t len1 = 30;
    size_t len2 = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillRepeatedly(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len1))
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len1);
    auto retVal2 = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len2);

    ASSERT_TRUE(retVal.HasValue());
    ASSERT_TRUE(retVal2.HasValue());
    auto iter = pRuntimeKeyContainer->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

    auto iter2 = pRuntimeKeyContainer->m_ResourceTable.find(retVal2.Value());
    auto& resource2 = iter2->second;
    resource2.contentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;

    auto retValue = pRuntimeKeyContainer->FindPublicKey(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    ASSERT_EQ(retValue.Value(), retVal2.Value());
}

TEST_F(RuntimeKeyContainer_UT, FindPublicKey_DifferentPublicObjectUid)
{
    size_t len1 = 30;
    size_t len2 = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillRepeatedly(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len1))
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len1);
    auto retVal2 = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len2);

    ASSERT_TRUE(retVal.HasValue());
    ASSERT_TRUE(retVal2.HasValue());
    auto iter = pRuntimeKeyContainer->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
    resource.contentProps.mObjectUid.mVersionStamp = 34;
    auto iter2 = pRuntimeKeyContainer->m_ResourceTable.find(retVal2.Value());
    auto& resource2 = iter2->second;
    resource2.contentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
    resource2.contentProps.mObjectUid.mVersionStamp = 55;
    auto retValue = pRuntimeKeyContainer->FindPublicKey(retVal.Value());

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, getNextFreeHandle_Failure)
{
    pRuntimeKeyContainer->m_runningResourceIdCounter = 0x8000'0000;
    auto retVal = pRuntimeKeyContainer->getNextFreeHandle();
    ASSERT_EQ(retVal, 0U);
}

TEST_F(RuntimeKeyContainer_UT, SetKeyObjectData_Resouceid_Failure)
{
    ResourceId resourceId = 100;
    std::uint8_t* v = new std::uint8_t();
    size_t len = 30;
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    props.PayLoadSize = 30;

    auto retVal = pRuntimeKeyContainer->SetKeyObjectData(resourceId, props, v, len);

    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
    delete v;
}

TEST_F(RuntimeKeyContainer_UT, SetKeyObjectData_ReadOnlyObject)
{
    size_t len = 30;
    std::uint8_t* var = new std::uint8_t[len];
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    props.PayLoadSize = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    auto retValue = pRuntimeKeyContainer->SetKeyObjectData(retVal.Value(), props, var, len);

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kUsageViolation);
    delete[] var;
}

TEST_F(RuntimeKeyContainer_UT, SetKeyObjectData_NO_AllocatedMemory)
{
    size_t len = 30;
    std::uint8_t* var = new std::uint8_t[len];
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    props.PayLoadSize = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = pRuntimeKeyContainer->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.dataHandler = nullptr;

    auto retValue = pRuntimeKeyContainer->SetKeyObjectData(retVal.Value(), props, var, len);

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
    delete[] var;
}

TEST_F(RuntimeKeyContainer_UT, SetKeyObjectData_Insufficient_AllocatedMemory)
{
    size_t len = 30;
    std::uint8_t* var = new std::uint8_t[len];
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    props.PayLoadSize = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());

    EXPECT_CALL(*pRuntimeManager, GetContainerInfo())
        .WillOnce(ReturnAraCoreResultValue(dummyMaterialInfo));

    EXPECT_CALL(*pDeploymentManager,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>()))
        .WillOnce(ReturnAraCoreResultValue(true));

    EXPECT_CALL(*pRuntimeManager, SetDataInRuntimeHandle)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientCapacity)));
    auto retValue = pRuntimeKeyContainer->SetKeyObjectData(retVal.Value(), props, var, len);

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
    delete[] var;
}

TEST_F(RuntimeKeyContainer_UT, SetValue_DeploymentCompatibilityCheckFailed)
{
    size_t len = 30;
    std::uint8_t* var = new std::uint8_t[len];
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    props.PayLoadSize = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());

    EXPECT_CALL(*pRuntimeManager, GetContainerInfo())
        .WillOnce(ReturnAraCoreResultValue(dummyMaterialInfo));

    EXPECT_CALL(*pDeploymentManager,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>()))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnreservedResource));

    auto retValue = pRuntimeKeyContainer->SetKeyObjectData(retVal.Value(), props, var, len);

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
    delete[] var;
}

TEST_F(RuntimeKeyContainer_UT, SetKeyObjectData_InvalidDeploymentCompatibility)
{
    size_t len = 30;
    std::uint8_t* var = new std::uint8_t[len];
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    props.PayLoadSize = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());

    EXPECT_CALL(*pRuntimeManager, GetContainerInfo())
        .WillOnce(ReturnAraCoreResultValue(dummyMaterialInfo));

    EXPECT_CALL(*pDeploymentManager,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>()))
        .WillOnce(ReturnAraCoreResultValue(false));

    auto retValue = pRuntimeKeyContainer->SetKeyObjectData(retVal.Value(), props, var, len);

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
    delete[] var;
}

TEST_F(RuntimeKeyContainer_UT, SetKeyObjectData_Success)
{
    size_t len = 30;
    std::uint8_t* var = new std::uint8_t[len];
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    props.PayLoadSize = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());

    EXPECT_CALL(*pRuntimeManager, GetContainerInfo())
        .WillOnce(ReturnAraCoreResultValue(dummyMaterialInfo));

    EXPECT_CALL(*pDeploymentManager,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>()))
        .WillOnce(ReturnAraCoreResultValue(true));

    EXPECT_CALL(*pRuntimeManager, SetDataInRuntimeHandle(_)).WillOnce(ReturnAraCoreResultValue());

    auto retValue = pRuntimeKeyContainer->SetKeyObjectData(retVal.Value(), props, var, len);

    ASSERT_TRUE(retValue.HasValue());
    delete[] var;
}

/**
TEST_F(RuntimeKeyContainer_UT, SetContentProps_SUCCESS)
{
    size_t len = 30;
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType props;
    props.PayLoadSize = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    auto ret = pRuntimeKeyContainer->SetContentProps(retVal.Value(), props);

    ASSERT_TRUE(ret.HasValue());
    ASSERT_TRUE(
        MatchCryptoContentProps(pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].contentProps,
                                props));
}
**/

TEST_F(RuntimeKeyContainer_UT, CopyElement_Resouceid_Failure)
{
    ResourceId resourceId = 10;
    ResourceId resourceId_1 = 11;

    auto retVal = pRuntimeKeyContainer->CopyElement(resourceId, resourceId_1);

    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, CopyElement_SUCCESS)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillRepeatedly(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillRepeatedly(Return(ara::core::Result<void>{}));

    auto destRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    auto srcRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(destRes.HasValue());
    ASSERT_TRUE(srcRes.HasValue());

    EXPECT_CALL(*pRuntimeManager, GetContainerInfo())
        .WillOnce(ReturnAraCoreResultValue(dummyMaterialInfo));

    EXPECT_CALL(*pDeploymentManager,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>()))
        .WillOnce(ReturnAraCoreResultValue(true));

    EXPECT_CALL(*pRuntimeManager, CopyFromRuntimeHandle(_, _)).WillOnce(ReturnAraCoreResultValue());

    auto retValue = pRuntimeKeyContainer->CopyElement(destRes.Value(), srcRes.Value());
    ASSERT_TRUE(retValue.HasValue());
    ASSERT_TRUE(MatchCryptoContainerProps(
        pRuntimeKeyContainer->m_ResourceTable[*destRes].contentProps.ContainerProps,
        pRuntimeKeyContainer->m_ResourceTable[*srcRes].contentProps.ContainerProps));
}

TEST_F(RuntimeKeyContainer_UT, CopyElement_CopyFromRuntimeHandleFailed)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillRepeatedly(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillRepeatedly(Return(ara::core::Result<void>{}));

    auto destRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    auto srcRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(destRes.HasValue());
    ASSERT_TRUE(srcRes.HasValue());

    EXPECT_CALL(*pRuntimeManager, GetContainerInfo())
        .WillOnce(ReturnAraCoreResultValue(dummyMaterialInfo));

    EXPECT_CALL(*pDeploymentManager,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>()))
        .WillOnce(ReturnAraCoreResultValue(true));

    EXPECT_CALL(*pRuntimeManager, CopyFromRuntimeHandle(_, _))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kInsufficientCapacity));

    auto retValue = pRuntimeKeyContainer->CopyElement(destRes.Value(), srcRes.Value());

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
}

TEST_F(RuntimeKeyContainer_UT, CopyElement_InCompatibleDeployment)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillRepeatedly(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillRepeatedly(Return(ara::core::Result<void>{}));

    auto destRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    auto srcRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(destRes.HasValue());
    ASSERT_TRUE(srcRes.HasValue());

    EXPECT_CALL(*pRuntimeManager, GetContainerInfo())
        .WillOnce(ReturnAraCoreResultValue(dummyMaterialInfo));

    EXPECT_CALL(*pDeploymentManager,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>()))
        .WillOnce(ReturnAraCoreResultValue(false));

    auto retValue = pRuntimeKeyContainer->CopyElement(destRes.Value(), srcRes.Value());

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kUsageViolation);
}

TEST_F(RuntimeKeyContainer_UT, CopyElement_DeploymentCompatibilityFailed)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillRepeatedly(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillRepeatedly(Return(ara::core::Result<void>{}));

    auto destRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    auto srcRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(destRes.HasValue());
    ASSERT_TRUE(srcRes.HasValue());

    EXPECT_CALL(*pRuntimeManager, GetContainerInfo())
        .WillOnce(ReturnAraCoreResultValue(dummyMaterialInfo));

    EXPECT_CALL(*pDeploymentManager,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>()))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kInsufficientCapacity));

    auto retValue = pRuntimeKeyContainer->CopyElement(destRes.Value(), srcRes.Value());

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
}

TEST_F(RuntimeKeyContainer_UT, CopyElement_InvalidSourceDataHandler)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillRepeatedly(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillRepeatedly(Return(ara::core::Result<void>{}));

    auto destRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    auto srcRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(destRes.HasValue());
    ASSERT_TRUE(srcRes.HasValue());
    pRuntimeKeyContainer->m_ResourceTable[srcRes.Value()].dataHandler = nullptr;

    auto retValue = pRuntimeKeyContainer->CopyElement(destRes.Value(), srcRes.Value());

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, CopyElement_InvalidDestinationDataHandler)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillRepeatedly(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillRepeatedly(Return(ara::core::Result<void>{}));

    auto destRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    auto srcRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(destRes.HasValue());
    ASSERT_TRUE(srcRes.HasValue());
    pRuntimeKeyContainer->m_ResourceTable[destRes.Value()].dataHandler = nullptr;

    auto retValue = pRuntimeKeyContainer->CopyElement(destRes.Value(), srcRes.Value());

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, CopyElement_DestinationObject_ReadOnly)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillRepeatedly(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillRepeatedly(Return(ara::core::Result<void>{}));

    auto destRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    auto srcRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(destRes.HasValue());
    ASSERT_TRUE(srcRes.HasValue());
    pRuntimeKeyContainer->MarkElementReadOnly(*destRes);

    auto retValue = pRuntimeKeyContainer->CopyElement(destRes.Value(), srcRes.Value());

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, CopyElement_NotAllocatedSourceObject)
{
    size_t len = 30;
    ResourceId resourceId = 100;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillRepeatedly(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillRepeatedly(Return(ara::core::Result<void>{}));

    auto destRes = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(destRes.HasValue());

    auto retValue = pRuntimeKeyContainer->CopyElement(destRes.Value(), resourceId);

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, Clear_Resouceid_Failure)
{
    ResourceId resourceId = 100;

    auto ret = pRuntimeKeyContainer->Clear(resourceId);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, Clear_SUCCESS)
{
    size_t len = 30;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType Props{};

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());

    EXPECT_CALL(*pRuntimeManager, ClearRuntimeHandle()).WillOnce(Return(ara::core::Result<void>{}));

    auto ret = pRuntimeKeyContainer->Clear(retVal.Value());
    ASSERT_TRUE(ret.HasValue());
    ASSERT_TRUE(
        MatchCryptoContentProps(pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].contentProps,
                                Props));
}

TEST_F(RuntimeKeyContainer_UT, Clear_readOnly_TRUE)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());
    auto ret = pRuntimeKeyContainer->Clear(retVal.Value());
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kContentRestrictions);
}

TEST_F(RuntimeKeyContainer_UT, MarkElementReadOnly_Resouceid_Failure)
{
    ResourceId resourceId = 102;
    auto retVal = pRuntimeKeyContainer->MarkElementReadOnly(resourceId);
    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, MarkElementReadOnly_SUCCESS)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    auto ret = pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    ASSERT_TRUE(ret.HasValue());
    ASSERT_TRUE(pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].readOnly);
}

TEST_F(RuntimeKeyContainer_UT, IsElementReadOnly_Resouceid_Failure)
{
    ResourceId resourceId = 103;

    auto retVal = pRuntimeKeyContainer->IsElementReadOnly(resourceId);

    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, IsElementReadOnly_ReadOnlyObject)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    auto retValue = pRuntimeKeyContainer->IsElementReadOnly(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    ASSERT_TRUE(retValue.Value());
    ASSERT_EQ(retValue.Value(), pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].readOnly);
}

TEST_F(RuntimeKeyContainer_UT, IsElementReadOnly_ReadWriteObject)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());

    auto retValue = pRuntimeKeyContainer->IsElementReadOnly(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    ASSERT_FALSE(retValue.Value());
    ASSERT_EQ(retValue.Value(), pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].readOnly);
}

TEST_F(RuntimeKeyContainer_UT, IncrementRefCount_Resouceid_Failure)
{
    ResourceId resourceId = 104;
    auto retVal = pRuntimeKeyContainer->IncrementRefCount(resourceId);
    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, IncrementRefCount_SUCCESS)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());
    pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].refCount = 2;

    auto ret = pRuntimeKeyContainer->IncrementRefCount(retVal.Value());
    ASSERT_TRUE(ret.HasValue());
    ASSERT_EQ(pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].refCount, 3);
}

TEST_F(RuntimeKeyContainer_UT, DecrementRefCount_Resouceid_Failure)
{
    ResourceId resourceId = 105;
    auto retVal = pRuntimeKeyContainer->DecrementRefCount(resourceId);
    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, DecrementRefCount_SUCCESS)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());
    pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].refCount = 2;

    auto ret = pRuntimeKeyContainer->DecrementRefCount(retVal.Value());

    ASSERT_TRUE(ret.HasValue());
    ASSERT_EQ(pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].refCount, 1);
}

TEST_F(RuntimeKeyContainer_UT, DecrementRefCount_DeleteResourceId)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());
    pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].refCount = 1;

    EXPECT_CALL(*pRuntimeManager, ClearRuntimeHandle()).WillOnce(ReturnAraCoreResultValue());

    auto ret = pRuntimeKeyContainer->DecrementRefCount(retVal.Value());

    ASSERT_TRUE(ret.HasValue());
    auto res = pRuntimeKeyContainer->m_ResourceTable.find(retVal.Value());
    ASSERT_TRUE((res == pRuntimeKeyContainer->m_ResourceTable.end()));
}

TEST_F(RuntimeKeyContainer_UT, DecrementRefCount_Invalid_Reference)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());
    auto iter = pRuntimeKeyContainer->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.refCount = 0;

    auto ret = pRuntimeKeyContainer->DecrementRefCount(retVal.Value());
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(RuntimeKeyContainer_UT, GetPayloadCapacity_Resouceid_Failure)
{
    ResourceId resourceId = 106;

    auto retVal = pRuntimeKeyContainer->GetPayloadCapacity(resourceId);

    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kInvalidArgument);
}

TEST_F(RuntimeKeyContainer_UT, GetPayloadCapacity_SUCCESS)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());
    EXPECT_CALL(*pRuntimeManager, GetCapacityOfRuntimeHandle())
        .WillOnce(ReturnAraCoreResultValue(len));

    auto retValue = pRuntimeKeyContainer->GetPayloadCapacity(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    ASSERT_EQ(retValue.Value(), len);
}

TEST_F(RuntimeKeyContainer_UT, GetPayloadCapacity_InvalidDataHandler)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = pRuntimeKeyContainer->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.dataHandler = nullptr;

    auto retValue = pRuntimeKeyContainer->GetPayloadCapacity(retVal.Value());

    ASSERT_FALSE(retValue.HasValue());
    ASSERT_EQ(retValue.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, IsElementEmpty_Resouceid_Failure)
{
    ResourceId resourceId = 107;

    auto retVal = pRuntimeKeyContainer->IsElementEmpty(resourceId);

    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, IsElementEmpty_SUCCESS)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    EXPECT_CALL(*pRuntimeManager, GetCapacityOfRuntimeHandle())
        .WillOnce(ReturnAraCoreResultValue(len));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());

    auto retValue = pRuntimeKeyContainer->IsElementEmpty(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    ASSERT_TRUE(retValue.Value());
}

TEST_F(RuntimeKeyContainer_UT, IsElementEmpty_EmptyKeyMaterial)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = pRuntimeKeyContainer->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.dataHandler = nullptr;

    auto retValue = pRuntimeKeyContainer->IsElementEmpty(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    ASSERT_TRUE(retValue.Value());
}

TEST_F(RuntimeKeyContainer_UT, IsElementEmpty_NonEmpty_KeyMaterial)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = pRuntimeKeyContainer->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.contentProps.mObjectSize = 10;

    EXPECT_CALL(*pRuntimeManager, GetCapacityOfRuntimeHandle())
        .WillOnce(ReturnAraCoreResultValue(len));

    auto retValue = pRuntimeKeyContainer->IsElementEmpty(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    ASSERT_FALSE(retValue.Value());
}

TEST_F(RuntimeKeyContainer_UT, GetContentProps_Resouceid_Failure)
{
    ResourceId resourceId = 108;

    auto retVal = pRuntimeKeyContainer->GetContentProps(resourceId);

    ASSERT_FALSE(retVal.HasValue());
    ASSERT_EQ(retVal.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, GetContentProps_SUCCESS)
{
    size_t len = 30;
    const std::uint8_t dummyKeyData[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*pRuntimeManager, GetDataInfo())
        .WillOnce(ReturnAraCoreResultValue(dummyMaterialInfo));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    EXPECT_CALL(*pDeploymentManager,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>()))
        .WillOnce(ReturnAraCoreResultValue(true));

    auto res = pRuntimeKeyContainer->SetKeyObjectData(retVal.Value(), dummyContentProps, dummyKeyData, sizeof(dummyKeyData));
    ASSERT_TRUE(res.HasValue()) << res.Error().Message();

    auto retValue = pRuntimeKeyContainer->GetContentProps(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    ASSERT_TRUE(MatchCryptoContentProps(retValue.Value(), dummyContentProps));
}

TEST_F(RuntimeKeyContainer_UT, GetCryptoObject)
{
    size_t len = 30;
    const std::uint8_t dummyKeyData[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    EXPECT_CALL(*pDeploymentManager,
                CheckCryptoDeploymentCompatibility(
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>(),
                    An<const ksp::IKeyStorageProvider::CryptoObjectContainerProps&>()))
        .WillOnce(ReturnAraCoreResultValue(true));

    auto res = pRuntimeKeyContainer->SetKeyObjectData(retVal.Value(),
                                                        dummyContentProps,
                                                        dummyKeyData, sizeof(dummyKeyData));
    ASSERT_TRUE(res.HasValue()) << res.Error().Message();

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    EXPECT_CALL(*pRuntimeManager, GetDataFromRuntimeHandle())
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoMaterialData));

    EXPECT_CALL(*pRuntimeManager, GetDataInfo())
        .WillOnce(ReturnAraCoreResultValue(dummyMaterialInfo));

    auto ret = pRuntimeKeyContainer->GetCryptoObject(retVal.Value());
    ASSERT_TRUE(ret.HasValue());
    ASSERT_TRUE(MatchCryptoObject(ret.Value(), dummyCryptoObject));
}

TEST_F(RuntimeKeyContainer_UT, GetCryptoObject_GetDataInfoFailed)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    EXPECT_CALL(*pRuntimeManager, GetDataFromRuntimeHandle())
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoMaterialData));

    EXPECT_CALL(*pRuntimeManager, GetDataInfo())
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kEmptyContainer));

    auto ret = pRuntimeKeyContainer->GetCryptoObject(retVal.Value());

    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(RuntimeKeyContainer_UT, GetCryptoObject_GetDataFromRuntimeHandleFailed)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    EXPECT_CALL(*pRuntimeManager, GetDataFromRuntimeHandle())
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kEmptyContainer));

    auto ret = pRuntimeKeyContainer->GetCryptoObject(retVal.Value());
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(RuntimeKeyContainer_UT, GetCryptoObject_InvalidDataHandler)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    auto res = pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].dataHandler = nullptr;

    auto ret = pRuntimeKeyContainer->GetCryptoObject(retVal.Value());
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, GetCryptoObject_ReadWriteObject)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));

    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    auto ret = pRuntimeKeyContainer->GetCryptoObject(retVal.Value());
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kBusyResource);
}

TEST_F(RuntimeKeyContainer_UT, GettingAFreeResourceIdFromTheFreedIdsList)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));
    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);

    ASSERT_TRUE(retVal.HasValue());

    EXPECT_CALL(*pRuntimeManager, ClearRuntimeHandle()).WillOnce(Return(ara::core::Result<void>{}));

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    pRuntimeKeyContainer->DecrementRefCount(retVal.Value());

    auto retVal_1 = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal_1.HasValue());
    // The two ResourceIds shall be the same since we are keeping track of the freed ResourceId
    // and assgining it in the next AllocateElement request.
    ASSERT_EQ(retVal, retVal_1);

    EXPECT_CALL(*pRuntimeManager, ClearRuntimeHandle()).WillOnce(Return(ara::core::Result<void>{}));

    pRuntimeKeyContainer->DecrementRefCount(retVal.Value());
}

TEST_F(RuntimeKeyContainer_UT, GetCryptoObject_NotFoundObject)
{
    ResourceId resourceId = 108;

    auto ret = pRuntimeKeyContainer->GetCryptoObject(resourceId);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, ImportData)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    EXPECT_CALL(*pRuntimeManager, ImportToRuntimeHandle(MatchesCryptoObject(dummyCryptoObject)))
        .WillOnce(ReturnAraCoreResultValue());

    auto ret = pRuntimeKeyContainer->ImportData(retVal.Value(), dummyCryptoObject);
    ASSERT_TRUE(ret.HasValue());
    ASSERT_TRUE(
        MatchCryptoContentProps(pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].contentProps,
                                dummyCryptoObject.Props));
}

TEST_F(RuntimeKeyContainer_UT, ImportData_ReadOnlyObject)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    auto ret = pRuntimeKeyContainer->ImportData(retVal.Value(), dummyCryptoObject);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kUsageViolation);
}

TEST_F(RuntimeKeyContainer_UT, ImportData_ImportToRuntimeHandleFailed)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    EXPECT_CALL(*pRuntimeManager, ImportToRuntimeHandle(MatchesCryptoObject(dummyCryptoObject)))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kInsufficientCapacity));

    auto ret = pRuntimeKeyContainer->ImportData(retVal.Value(), dummyCryptoObject);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
}

TEST_F(RuntimeKeyContainer_UT, ImportData_InvalidDataHandler)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    auto res = pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].dataHandler = nullptr;

    auto ret = pRuntimeKeyContainer->ImportData(retVal.Value(), dummyCryptoObject);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, ImportData_NotAllocatedResource)
{
    ResourceId resourceId = 100;

    auto ret = pRuntimeKeyContainer->ImportData(resourceId, dummyCryptoObject);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, GetExportData)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    EXPECT_CALL(*pRuntimeManager, GetExportDataFromRuntimeHandle(_))
        .WillOnce(DoAll(SetArgReferee<0>(dummyCryptoObject), ReturnAraCoreResultValue()));

    auto ret = pRuntimeKeyContainer->GetExportData(retVal.Value());
    ASSERT_TRUE(ret.HasValue());
    EXPECT_TRUE(MatchCryptoObject(ret.Value(), dummyCryptoObject));
}

TEST_F(RuntimeKeyContainer_UT, GetExportData_GetExportDataFromRuntimeHandleFailed)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    EXPECT_CALL(*pRuntimeManager, GetExportDataFromRuntimeHandle(_))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kInsufficientCapacity));

    auto ret = pRuntimeKeyContainer->GetExportData(retVal.Value());

    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
}

TEST_F(RuntimeKeyContainer_UT, GetExportData_InvalidDataHandler)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());
    pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].dataHandler = nullptr;

    auto ret = pRuntimeKeyContainer->GetExportData(retVal.Value());

    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, GetExportData_ReadWriteObject)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    auto ret = pRuntimeKeyContainer->GetExportData(retVal.Value());

    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kBusyResource);
}

TEST_F(RuntimeKeyContainer_UT, GetExportData_NotAllocatedObject)
{
    ResourceId resourceId = 100;

    auto ret = pRuntimeKeyContainer->GetExportData(resourceId);

    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, GetPlainTextData)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    EXPECT_CALL(*pRuntimeManager, GetPlainTextDataFromRuntimeHandle(_))
        .WillOnce(DoAll(SetArgReferee<0>(dummyCryptoObject), ReturnAraCoreResultValue()));

    auto ret = pRuntimeKeyContainer->GetPlainTextData(retVal.Value());

    ASSERT_TRUE(ret.HasValue());
    ASSERT_TRUE(MatchCryptoObject(ret.Value(), dummyCryptoObject));
}

TEST_F(RuntimeKeyContainer_UT, GetPlainTextData_GetPlainTextDataFromRuntimeHandleFailed)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    EXPECT_CALL(*pRuntimeManager, GetPlainTextDataFromRuntimeHandle(_))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kInsufficientCapacity));

    auto ret = pRuntimeKeyContainer->GetPlainTextData(retVal.Value());
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
}

TEST_F(RuntimeKeyContainer_UT, GetPlainTextData_InvalidDataHandler)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->MarkElementReadOnly(retVal.Value());

    pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].dataHandler = nullptr;

    auto ret = pRuntimeKeyContainer->GetPlainTextData(retVal.Value());

    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, GetPlainTextData_RWObject)
{
    size_t len = 30;

    EXPECT_CALL(*pDeploymentManager,
                GetRuntimeKeyDeploymentManager(MatchContainerProps(dummyMaterialInfo)))
        .WillOnce(ReturnAraCoreResultValue(pRuntimeManager));
    EXPECT_CALL(*pRuntimeManager,
                AllocateRuntimeHandle(MatchContainerProps(dummyMaterialInfo), len))
        .WillOnce(Return(ara::core::Result<void>{}));

    auto retVal = pRuntimeKeyContainer->AllocateElement(dummyMaterialInfo, len);
    ASSERT_TRUE(retVal.HasValue());

    pRuntimeKeyContainer->m_ResourceTable[retVal.Value()].dataHandler = nullptr;

    auto ret = pRuntimeKeyContainer->GetPlainTextData(retVal.Value());

    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kBusyResource);
}

TEST_F(RuntimeKeyContainer_UT, GetPlainTextData_NotAllocatedObject)
{
    ResourceId resourceId = 100;

    auto ret = pRuntimeKeyContainer->GetPlainTextData(resourceId);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(RuntimeKeyContainer_UT, InvalidResourceId)
{
    constexpr ResourceId invalidId{0};

    // DuplicateElement
    {
        const auto res = pRuntimeKeyContainer->DuplicateElement(invalidId, true);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();
    }

    // GetData
    {
        const auto res = pRuntimeKeyContainer->GetData(invalidId);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();
    }

    // FindPublicKey
    {
        const auto res = pRuntimeKeyContainer->FindPublicKey(invalidId);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();
    }

    // SetKeyObjectData
    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType props{};
        const auto res = pRuntimeKeyContainer->SetKeyObjectData(invalidId, props, nullptr, 0);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();
    }

    // CopyElement
    {
        auto res = pRuntimeKeyContainer->CopyElement(invalidId, 42);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();

        res = pRuntimeKeyContainer->CopyElement(42, invalidId);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();
    }

    // Clear
    {
        const auto res = pRuntimeKeyContainer->Clear(invalidId);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();
    }

    // MarkElementReadOnly
    {
        const auto res = pRuntimeKeyContainer->MarkElementReadOnly(invalidId);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();
    }

    // IsElementReadOnly
    {
        const auto res = pRuntimeKeyContainer->IsElementReadOnly(invalidId);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();
    }

    // IncrementRefCount
    {
        const auto res = pRuntimeKeyContainer->IncrementRefCount(invalidId);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();
    }

    // DecrementRefCount
    {
        const auto res = pRuntimeKeyContainer->DecrementRefCount(invalidId);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();
    }

    // GetPayloadCapacity
    {
        const auto res = pRuntimeKeyContainer->GetPayloadCapacity(invalidId);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();
    }

    // IsElementEmpty
    {
        const auto res = pRuntimeKeyContainer->IsElementEmpty(invalidId);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();
    }

    // GetContentProps
    {
        const auto res = pRuntimeKeyContainer->GetContentProps(invalidId);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
            << res.Error().Message();
    }
}

} // namespace test
} // namespace crypto
} // namespace svc
