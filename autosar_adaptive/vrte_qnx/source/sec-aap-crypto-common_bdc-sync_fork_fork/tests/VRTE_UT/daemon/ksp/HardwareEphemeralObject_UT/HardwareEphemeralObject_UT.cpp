//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "AraCoreResultHelper.hpp"
#include "CryptoLog.hpp"
#include "MockEphemeralKeyStorage.hpp"
#include "MockHardwareEphemeralObjectManager.hpp"
#include "ksp/deployment/HardwareEphemeralObject.hpp"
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
using namespace svc::crypto::ksp;
using namespace ara::crypto;
using ::testing::An;
using namespace svc::crypto::test;

MATCHER_P(MatchContainerProps, expectedValue, "")
{
    return ((arg.DeploymentType == expectedValue.DeploymentType) &&
            (arg.Format == expectedValue.Format) &&
            (arg.TargetProvider == expectedValue.TargetProvider));
}

/// @brief Unit Test of class HardwareEphemeralObject
///
/// @defgroup HardwareEphemeralObject_Unit_Test HardwareEphemeralObject Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: HardwareEphemeralObject Unit Test
///      :id: TS_UNIT_HARDWAREEPHEMERALOBJECT
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_HARDWAREEPHEMERALOBJECT
///
///      **Test Scope**
///
///      | Verify the behaviour of HardwareEphemeralObject. This tests all elements and methods of
///      the class.
///
///      **Test Design**
///
///      Google test with interfaces for class HardwareEphemeralObject.
///
///      **Test Result Overview**
///
///      | Zero failed tests.
///
/// @endverbatim
class HardwareEphemeralObject_UT : public ::testing::Test
{
public:
    HardwareEphemeralObject* hardwareEphemeralObject;
    HardwareEphemeralObject_UT()
    {
        hardwareEphemeralObject = new HardwareEphemeralObject();
        // hardwareEphemeralObject.mAuxiliaryDataManager =
        // HardwareEphemeralObjectManager::GetInstance();
    }
    virtual ~HardwareEphemeralObject_UT()
    {
        delete hardwareEphemeralObject;
    }

protected:
    std::shared_ptr<NiceMock<MockHardwareEphemeralObjectManager>> heoM;
    std::shared_ptr<NiceMock<svc::crypto::providers::test::MockEphemeralKeyStorage>> hekS;
    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo{
        ksp::KeyDeploymentType::RT_HARDWARE,
        ksp::CryptoMaterialEncodingFormat::RAW,
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER};

    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo1{
        ksp::KeyDeploymentType::FILESYSTEM,
        ksp::CryptoMaterialEncodingFormat::RAW,
        ara::crypto::ipc::crypto_providers::DUMMY_CP};

    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo2{
        ksp::KeyDeploymentType::MEMORY,
        ksp::CryptoMaterialEncodingFormat::RAW,
        ara::crypto::ipc::crypto_providers::DUMMY_CP};

    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo3{
        ksp::KeyDeploymentType::RT_HARDWARE,
        ksp::CryptoMaterialEncodingFormat::CUSTOM,
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER};

    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo4{
        ksp::KeyDeploymentType::FILESYSTEM,
        ksp::CryptoMaterialEncodingFormat::CUSTOM,
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER};

    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo6{
        ksp::KeyDeploymentType::RT_HARDWARE,
        ksp::CryptoMaterialEncodingFormat::RAW,
        ara::crypto::ipc::crypto_providers::DUMMY_CP};

    const std::uint8_t dummyBytes[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    ksp::IKeyStorageProvider::CryptoMaterialDataType crypObjData;
    virtual void SetUp()
    {
        heoM = std::make_shared<NiceMock<MockHardwareEphemeralObjectManager>>();
        hekS = std::make_shared<NiceMock<svc::crypto::providers::test::MockEphemeralKeyStorage>>();
    }
};

TEST_F(HardwareEphemeralObject_UT, AllocateRuntimeHandle_Success)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    ASSERT_EQ(hardwareEphemeralObject->GetCapacityOfRuntimeHandle().Value(), 10);

    auto propsRes = hardwareEphemeralObject->GetContainerInfo();
    ASSERT_THAT(propsRes.Value(), MatchContainerProps(dummyMaterialInfo));

    propsRes = hardwareEphemeralObject->GetDataInfo();
    ASSERT_THAT(propsRes.Value(), MatchContainerProps(dummyMaterialInfo));

    auto dataRes = hardwareEphemeralObject->GetDataFromRuntimeHandle();
    ASSERT_FALSE(dataRes.HasValue());
    ASSERT_EQ(dataRes.Error(), CryptoErrc::kEmptyContainer);
}

TEST_F(HardwareEphemeralObject_UT, AllocateRuntimeHandle_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, SIZE_MAX);
    ASSERT_FALSE(allocateRes.HasValue());
    ASSERT_EQ(allocateRes.Error(), CryptoErrc::kInsufficientResource);
}

TEST_F(HardwareEphemeralObject_UT, ClearRuntimeHandle_Failure)
{
    auto clearRes = hardwareEphemeralObject->ClearRuntimeHandle();
    ASSERT_TRUE(clearRes.HasValue());
}

TEST_F(HardwareEphemeralObject_UT, GetPlainTextDataFromRuntimeHandle_Success)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;

    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());
    IRuntimeObject::RuntimeObjectType plaintTextData;
    auto ret1 = hardwareEphemeralObject->GetPlainTextDataFromRuntimeHandle(plaintTextData);
    ASSERT_TRUE(ret1.HasValue());
    ASSERT_THAT(plaintTextData.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo));
    ASSERT_EQ(plaintTextData.Data, rtdata.Data);

    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
                dummyMaterialInfo)));
    auto propsRes = hardwareEphemeralObject->GetDataInfo();
    ASSERT_THAT(propsRes.Value(), MatchContainerProps(dummyMaterialInfo));
}

TEST_F(HardwareEphemeralObject_UT, GetPlainTextDataFromRuntimeHandle_customFormat_Success)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo3, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo3;

    ksp::IKeyStorageProvider::CryptoObject ephCrypObj;
    ksp::IKeyStorageProvider::CryptoObject oplainTextData;
    const ksp::IKeyStorageProvider::CryptoObject islotData{ephCrypObj};
    oplainTextData.Props.ContainerProps = dummyMaterialInfo3;
    oplainTextData.Data = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    EXPECT_CALL(*heoM, GetDataHandler(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromValue(
                runHandler)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultValue(crypObjData));
    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
                dummyMaterialInfo3)));
    EXPECT_CALL(*hekS,
        GetPlainTextKey(_))
        .WillOnce(
            Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(oplainTextData)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());
    IRuntimeObject::RuntimeObjectType plaintTextData;
    auto ret1 = hardwareEphemeralObject->GetPlainTextDataFromRuntimeHandle(plaintTextData);
    ASSERT_TRUE(ret1.HasValue());
    ASSERT_THAT(plaintTextData.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo3));
    ASSERT_EQ(plaintTextData.Data, rtdata.Data);
}

TEST_F(HardwareEphemeralObject_UT,
       GetPlainTextDataFromRuntimeHandle_customFormat_errManagerGetPlainTextKey_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo3, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo3;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    EXPECT_CALL(*heoM, GetDataHandler(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromValue(
                runHandler)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultValue(crypObjData));
    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
                dummyMaterialInfo3)));
    EXPECT_CALL(
        *hekS,
        GetPlainTextKey(_))
        .WillOnce(
            Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(CryptoErrc::kLogicFault)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());
    IRuntimeObject::RuntimeObjectType plaintTextData;
    auto ret1 = hardwareEphemeralObject->GetPlainTextDataFromRuntimeHandle(plaintTextData);
    ASSERT_FALSE(ret1.HasValue());
    ASSERT_EQ(ret1.Error(), ara::core::Result<void>::FromError(CryptoErrc::kLogicFault));
}

TEST_F(HardwareEphemeralObject_UT,
       GetPlainTextDataFromRuntimeHandle_customFormat_errManagerGetDataInfo_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo3, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo3;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    EXPECT_CALL(*heoM, GetDataHandler(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromValue(
                runHandler)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultValue(crypObjData));
    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromError(
                CryptoErrc::kEmptyContainer)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());
    IRuntimeObject::RuntimeObjectType plaintTextData;
    auto ret1 = hardwareEphemeralObject->GetPlainTextDataFromRuntimeHandle(plaintTextData);
    ASSERT_FALSE(ret1.HasValue());
    ASSERT_EQ(ret1.Error(), ara::core::Result<void>::FromError(CryptoErrc::kEmptyContainer));

    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromError(
                CryptoErrc::kEmptyContainer)));
    auto propsRes = hardwareEphemeralObject->GetDataInfo();
    ASSERT_FALSE(propsRes.HasValue());
}

TEST_F(HardwareEphemeralObject_UT,
       GetPlainTextDataFromRuntimeHandle_customFormat_errManagerGetData_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo3, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo3;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    EXPECT_CALL(*heoM, GetDataHandler(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromValue(
                runHandler)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultError(CryptoErrc::kEmptyContainer));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());
    IRuntimeObject::RuntimeObjectType plaintTextData;
    auto ret1 = hardwareEphemeralObject->GetPlainTextDataFromRuntimeHandle(plaintTextData);
    ASSERT_FALSE(ret1.HasValue());
    ASSERT_EQ(ret1.Error(), ara::core::Result<void>::FromError(CryptoErrc::kEmptyContainer));
}

TEST_F(HardwareEphemeralObject_UT,
       GetPlainTextDataFromRuntimeHandle_customFormat_errManagerGetDataHandler_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo3, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo3;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    EXPECT_CALL(*heoM, GetDataHandler(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromError(
                CryptoErrc::kEmptyContainer)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());
    IRuntimeObject::RuntimeObjectType plaintTextData;
    auto ret1 = hardwareEphemeralObject->GetPlainTextDataFromRuntimeHandle(plaintTextData);
    ASSERT_FALSE(ret1.HasValue());
    ASSERT_EQ(ret1.Error(), ara::core::Result<void>::FromError(CryptoErrc::kEmptyContainer));
}

TEST_F(HardwareEphemeralObject_UT, GetPlainTextDataFromRuntimeHandle_invalidRuntimeHandle_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _))
        .WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_)).WillOnce(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromError(
                CryptoErrc::kInvalidArgument)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_FALSE(setDataRes.HasValue());
    ASSERT_EQ(setDataRes.Error(), ara::core::Result<void>::FromError(CryptoErrc::kInvalidArgument));
    IRuntimeObject::RuntimeObjectType plaintTextData;
    auto ret1 = hardwareEphemeralObject->GetPlainTextDataFromRuntimeHandle(plaintTextData);
    ASSERT_FALSE(ret1.HasValue());
    ASSERT_EQ(ret1.Error(), ara::core::Result<void>::FromError(CryptoErrc::kEmptyContainer));
}

TEST_F(HardwareEphemeralObject_UT, SetDataInRuntimeHandle_errInsertHwData_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_)).WillOnce(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromError(
                CryptoErrc::kUnexpectedValue)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_FALSE(setDataRes.HasValue());
    ASSERT_EQ(setDataRes.Error(), ara::core::Result<void>::FromError(CryptoErrc::kUnexpectedValue));
}

TEST_F(HardwareEphemeralObject_UT, SetDataInRuntimeHandle_errEphemeralSlot_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _))
        .WillOnce(
            Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(
                CryptoErrc::kIncompatibleObject)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_FALSE(setDataRes.HasValue());
    ASSERT_EQ(setDataRes.Error(),
              ara::core::Result<void>::FromError(CryptoErrc::kIncompatibleObject));
}

TEST_F(HardwareEphemeralObject_UT, SetDataInRuntimeHandle_dataLargerThanContainer_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 9);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_FALSE(setDataRes.HasValue());
    ASSERT_EQ(setDataRes.Error(),
              ara::core::Result<void>::FromError(CryptoErrc::kInsufficientCapacity));
}

TEST_F(HardwareEphemeralObject_UT, SetDataInRuntimeHandle_unequalFormat_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo3;

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_FALSE(setDataRes.HasValue());
    ASSERT_EQ(setDataRes.Error(),
              ara::core::Result<void>::FromError(CryptoErrc::kIncompatibleObject));
}

TEST_F(HardwareEphemeralObject_UT, SetDataInRuntimeHandle_errEphemeralKeyManager_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromError(
                CryptoErrc::kLogicFault)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_FALSE(setDataRes.HasValue());
    ASSERT_EQ(setDataRes.Error(), ara::core::Result<void>::FromError(CryptoErrc::kLogicFault));
}

TEST_F(HardwareEphemeralObject_UT, DuplicateRuntimeHandle_contentSizeZero_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    auto duplicateHardware = hardwareEphemeralObject->DuplicateRuntimeHandle();
    ASSERT_FALSE(duplicateHardware.HasValue());
    ASSERT_EQ(duplicateHardware.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HardwareEphemeralObject_UT, DuplicateRuntimeHandle_Success)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;

    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    const IKeyStorageProvider::CryptoObjectData dataVec{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    ksp::IKeyStorageProvider::CryptoMaterialDataType dataSpan(dataVec.data(), dataVec.size());
    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultValue(dataSpan));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());

    auto duplicateHardware = hardwareEphemeralObject->DuplicateRuntimeHandle();
    ASSERT_TRUE(duplicateHardware.HasValue());

    auto outData = duplicateHardware.Value()->GetDataFromRuntimeHandle().Value();
    EXPECT_THAT(outData, ElementsAreArray(dummyBytes));
    ASSERT_EQ(outData.size(), 10);
}

TEST_F(HardwareEphemeralObject_UT, DuplicateRuntimeHandle_fromBasePointer_Success)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;

    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    const IKeyStorageProvider::CryptoObjectData dataVec{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(0U)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());

    auto duplicateHardware = hardwareEphemeralObject->DuplicateRuntimeHandle();
    ASSERT_TRUE(duplicateHardware.HasValue());

    auto outData = duplicateHardware.Value()->GetDataFromRuntimeHandle().Value();
    EXPECT_THAT(outData, ElementsAreArray(dummyBytes));
    ASSERT_EQ(outData.size(), 10);

    auto propsRes = hardwareEphemeralObject->GetDataInfo();
    ASSERT_THAT(propsRes.Value(), MatchContainerProps(dummyMaterialInfo));
}

TEST_F(HardwareEphemeralObject_UT, GetDataFromRuntimeHandle_errGetDataManager_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata;

    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultError(CryptoErrc::kEmptyContainer));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());

    auto duplicateHardware = hardwareEphemeralObject->DuplicateRuntimeHandle();
    ASSERT_TRUE(duplicateHardware.HasValue());

    auto outData = duplicateHardware.Value()->GetDataFromRuntimeHandle();
    ASSERT_FALSE(outData.HasValue());
    ASSERT_EQ(outData.Error(),
              ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                  CryptoErrc::kEmptyContainer));
}

TEST_F(HardwareEphemeralObject_UT, ImportToRuntimeHandle_errImportDataSize_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 9);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdata;

    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    auto importDataRes = hardwareEphemeralObject->ImportToRuntimeHandle(rtdata);
    ASSERT_FALSE(importDataRes.HasValue());
    ASSERT_EQ(importDataRes.Error(),
              ara::core::Result<void>::FromError(CryptoErrc::kInsufficientCapacity));
}

TEST_F(HardwareEphemeralObject_UT, ImportToRuntimeHandle_errFormatType_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo3;

    auto importDataRes = hardwareEphemeralObject->ImportToRuntimeHandle(rtdata);
    ASSERT_FALSE(importDataRes.HasValue());
    ASSERT_EQ(importDataRes.Error(),
              ara::core::Result<void>::FromError(CryptoErrc::kIncompatibleObject));
}

TEST_F(HardwareEphemeralObject_UT, ImportToRuntimeHandle_errUpdateContainer_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, ImportToEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromError(
                CryptoErrc::kUnexpectedValue)));

    auto importDataRes = hardwareEphemeralObject->ImportToRuntimeHandle(rtdata);
    ASSERT_FALSE(importDataRes.HasValue());
    ASSERT_EQ(importDataRes.Error(),
              ara::core::Result<void>::FromError(CryptoErrc::kUnexpectedValue));
}

TEST_F(HardwareEphemeralObject_UT, ImportToRuntimeHandle_Success)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, ImportToEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto importDataRes = hardwareEphemeralObject->ImportToRuntimeHandle(rtdata);
    ASSERT_TRUE(importDataRes.HasValue());
}

TEST_F(HardwareEphemeralObject_UT, GetExportToRuntimeHandle_noData_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType exrtdata;

    auto exportDataRes = hardwareEphemeralObject->GetExportDataFromRuntimeHandle(exrtdata);
    ASSERT_FALSE(exportDataRes.HasValue());
    ASSERT_EQ(exportDataRes.Error(),
              ara::core::Result<void>::FromError(CryptoErrc::kEmptyContainer));
}

TEST_F(HardwareEphemeralObject_UT, GetExportToRuntimeHandle_Success)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    ksp::IKeyStorageProvider::CryptoObject exephCrypObj;
    ksp::IKeyStorageProvider::CryptoObject oexplainTextData;
    const ksp::IKeyStorageProvider::CryptoObject islotData{exephCrypObj};
    oexplainTextData.Props.ContainerProps = dummyMaterialInfo;
    oexplainTextData.Data = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    IRuntimeObject::RuntimeObjectType exrtdata;

    EXPECT_CALL(*heoM, GetDataHandler(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromValue(
                runHandler)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultValue(crypObjData));
    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
                dummyMaterialInfo)));
    EXPECT_CALL(*hekS, ExportKey(_))
        .WillOnce(Return(ara::core::Result<svc::crypto::ksp::IKeyStorageProvider::CryptoObject>::FromValue(oexplainTextData)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());

    auto exportDataRes = hardwareEphemeralObject->GetExportDataFromRuntimeHandle(exrtdata);
    ASSERT_TRUE(exportDataRes.HasValue());
    ASSERT_EQ(exrtdata.Data, rtdata.Data);
    ASSERT_THAT(exrtdata.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo));
    ASSERT_THAT(rtdata.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo));
}

TEST_F(HardwareEphemeralObject_UT, GetExportToRuntimeHandle_notSameData_Success)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    ksp::IKeyStorageProvider::CryptoObject exephCrypObj;
    ksp::IKeyStorageProvider::CryptoObject oexplainTextData;
    const ksp::IKeyStorageProvider::CryptoObject islotData{exephCrypObj};
    oexplainTextData.Props.ContainerProps = dummyMaterialInfo;
    oexplainTextData.Data = {9, 8, 7, 3, 4, 5, 6, 7, 8, 9};

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    IRuntimeObject::RuntimeObjectType exrtdata;

    EXPECT_CALL(*heoM, GetDataHandler(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromValue(
                runHandler)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultValue(crypObjData));
    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
                dummyMaterialInfo)));
    EXPECT_CALL(*hekS,
                ExportKey(An<const svc::crypto::ksp::IKeyStorageProvider::CryptoObject&>()))
        .WillOnce(ReturnAraCoreResultValue(oexplainTextData));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());

    auto exportDataRes = hardwareEphemeralObject->GetExportDataFromRuntimeHandle(exrtdata);
    ASSERT_TRUE(exportDataRes.HasValue());
    ASSERT_NE(exrtdata.Data, rtdata.Data);
    ASSERT_THAT(exrtdata.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo));
    ASSERT_THAT(rtdata.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo));
}

TEST_F(HardwareEphemeralObject_UT, GetExportToRuntimeHandle_notSameContainer_Success)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    ksp::IKeyStorageProvider::CryptoObject exephCrypObj;
    ksp::IKeyStorageProvider::CryptoObject oexplainTextData;
    const ksp::IKeyStorageProvider::CryptoObject islotData{exephCrypObj};
    oexplainTextData.Props.ContainerProps = dummyMaterialInfo3;
    oexplainTextData.Data = {9, 8, 7, 3, 4, 5, 6, 7, 8, 9};

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    IRuntimeObject::RuntimeObjectType exrtdata;

    EXPECT_CALL(*heoM, GetDataHandler(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromValue(
                runHandler)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultValue(crypObjData));
    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
                dummyMaterialInfo))); // Slot data could be different?
    EXPECT_CALL(*hekS,
                ExportKey(An<const svc::crypto::ksp::IKeyStorageProvider::CryptoObject&>()))
        .WillOnce(ReturnAraCoreResultValue(oexplainTextData));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());

    auto exportDataRes = hardwareEphemeralObject->GetExportDataFromRuntimeHandle(exrtdata);
    ASSERT_TRUE(exportDataRes.HasValue());
    ASSERT_NE(exrtdata.Data, rtdata.Data);
    ASSERT_THAT(exrtdata.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo3));
    ASSERT_THAT(rtdata.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo));
}

TEST_F(HardwareEphemeralObject_UT, GetExportToRuntimeHandle_customFormat_fromImport_Success)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo3, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo3;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, ImportToEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto importDataRes = hardwareEphemeralObject->ImportToRuntimeHandle(rtdata);
    ASSERT_TRUE(importDataRes.HasValue());

    IRuntimeObject::RuntimeObjectType exrtdata;

    auto exportDataRes = hardwareEphemeralObject->GetExportDataFromRuntimeHandle(exrtdata);
    ASSERT_TRUE(exportDataRes.HasValue());
    ASSERT_EQ(exrtdata.Data, rtdata.Data);
    ASSERT_EQ(exrtdata.Props, rtdata.Props);
    ASSERT_THAT(exrtdata.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo3));
    ASSERT_THAT(rtdata.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo3));
}

TEST_F(HardwareEphemeralObject_UT, GetExportToRuntimeHandle_errGetDataHandler_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    IRuntimeObject::RuntimeObjectType exrtdata;

    EXPECT_CALL(*heoM, GetDataHandler(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromError(
                CryptoErrc::kUnexpectedValue)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());

    auto exportDataRes = hardwareEphemeralObject->GetExportDataFromRuntimeHandle(exrtdata);
    ASSERT_FALSE(exportDataRes.HasValue());
    ASSERT_EQ(exportDataRes.Error(),
              ara::core::Result<void>::FromError(CryptoErrc::kUnexpectedValue));
}

TEST_F(HardwareEphemeralObject_UT, GetExportToRuntimeHandle_errGetData_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    IRuntimeObject::RuntimeObjectType exrtdata;

    EXPECT_CALL(*heoM, GetDataHandler(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromValue(
                runHandler)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultError(CryptoErrc::kEmptyContainer));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());

    auto exportDataRes = hardwareEphemeralObject->GetExportDataFromRuntimeHandle(exrtdata);
    ASSERT_FALSE(exportDataRes.HasValue());
    ASSERT_EQ(exportDataRes.Error(),
              ara::core::Result<void>::FromError(CryptoErrc::kEmptyContainer));
}

TEST_F(HardwareEphemeralObject_UT, GetExportToRuntimeHandle_errGetDataInfo_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    IRuntimeObject::RuntimeObjectType exrtdata;

    EXPECT_CALL(*heoM, GetDataHandler(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromValue(
                runHandler)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultValue(crypObjData));
    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromError(
                CryptoErrc::kEmptyContainer)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());

    auto exportDataRes = hardwareEphemeralObject->GetExportDataFromRuntimeHandle(exrtdata);
    ASSERT_FALSE(exportDataRes.HasValue());
    ASSERT_EQ(exportDataRes.Error(),
              ara::core::Result<void>::FromError(CryptoErrc::kEmptyContainer));
}

TEST_F(HardwareEphemeralObject_UT, GetExportToRuntimeHandle_errEphemeralStorageExport_Failure)
{
    auto allocateRes = hardwareEphemeralObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + sizeof(dummyBytes));
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    IRuntimeObject::RuntimeObjectType exrtdata;

    EXPECT_CALL(*heoM, GetDataHandler(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromValue(
                runHandler)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultValue(crypObjData));
    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
                dummyMaterialInfo)));
    EXPECT_CALL(*hekS,
                ExportKey(An<const svc::crypto::ksp::IKeyStorageProvider::CryptoObject&>()))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(CryptoErrc::kResourceFault)));

    auto setDataRes = hardwareEphemeralObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());

    auto exportDataRes = hardwareEphemeralObject->GetExportDataFromRuntimeHandle(exrtdata);
    ASSERT_FALSE(exportDataRes.HasValue());
    ASSERT_EQ(exportDataRes.Error(),
              ara::core::Result<void>::FromError(CryptoErrc::kResourceFault));
}

TEST_F(HardwareEphemeralObject_UT, CopyFromRuntimeHandle_sameDeployment_Success)
{
    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectDest =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes = hardwareEphemeralObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectSource1 =
        std::make_shared<HardwareEphemeralObject>();
    allocateRes = hardwareEphemeralObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo, 100);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto setRes = hardwareEphemeralObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    auto copyRes =
        hardwareEphemeralObjectDest->CopyFromRuntimeHandle(hardwareEphemeralObjectSource1,
                                                           sourceProps);
    ASSERT_TRUE(copyRes);
}

TEST_F(HardwareEphemeralObject_UT, CopyFromRuntimeHandle_sourceContentDestContainerPropsMatch_Fail)
{
    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectDest =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes = hardwareEphemeralObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectSource1 =
        std::make_shared<HardwareEphemeralObject>();
    allocateRes = hardwareEphemeralObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo6, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo6;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo6;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto setRes = hardwareEphemeralObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    auto copyRes =
        hardwareEphemeralObjectDest->CopyFromRuntimeHandle(hardwareEphemeralObjectSource1,
                                                           sourceProps);
    ASSERT_FALSE(copyRes);
    ASSERT_EQ(copyRes.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
}

TEST_F(HardwareEphemeralObject_UT, CopyFromRuntimeHandle_sameDeployment_errDestSize_Failure)
{
    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectDest =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes = hardwareEphemeralObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 9);
    ASSERT_TRUE(allocateRes.HasValue());

    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectSource1 =
        std::make_shared<HardwareEphemeralObject>();
    allocateRes = hardwareEphemeralObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto setRes = hardwareEphemeralObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    auto copyRes =
        hardwareEphemeralObjectDest->CopyFromRuntimeHandle(hardwareEphemeralObjectSource1,
                                                           sourceProps);
    ASSERT_FALSE(copyRes);
    ASSERT_EQ(copyRes.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
}

TEST_F(HardwareEphemeralObject_UT, CopyFromRuntimeHandle_sameDeployment_differentContent_Failure)
{
    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectDest =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes = hardwareEphemeralObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo;

    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectSource2 =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes1 =
        hardwareEphemeralObjectSource2->AllocateRuntimeHandle(dummyMaterialInfo3, 10);
    ASSERT_TRUE(allocateRes1.HasValue());
    IRuntimeObject::RuntimeObjectType rtdata1;
    rtdata1.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata1.Props.ContainerProps = dummyMaterialInfo3;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto setRes1 = hardwareEphemeralObjectSource2->SetDataInRuntimeHandle(rtdata1);
    ASSERT_TRUE(setRes1.HasValue());

    auto copyRes1 =
        hardwareEphemeralObjectDest->CopyFromRuntimeHandle(hardwareEphemeralObjectSource2,
                                                           sourceProps);
    ASSERT_FALSE(copyRes1);
    ASSERT_EQ(copyRes1.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
}

TEST_F(HardwareEphemeralObject_UT, CopyFromRuntimeHandle_diffDeployment_Failure)
{
    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectDest =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes = hardwareEphemeralObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectSource1 =
        std::make_shared<HardwareEphemeralObject>();
    allocateRes = hardwareEphemeralObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo2, 100);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo2;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo2;
    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto setRes = hardwareEphemeralObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    auto copyRes =
        hardwareEphemeralObjectDest->CopyFromRuntimeHandle(hardwareEphemeralObjectSource1,
                                                           sourceProps);
    ASSERT_FALSE(copyRes);
    ASSERT_EQ(copyRes.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
}

TEST_F(
    HardwareEphemeralObject_UT,
    CopyFromRuntimeHandle_diffDeployment_diffSourceCont_noSourceData_errGetFormatRuHandle_Failure)
{
    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectDest =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes = hardwareEphemeralObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;

    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectSource1 =
        std::make_shared<HardwareEphemeralObject>();
    allocateRes = hardwareEphemeralObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo2, 100);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo2;

    auto copyRes =
        hardwareEphemeralObjectDest->CopyFromRuntimeHandle(hardwareEphemeralObjectSource1,
                                                           sourceProps);
    ASSERT_FALSE(copyRes);
    ASSERT_EQ(copyRes.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
}

TEST_F(
    HardwareEphemeralObject_UT,
    CopyFromRuntimeHandle_diffDeployment_diffSrcCont_errSrcMngrGetDataInfo_errGetFormatRntHandle_Failure)
{
    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectDest =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes = hardwareEphemeralObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;

    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectSource1 =
        std::make_shared<HardwareEphemeralObject>();
    allocateRes = hardwareEphemeralObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo2, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo2;

    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto setRes = hardwareEphemeralObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromError(
                CryptoErrc::kEmptyContainer)));

    auto copyRes =
        hardwareEphemeralObjectDest->CopyFromRuntimeHandle(hardwareEphemeralObjectSource1,
                                                           sourceProps);
    ASSERT_FALSE(copyRes);
    ASSERT_EQ(copyRes.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HardwareEphemeralObject_UT, CopyFromRuntimeHandle_diffDeployment_equalSrcDestCont_Success)
{
    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectDest =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes = hardwareEphemeralObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdataDest;
    const std::uint8_t dummyBytes2[10] = {0, 10, 20, 30, 40, 50, 60, 70, 80, 90};
    rtdataDest.Data.assign(dummyBytes2, dummyBytes2 + 10);
    rtdataDest.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;

    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillRepeatedly(Return(runHandler));
    EXPECT_CALL(*hekS, ImportToEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillRepeatedly(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto importDataRes = hardwareEphemeralObjectDest->ImportToRuntimeHandle(rtdataDest);
    ASSERT_TRUE(importDataRes.HasValue());

    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectSource1 =
        std::make_shared<HardwareEphemeralObject>();
    allocateRes = hardwareEphemeralObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo2, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo2;

    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillRepeatedly(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));

    auto setRes = hardwareEphemeralObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
                dummyMaterialInfo)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultValue(crypObjData));
    EXPECT_CALL(*heoM, GetDataHandler(_))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromValue(
                runHandler)));
    EXPECT_CALL(*hekS, CopyToEphemeralSlot(_, _, _)).WillRepeatedly(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));

    auto copyRes =
        hardwareEphemeralObjectDest->CopyFromRuntimeHandle(hardwareEphemeralObjectSource1,
                                                           sourceProps);
    ASSERT_TRUE(copyRes);
}

TEST_F(HardwareEphemeralObject_UT,
       CopyFromRuntimeHandle_diffDeployment_equalSrcDestCont_errSrcMngGetData_Failure)
{
    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectDest =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes = hardwareEphemeralObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdataDest;
    const std::uint8_t dummyBytes2[10] = {0, 10, 20, 30, 40, 50, 60, 70, 80, 90};
    rtdataDest.Data.assign(dummyBytes2, dummyBytes2 + 10);
    rtdataDest.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;

    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillRepeatedly(Return(runHandler));
    EXPECT_CALL(*hekS, ImportToEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillRepeatedly(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto importDataRes = hardwareEphemeralObjectDest->ImportToRuntimeHandle(rtdataDest);
    ASSERT_TRUE(importDataRes.HasValue());

    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectSource1 =
        std::make_shared<HardwareEphemeralObject>();
    allocateRes = hardwareEphemeralObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo2, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo2;

    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));

    auto setRes = hardwareEphemeralObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
                dummyMaterialInfo)));
    EXPECT_CALL(*heoM, GetData(_)).WillOnce(ReturnAraCoreResultError(CryptoErrc::kEmptyContainer));

    auto copyRes =
        hardwareEphemeralObjectDest->CopyFromRuntimeHandle(hardwareEphemeralObjectSource1,
                                                           sourceProps);
    ASSERT_FALSE(copyRes);
    ASSERT_EQ(copyRes.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HardwareEphemeralObject_UT,
       CopyFromRuntimeHandle_diffDeployment_notEqualSrcMngCont_errGetFormatRntHandle_Failure)
{
    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectDest =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes = hardwareEphemeralObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IRuntimeObject::RuntimeObjectType rtdataDest;
    const std::uint8_t dummyBytes2[10] = {0, 10, 20, 30, 40, 50, 60, 70, 80, 90};
    rtdataDest.Data.assign(dummyBytes2, dummyBytes2 + 10);
    rtdataDest.Props.ContainerProps = dummyMaterialInfo;

    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;

    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillRepeatedly(Return(runHandler));
    EXPECT_CALL(*hekS, ImportToEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillRepeatedly(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto importDataRes = hardwareEphemeralObjectDest->ImportToRuntimeHandle(rtdataDest);
    ASSERT_TRUE(importDataRes.HasValue());

    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectSource1 =
        std::make_shared<HardwareEphemeralObject>();
    allocateRes = hardwareEphemeralObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo2, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo2;

    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));

    auto setRes = hardwareEphemeralObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    EXPECT_CALL(*heoM, GetDataInfo(_))
        .WillOnce(Return(
            ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
                dummyMaterialInfo3)));

    auto copyRes =
        hardwareEphemeralObjectDest->CopyFromRuntimeHandle(hardwareEphemeralObjectSource1,
                                                           sourceProps);
    ASSERT_FALSE(copyRes);
    ASSERT_EQ(copyRes.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
}

TEST_F(HardwareEphemeralObject_UT, CopyFromRuntimeHandle_diffDeployment_customFormat_Success)
{
    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectDest =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes = hardwareEphemeralObjectDest->AllocateRuntimeHandle(dummyMaterialInfo3, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectSource1 =
        std::make_shared<HardwareEphemeralObject>();
    allocateRes = hardwareEphemeralObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo4, 100);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo4;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo4;
    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_))
        .WillOnce(Return(runHandler))
        .WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));
    EXPECT_CALL(*hekS, CopyToEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));

    auto setRes = hardwareEphemeralObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    auto copyRes =
        hardwareEphemeralObjectDest->CopyFromRuntimeHandle(hardwareEphemeralObjectSource1,
                                                           sourceProps);
    ASSERT_TRUE(copyRes);
}

TEST_F(HardwareEphemeralObject_UT,
       CopyFromRuntimeHandle_diffDeployment_customFormat_errGetFormatHandle_Failure)
{
    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectDest =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes = hardwareEphemeralObjectDest->AllocateRuntimeHandle(dummyMaterialInfo3, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectSource1 =
        std::make_shared<HardwareEphemeralObject>();
    allocateRes = hardwareEphemeralObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo4, 100);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo4;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo4;
    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_))
        .WillOnce(Return(runHandler))
        .WillOnce(
            Return(ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromError(
                CryptoErrc::kLogicFault)));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto setRes = hardwareEphemeralObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    auto copyRes =
        hardwareEphemeralObjectDest->CopyFromRuntimeHandle(hardwareEphemeralObjectSource1,
                                                           sourceProps);
    ASSERT_FALSE(copyRes);
    ASSERT_EQ(copyRes.Error(), ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareEphemeralObject_UT,
       CopyFromRuntimeHandle_diffDeployment_customFormat_errDestSize_Failure)
{
    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectDest =
        std::make_shared<HardwareEphemeralObject>();
    auto allocateRes = hardwareEphemeralObjectDest->AllocateRuntimeHandle(dummyMaterialInfo3, 9);
    ASSERT_TRUE(allocateRes.HasValue());

    std::shared_ptr<HardwareEphemeralObject> hardwareEphemeralObjectSource1 =
        std::make_shared<HardwareEphemeralObject>();
    allocateRes = hardwareEphemeralObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo4, 10);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo4;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo4;
    svc::crypto::ksp::deployment::test::MockHardwareEphemeralObjectManager::RuntimeHandlerSptr
        runHandler = hekS;
    EXPECT_CALL(*heoM, GetEphemeralKeyManager(_)).WillOnce(Return(runHandler));
    EXPECT_CALL(*hekS, CreateEphemeralSlot(_, _, _)).WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
    EXPECT_CALL(*heoM, DecrementReferenceCount(_))
        .WillRepeatedly(Return(ara::core::Result<void>{}));
    EXPECT_CALL(*heoM, InsertRuntimeHardwareData(_, _, _))
        .WillOnce(Return(
            ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromValue(1U)));

    auto setRes = hardwareEphemeralObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    auto copyRes =
        hardwareEphemeralObjectDest->CopyFromRuntimeHandle(hardwareEphemeralObjectSource1,
                                                           sourceProps);
    ASSERT_FALSE(copyRes);
    ASSERT_EQ(copyRes.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
}

} // namespace test
} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
