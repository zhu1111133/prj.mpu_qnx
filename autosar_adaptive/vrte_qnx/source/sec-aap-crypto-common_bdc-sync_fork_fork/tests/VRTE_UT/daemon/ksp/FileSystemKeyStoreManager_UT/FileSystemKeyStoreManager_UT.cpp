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
#include "MockIDeploymentConfigFileManager.hpp"
#include "MockIRuntimeKeyContainer.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "ksp/KeyStorageProviderHandles.hpp"
#include "ksp/deployment/FileSystemKeyStoreManager.hpp"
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

/// @brief Unit Test of class FileSystemKeyStoreManager
///
/// @defgroup FileSystemKeyStoreManager_Unit_Test FileSystemKeyStoreManager Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: FileSystemKeyStoreManager Unit Test
///      :id: TS_UNIT_FILESYSTEMKEYSTOREMANAGER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_FILESYSTEMKEYSTOREMANAGER
///
///      **Test Scope**
///
///      | Verify the behaviour of FileSystemKeyStoreManager. This tests all elements and methods of
///      the class.
///
///      **Test Design**
///
///      Google test with interfaces for class FileSystemKeyStoreManager.
///
///      **Test Result Overview**
///
///      | Zero failed tests.
///
/// @endverbatim
class FileSystemKeyStoreManager_UT : public testing::Test
{
public:
    FileSystemKeyStoreManager_UT()
    {
        dummyContentProps.mIsSession = false;
        dummyContentProps.mIsExportable = false;
        dummyContentProps.mAlgId = 1;
        dummyContentProps.mObjectSize = 10;
        dummyContentProps.mObjectType = CryptoObjectType::kPublicKey;
        dummyContentProps.mContentAllowedUsage = 1;
        dummyContentProps.PayLoadSize = 12;
        dummyContentProps.ContainerProps.Format = CryptoMaterialEncodingFormat::RAW;
        dummyContentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;

        dummyCryptoObject.Props = dummyContentProps;
        dummyCryptoObject.Data = dummyCryptoData;

        dummyKeySlotId = 3u;
        dummyObjHandle = 5u;

        pRuntimeKeyCon = std::make_shared<MockIRuntimeKeyContainer>();
    }
    ~FileSystemKeyStoreManager_UT() = default;

protected:
    KeySlotId dummyKeySlotId;
    CryptoObjectHandleType dummyObjHandle;
    const std::vector<uint8_t> dummyData{4, 6, 9, 7, 34, 215, 36, 3, 74, 14, 65, 99};
    const IKeyStorageProvider::CryptoObjectData dummyCryptoData{dummyData};
    IKeyStorageProvider::CryptoMaterialContentPropertiesType dummyContentProps{};
    IKeyStorageProvider::CryptoObject dummyCryptoObject{};

    std::shared_ptr<MockIRuntimeKeyContainer> pRuntimeKeyCon;
    MockIDeploymentConfigFileManager mDeploymentConfigManager;
    FileSystemKeyStoreManager mFileSystemKeyManager{std::make_unique<DeploymentConfigFileManager>()};
};

TEST_F(FileSystemKeyStoreManager_UT, UpdateKeySlot)
{
    EXPECT_CALL(*pRuntimeKeyCon, GetCryptoObject(dummyObjHandle))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoObject));

    EXPECT_CALL(mDeploymentConfigManager, UpdateDeploymentFileConfig(dummyKeySlotId, _, _, _, _))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = mFileSystemKeyManager.UpdateKeySlot(dummyKeySlotId,
                                                   pRuntimeKeyCon,
                                                   dummyObjHandle,
                                                   false,
                                                   2u);

    ASSERT_TRUE(res.HasValue());
}

TEST_F(FileSystemKeyStoreManager_UT, UpdateKeySlot_InvalidKeySlotFormat)
{
    auto contentProps = dummyContentProps;
    contentProps.ContainerProps.Format = CryptoMaterialEncodingFormat::UNDEFINED;
    auto cryptoObj = dummyCryptoObject;
    cryptoObj.Props = contentProps;

    EXPECT_CALL(*pRuntimeKeyCon, GetCryptoObject(dummyObjHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObj));

    auto res = mFileSystemKeyManager.UpdateKeySlot(dummyKeySlotId,
                                                   pRuntimeKeyCon,
                                                   dummyObjHandle,
                                                   false,
                                                   2u);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

TEST_F(FileSystemKeyStoreManager_UT, UpdateKeySlot_UpdateDeploymentFileConfigFailed)
{
    EXPECT_CALL(*pRuntimeKeyCon, GetCryptoObject(dummyObjHandle))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoObject));

    EXPECT_CALL(mDeploymentConfigManager, UpdateDeploymentFileConfig(dummyKeySlotId, _, _, _, _))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = mFileSystemKeyManager.UpdateKeySlot(dummyKeySlotId,
                                                   pRuntimeKeyCon,
                                                   dummyObjHandle,
                                                   false,
                                                   2u);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

TEST_F(FileSystemKeyStoreManager_UT, UpdateKeySlot_CryptoObjectNotFound)
{
    EXPECT_CALL(*pRuntimeKeyCon, GetCryptoObject(dummyObjHandle))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = mFileSystemKeyManager.UpdateKeySlot(dummyKeySlotId,
                                                   pRuntimeKeyCon,
                                                   dummyObjHandle,
                                                   false,
                                                   2u);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

TEST_F(FileSystemKeyStoreManager_UT, CopyToKeySlot)
{
    EXPECT_CALL(*pRuntimeKeyCon, GetCryptoObject(dummyObjHandle))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoObject));

    EXPECT_CALL(mDeploymentConfigManager, UpdateDeploymentFileConfig(dummyKeySlotId, _, _, _, _))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = mFileSystemKeyManager.CopyToKeySlot(dummyKeySlotId,
                                                   pRuntimeKeyCon,
                                                   dummyObjHandle,
                                                   false,
                                                   2u);

    ASSERT_TRUE(res.HasValue());
}

TEST_F(FileSystemKeyStoreManager_UT, CopyToKeySlot_InvalidKeySlotFormat)
{
    auto contentProps = dummyContentProps;
    contentProps.ContainerProps.Format = CryptoMaterialEncodingFormat::UNDEFINED;
    auto cryptoObj = dummyCryptoObject;
    cryptoObj.Props = contentProps;

    EXPECT_CALL(*pRuntimeKeyCon, GetCryptoObject(dummyObjHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObj));

    auto res = mFileSystemKeyManager.CopyToKeySlot(dummyKeySlotId,
                                                   pRuntimeKeyCon,
                                                   dummyObjHandle,
                                                   false,
                                                   2u);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

TEST_F(FileSystemKeyStoreManager_UT, CopyToKeySlot_UpdateDeploymentFileConfigFailed)
{
    EXPECT_CALL(*pRuntimeKeyCon, GetCryptoObject(dummyObjHandle))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoObject));

    EXPECT_CALL(mDeploymentConfigManager, UpdateDeploymentFileConfig(dummyKeySlotId, _, _, _, _))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = mFileSystemKeyManager.CopyToKeySlot(dummyKeySlotId,
                                                   pRuntimeKeyCon,
                                                   dummyObjHandle,
                                                   false,
                                                   2u);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

TEST_F(FileSystemKeyStoreManager_UT, CopyToKeySlot_CryptoObjectNotFound)
{
    EXPECT_CALL(*pRuntimeKeyCon, GetCryptoObject(dummyObjHandle))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = mFileSystemKeyManager.CopyToKeySlot(dummyKeySlotId,
                                                   pRuntimeKeyCon,
                                                   dummyObjHandle,
                                                   false,
                                                   2u);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

TEST_F(FileSystemKeyStoreManager_UT, ImportKey)
{
    EXPECT_CALL(*pRuntimeKeyCon, GetCryptoObject(dummyObjHandle))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoObject));

    EXPECT_CALL(mDeploymentConfigManager, UpdateDeploymentFileConfig(dummyKeySlotId, _, _, _, _))
        .WillOnce(ReturnAraCoreResultValue());

    auto res =
        mFileSystemKeyManager.ImportKey(dummyKeySlotId, pRuntimeKeyCon, dummyObjHandle, false, 2u);

    ASSERT_TRUE(res.HasValue());
}

TEST_F(FileSystemKeyStoreManager_UT, ImportKey_InvalidKeySlotFormat)
{
    auto contentProps = dummyContentProps;
    contentProps.ContainerProps.Format = CryptoMaterialEncodingFormat::UNDEFINED;
    auto cryptoObj = dummyCryptoObject;
    cryptoObj.Props = contentProps;

    EXPECT_CALL(*pRuntimeKeyCon, GetCryptoObject(dummyObjHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObj));

    auto res =
        mFileSystemKeyManager.ImportKey(dummyKeySlotId, pRuntimeKeyCon, dummyObjHandle, false, 2u);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}
TEST_F(FileSystemKeyStoreManager_UT, ImportKey_InvalidKeyDeploymentType)
{
    auto contentProps = dummyContentProps;
    contentProps.ContainerProps.DeploymentType = KeyDeploymentType::HARDWARE;
    auto cryptoObj = dummyCryptoObject;
    cryptoObj.Props = contentProps;

    EXPECT_CALL(*pRuntimeKeyCon, GetCryptoObject(dummyObjHandle))
        .WillOnce(ReturnAraCoreResultValue(cryptoObj));

    auto res =
        mFileSystemKeyManager.ImportKey(dummyKeySlotId, pRuntimeKeyCon, dummyObjHandle, false, 2u);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

TEST_F(FileSystemKeyStoreManager_UT, ImportKey_UpdateDeploymentFileConfigFailed)
{
    EXPECT_CALL(*pRuntimeKeyCon, GetCryptoObject(dummyObjHandle))
        .WillOnce(ReturnAraCoreResultValue(dummyCryptoObject));

    EXPECT_CALL(mDeploymentConfigManager, UpdateDeploymentFileConfig(dummyKeySlotId, _, _, _, _))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res =
        mFileSystemKeyManager.ImportKey(dummyKeySlotId, pRuntimeKeyCon, dummyObjHandle, false, 2u);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

TEST_F(FileSystemKeyStoreManager_UT, ImportKey_CryptoObjectNotFound)
{
    EXPECT_CALL(*pRuntimeKeyCon, GetCryptoObject(dummyObjHandle))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res =
        mFileSystemKeyManager.ImportKey(dummyKeySlotId, pRuntimeKeyCon, dummyObjHandle, false, 2u);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

TEST_F(FileSystemKeyStoreManager_UT, IsKeySlotEmpty)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultValue(true));

    ASSERT_TRUE(mFileSystemKeyManager.IsKeySlotEmpty(dummyKeySlotId).Value());
}

TEST_F(FileSystemKeyStoreManager_UT, IsKeySlotEmptyFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, IsPayloadEmpty(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultValue(false));

    ASSERT_FALSE(mFileSystemKeyManager.IsKeySlotEmpty(dummyKeySlotId).Value());
}

TEST_F(FileSystemKeyStoreManager_UT, Clear)
{
    EXPECT_CALL(mDeploymentConfigManager, Clear(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = mFileSystemKeyManager.Clear(dummyKeySlotId);

    ASSERT_TRUE(res.HasValue());
}

TEST_F(FileSystemKeyStoreManager_UT, ClearFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, Clear(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = mFileSystemKeyManager.Clear(dummyKeySlotId);

    ASSERT_FALSE(res.HasValue());
}

TEST_F(FileSystemKeyStoreManager_UT, GetContentProps)
{
    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));

    auto res = mFileSystemKeyManager.GetContentProps(dummyKeySlotId);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(FileSystemKeyStoreManager_UT, GetContentPropsFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = mFileSystemKeyManager.GetContentProps(dummyKeySlotId);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

TEST_F(FileSystemKeyStoreManager_UT, GetCryptoMaterial)
{
    std::uint8_t buffer[12];
    std::size_t bufferSize = 0;

    EXPECT_CALL(mDeploymentConfigManager, GetPayloadData(dummyKeySlotId, _, _))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = mFileSystemKeyManager.GetCryptoMaterial(dummyKeySlotId, buffer, bufferSize);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(FileSystemKeyStoreManager_UT, GetCryptoMaterialFailed)
{
    std::uint8_t buffer[12];
    std::size_t bufferSize = 0;

    EXPECT_CALL(mDeploymentConfigManager, GetPayloadData(dummyKeySlotId, _, _))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    ASSERT_FALSE(
        mFileSystemKeyManager.GetCryptoMaterial(dummyKeySlotId, buffer, bufferSize).HasValue());
}

TEST_F(FileSystemKeyStoreManager_UT, GetUpdateCounter)
{
    const std::uint32_t UpdateCounter = 10;

    EXPECT_CALL(mDeploymentConfigManager, GetUpdateCounter(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultValue(UpdateCounter));

    ASSERT_TRUE(mFileSystemKeyManager.GetUpdateCounter(dummyKeySlotId).HasValue());
}

TEST_F(FileSystemKeyStoreManager_UT, GetUpdateCounterFailed)
{
    EXPECT_CALL(mDeploymentConfigManager, GetUpdateCounter(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    ASSERT_FALSE(mFileSystemKeyManager.GetUpdateCounter(dummyKeySlotId).HasValue());
}

TEST_F(FileSystemKeyStoreManager_UT, GetPlainTextKey)
{
    IKeyStorageProvider::CryptoObject cryptoObj{dummyContentProps, dummyCryptoData};
    cryptoObj.Props.PayLoadSize = dummyCryptoData.size();

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));

    EXPECT_CALL(mDeploymentConfigManager, GetPayloadData(dummyKeySlotId, _, _))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = mFileSystemKeyManager.GetPlainTextKey(dummyKeySlotId, cryptoObj);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(FileSystemKeyStoreManager_UT, GetPlainTextKey_GetPayloadFailed)
{
    IKeyStorageProvider::CryptoObject cryptoObj{dummyContentProps, dummyCryptoData};
    cryptoObj.Props.PayLoadSize = dummyCryptoData.size();

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));

    EXPECT_CALL(mDeploymentConfigManager, GetPayloadData(dummyKeySlotId, _, _))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = mFileSystemKeyManager.GetPlainTextKey(dummyKeySlotId, cryptoObj);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

TEST_F(FileSystemKeyStoreManager_UT, GetPlainTextKey_GetContentPropsFailed)
{
    IKeyStorageProvider::CryptoObject cryptoObj{dummyContentProps, dummyCryptoData};
    cryptoObj.Props.PayLoadSize = dummyCryptoData.size();

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = mFileSystemKeyManager.GetPlainTextKey(dummyKeySlotId, cryptoObj);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

TEST_F(FileSystemKeyStoreManager_UT, ExportKey)
{
    IKeyStorageProvider::CryptoObject cryptoObj{dummyContentProps, dummyCryptoData};
    cryptoObj.Props.PayLoadSize = dummyCryptoData.size();

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));

    EXPECT_CALL(mDeploymentConfigManager, GetPayloadData(dummyKeySlotId, _, _))
        .WillOnce(ReturnAraCoreResultValue());

    auto res = mFileSystemKeyManager.ExportKey(dummyKeySlotId, cryptoObj);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(FileSystemKeyStoreManager_UT, ExportKey_GetPayloadFailed)
{
    IKeyStorageProvider::CryptoObject cryptoObj{dummyContentProps, dummyCryptoData};
    cryptoObj.Props.PayLoadSize = dummyCryptoData.size();

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultValue(dummyContentProps));

    EXPECT_CALL(mDeploymentConfigManager, GetPayloadData(dummyKeySlotId, _, _))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = mFileSystemKeyManager.ExportKey(dummyKeySlotId, cryptoObj);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

TEST_F(FileSystemKeyStoreManager_UT, ExportKey_GetContentPropsFailed)
{
    IKeyStorageProvider::CryptoObject cryptoObj{dummyContentProps, dummyCryptoData};
    cryptoObj.Props.PayLoadSize = dummyCryptoData.size();

    EXPECT_CALL(mDeploymentConfigManager, GetContentProps(dummyKeySlotId))
        .WillOnce(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kLogicFault));

    auto res = mFileSystemKeyManager.ExportKey(dummyKeySlotId, cryptoObj);

    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(ara::crypto::CryptoErrc::kLogicFault));
}

} // namespace test
} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
