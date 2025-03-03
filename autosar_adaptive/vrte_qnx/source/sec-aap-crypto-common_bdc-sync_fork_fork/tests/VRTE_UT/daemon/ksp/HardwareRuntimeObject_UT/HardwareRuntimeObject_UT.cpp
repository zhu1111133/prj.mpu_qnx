//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "ksp/deployment/HardwareRuntimeObject.hpp"
#include "MockPersistentKeyStorage.hpp"
#include "MockCryptoProviderRegistry.hpp"
#include "MockProviderFactory.hpp"
#include "MockIRuntimeKeyContainer.hpp"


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
using namespace svc::crypto::providers::test;
using namespace svc::crypto::providers;
using namespace svc::crypto::ksp;

MATCHER_P(MatchContainerProps, expectedValue, "")
{
    return ((arg.DeploymentType == expectedValue.DeploymentType) &&
            (arg.Format == expectedValue.Format) &&
            (arg.TargetProvider == expectedValue.TargetProvider));
}
/// @brief Unit Test of class HardwareRuntimeObject
///
/// @defgroup HardwareRuntimeObject_Unit_Test HardwareRuntimeObject Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: HardwareRuntimeObject Unit Test
///      :id: TS_UNIT_HARDWARERUNTIMEOBJECT
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_HARDWARERUNTIMEOBJECT
///
///      **Test Scope**
///
///      | Verify the behaviour of HardwareRuntimeObject. This tests all elements and methods of the
///      class.
///
///      **Test Design**
///
///      Google test with interfaces for class HardwareRuntimeObject.
///
///      **Test Result Overview**
///
///      | Zero failed tests.
///
/// @endverbatim
class HardwareRuntimeObject_UT : public ::testing::Test
{
public:
    HardwareRuntimeObject* hardwareRuntimeObject;
    HardwareRuntimeObject_UT() :   mCryptoRegistry(
            static_cast<MockCryptoProviderRegistry&>(CryptoProviderRegistryFactory::GetInstance()))
    {
        hardwareRuntimeObject = new HardwareRuntimeObject();
    }
    virtual ~HardwareRuntimeObject_UT()
    {
        delete hardwareRuntimeObject;
    }
protected:
    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo{
        ksp::KeyDeploymentType::HARDWARE,
        ksp::CryptoMaterialEncodingFormat::CUSTOM,
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER};

    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo1{
        ksp::KeyDeploymentType::HARDWARE,
        ksp::CryptoMaterialEncodingFormat::UNDEFINED,
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER};

    IKeyStorageProvider::CryptoObjectContainerProps rawMaterialInfo{
        ksp::KeyDeploymentType::HARDWARE,
        ksp::CryptoMaterialEncodingFormat::RAW,
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER};

    IKeyStorageProvider::CryptoObjectContainerProps invalidMaterialInfo{
        ksp::KeyDeploymentType::HARDWARE,
        ksp::CryptoMaterialEncodingFormat::CUSTOM,
        5};

    const std::uint8_t dummyBytes[10] = {0,1,2,3,4,5,6,7,8,9};
    const std::vector<std::uint8_t> dummyData = {0,1,2,3,4,5,6,7,8,9};
    MockProviderFactory mProviderFactory;
    MockCryptoProviderRegistry& mCryptoRegistry;
    std::unique_ptr<svc::crypto::providers::test::MockPersistentKeyStorage> mMockPersistentKeyStorage;

    void setDataToHardwareRuntimeObject(const IKeyStorageProvider::CryptoObjectContainerProps& inMaterial, const std::vector<std::uint8_t> data)
    {
        // 1. Prepare HardwareRuntimeObject
        auto allocateRes = hardwareRuntimeObject->AllocateRuntimeHandle(inMaterial, 10);
        // 2. Prepare runtime data and set
        IRuntimeObject::RuntimeObjectType rtdata;
        rtdata.Data.assign(data.data(), data.data() + data.size());
        rtdata.Props.ContainerProps = inMaterial; //! content info
        auto setDataRes = hardwareRuntimeObject->SetDataInRuntimeHandle(rtdata);
    }

    void setupPersistentKeyStorageObject()
    {
        mMockPersistentKeyStorage = std::make_unique<svc::crypto::providers::test::MockPersistentKeyStorage>();
    }

    void importDataToHardwareRuntimeObject(const IKeyStorageProvider::CryptoObjectContainerProps& inMaterial, const std::vector<std::uint8_t> data)
    {
        // 1. Prepare HardwareRuntimeObject
        auto allocateRes = hardwareRuntimeObject->AllocateRuntimeHandle(inMaterial, 10);
        // 2. Prepare runtime data and set
        IRuntimeObject::RuntimeObjectType rtdata;
        rtdata.Data.assign(data.data(), data.data() + data.size());
        rtdata.Props.ContainerProps = inMaterial; //! content info
        auto setDataRes = hardwareRuntimeObject->ImportToRuntimeHandle(rtdata);
    }
};

TEST_F(HardwareRuntimeObject_UT, GetExportDataFromRuntimeHandle_Fail_InvalidProvider)
{
    setDataToHardwareRuntimeObject(invalidMaterialInfo, dummyData);
    EXPECT_CALL(mCryptoRegistry, GetFactory(invalidMaterialInfo.TargetProvider))
            .WillOnce(ReturnNull());
    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = hardwareRuntimeObject->GetExportDataFromRuntimeHandle(exportData);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_TRUE(ret.Error() == ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareRuntimeObject_UT, GetExportDataFromRuntimeHandle_Fail_PersistentKeyStorageObjNull)
{
    setDataToHardwareRuntimeObject(dummyMaterialInfo, dummyData);
    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyMaterialInfo.TargetProvider))
            .WillOnce(Return(&mProviderFactory));
    EXPECT_CALL(mProviderFactory, CreatePersistentKeyStorage())
            .WillOnce(ReturnNull());
    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = hardwareRuntimeObject->GetExportDataFromRuntimeHandle(exportData);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_TRUE(ret.Error() == ara::crypto::CryptoErrc::kLogicFault);
}

TEST_F(HardwareRuntimeObject_UT, GetExportDataFromRuntimeHandle_Fail_Getting_Data)
{
    setDataToHardwareRuntimeObject(dummyMaterialInfo, dummyData);
    setupPersistentKeyStorageObject();
    auto persistentKeyPtr = mMockPersistentKeyStorage.get();

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyMaterialInfo.TargetProvider))
            .WillOnce(Return(&mProviderFactory));

    EXPECT_CALL(mProviderFactory, CreatePersistentKeyStorage())
            .WillOnce(Return(ByMove(std::move(mMockPersistentKeyStorage))));

    EXPECT_CALL(*persistentKeyPtr, ExportKey(_))
            .WillOnce(
                Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject)));

    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = hardwareRuntimeObject->GetExportDataFromRuntimeHandle(exportData);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_TRUE(ret.Error() == ara::crypto::CryptoErrc::kIncompatibleObject);
}

TEST_F(HardwareRuntimeObject_UT, GetExportDataFromRuntimeHandle_Fail_EmptyContainer)
{
    // Only allocate and do not set any content
    auto allocateRes = hardwareRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);

    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = hardwareRuntimeObject->GetExportDataFromRuntimeHandle(exportData);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_TRUE(ret.Error() == ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HardwareRuntimeObject_UT, GetExportDataFromRuntimeHandle_Fail_InvalidFormat)
{
    // Import with format set to undefined
    importDataToHardwareRuntimeObject(dummyMaterialInfo1, dummyData);

    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = hardwareRuntimeObject->GetExportDataFromRuntimeHandle(exportData);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_TRUE(ret.Error() == ara::crypto::CryptoErrc::kIncompatibleObject);
}

TEST_F(HardwareRuntimeObject_UT, GetPlainTexDataFromRuntimeHandle_Fail_EmptyContainer)
{
    // Only allocate and do not set any content
    auto allocateRes = hardwareRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);

    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = hardwareRuntimeObject->GetPlainTextDataFromRuntimeHandle(exportData);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_TRUE(ret.Error() == ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HardwareRuntimeObject_UT, GetExportDataFromRuntimeHandle_Success_After_Import)
{
    importDataToHardwareRuntimeObject(dummyMaterialInfo, dummyData);

    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = hardwareRuntimeObject->GetExportDataFromRuntimeHandle(exportData);
    ASSERT_TRUE(ret.HasValue());
    ASSERT_THAT(exportData.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo));
    ASSERT_EQ(exportData.Data, dummyData);
}

TEST_F(HardwareRuntimeObject_UT, GetExportDataFromRuntimeHandle_Success_After_SetData)
{
    setDataToHardwareRuntimeObject(dummyMaterialInfo, dummyData);
    setupPersistentKeyStorageObject();
    auto persistentKeyPtr = mMockPersistentKeyStorage.get();

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyMaterialInfo.TargetProvider))
            .WillOnce(Return(&mProviderFactory));

    EXPECT_CALL(mProviderFactory, CreatePersistentKeyStorage())
            .WillOnce(Return(ByMove(std::move(mMockPersistentKeyStorage))));

    
    EXPECT_CALL(*persistentKeyPtr, ExportKey).WillOnce(Invoke([](const ksp::IKeyStorageProvider::CryptoObject& iSlotData)
    -> ara::core::Result<ksp::IKeyStorageProvider::CryptoObject> {
        ksp::IKeyStorageProvider::CryptoObject oExportData;
        oExportData.Data = iSlotData.Data;
        oExportData.Props.ContainerProps = iSlotData.Props.ContainerProps;
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(oExportData);
    }));

    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = hardwareRuntimeObject->GetExportDataFromRuntimeHandle(exportData);
    ASSERT_TRUE(ret.HasValue());
    ASSERT_THAT(exportData.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo));
    ASSERT_EQ(exportData.Data, dummyData);
}

TEST_F(HardwareRuntimeObject_UT, GetPlainTextDataFromRuntimeHandle_Success_After_Import)
{
    importDataToHardwareRuntimeObject(dummyMaterialInfo, dummyData);
    setupPersistentKeyStorageObject();
    auto persistentKeyPtr = mMockPersistentKeyStorage.get();

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyMaterialInfo.TargetProvider))
            .WillOnce(Return(&mProviderFactory));

    EXPECT_CALL(mProviderFactory, CreatePersistentKeyStorage())
            .WillOnce(Return(ByMove(std::move(mMockPersistentKeyStorage))));

    EXPECT_CALL(*persistentKeyPtr, GetPlainTextKey).WillOnce(Invoke([](const ksp::IKeyStorageProvider::CryptoObject& iSlotData)
    -> ara::core::Result<ksp::IKeyStorageProvider::CryptoObject> {
        ksp::IKeyStorageProvider::CryptoObject oExportData;
        oExportData.Data = iSlotData.Data;
        oExportData.Props.ContainerProps = iSlotData.Props.ContainerProps;
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(oExportData);
    }));

    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = hardwareRuntimeObject->GetPlainTextDataFromRuntimeHandle(exportData);
    ASSERT_TRUE(ret.HasValue());
    ASSERT_THAT(exportData.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo));
    ASSERT_EQ(exportData.Data, dummyData);
}

TEST_F(HardwareRuntimeObject_UT, GetPlainTextDataFromRuntimeHandle_Success_WithSetFormat)
{
    setDataToHardwareRuntimeObject(dummyMaterialInfo, dummyData);
    setupPersistentKeyStorageObject();
    auto persistentKeyPtr = mMockPersistentKeyStorage.get();

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyMaterialInfo.TargetProvider))
            .WillOnce(Return(&mProviderFactory));

    EXPECT_CALL(mProviderFactory, CreatePersistentKeyStorage())
            .WillOnce(Return(ByMove(std::move(mMockPersistentKeyStorage))));

    EXPECT_CALL(*persistentKeyPtr, GetPlainTextKey).WillOnce(Invoke([](const ksp::IKeyStorageProvider::CryptoObject& iSlotData)
    -> ara::core::Result<ksp::IKeyStorageProvider::CryptoObject> {
        ksp::IKeyStorageProvider::CryptoObject oExportData;
        oExportData.Data = iSlotData.Data;
        oExportData.Props.ContainerProps = iSlotData.Props.ContainerProps;
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(oExportData);
    }));

    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = hardwareRuntimeObject->GetPlainTextDataFromRuntimeHandle(exportData);
    ASSERT_TRUE(ret.HasValue());
    ASSERT_THAT(exportData.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo));
    ASSERT_EQ(exportData.Data, dummyData);
}

TEST_F(HardwareRuntimeObject_UT, GetPlainTextDataFromRuntimeHandle_Success_WithPlainFormat)
{
    setDataToHardwareRuntimeObject(rawMaterialInfo, dummyData);

    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = hardwareRuntimeObject->GetPlainTextDataFromRuntimeHandle(exportData);
    ASSERT_TRUE(ret.HasValue());
    ASSERT_THAT(exportData.Props.ContainerProps, MatchContainerProps(rawMaterialInfo));
    ASSERT_EQ(exportData.Data, dummyData);
}

TEST_F(HardwareRuntimeObject_UT, GetPlainTextDataFromRuntimeHandle_Fail_WithUndefFormat)
{
    setDataToHardwareRuntimeObject(dummyMaterialInfo1, dummyData);

    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = hardwareRuntimeObject->GetPlainTextDataFromRuntimeHandle(exportData);
    ASSERT_FALSE(ret.HasValue());
}

TEST_F(HardwareRuntimeObject_UT, GetPlainTextDataFromRuntimeHandle_Fail_getDataFromProvider)
{
    setDataToHardwareRuntimeObject(dummyMaterialInfo, dummyData);
    setupPersistentKeyStorageObject();

    auto persistentKeyPtr = mMockPersistentKeyStorage.get();

    EXPECT_CALL(mCryptoRegistry, GetFactory(dummyMaterialInfo.TargetProvider))
            .WillOnce(Return(&mProviderFactory));

    EXPECT_CALL(mProviderFactory, CreatePersistentKeyStorage())
            .WillOnce(Return(ByMove(std::move(mMockPersistentKeyStorage))));

    EXPECT_CALL(*persistentKeyPtr, GetPlainTextKey).WillOnce(Invoke([](const ksp::IKeyStorageProvider::CryptoObject& iSlotData)
    -> ara::core::Result<ksp::IKeyStorageProvider::CryptoObject> {
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
    }));

    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = hardwareRuntimeObject->GetPlainTextDataFromRuntimeHandle(exportData);
    ASSERT_FALSE(ret.HasValue());
}

} // namespace test
} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
