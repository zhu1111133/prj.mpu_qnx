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

#include "gmock/gmock.h"
#include <gtest/gtest.h>
#include <utility>

#include "IpcCommonTypes.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#define private public
#include "config/flatcfg/DeploymentConfigFileManager.hpp"

#include "config/flatcfg/FlatCfgParser.hpp"
#undef private
#include <string>
#include <unistd.h>

#include "AraCoreResultHelper.hpp"

#include "MockIKeyManagerConfig.hpp"
#include "MockInputStream.hpp"
#include "MockOutputStream.hpp"

#include "StubConfigFactoryEcucfg.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
namespace test
{
using namespace ara::crypto;
using namespace svc::crypto;
using namespace svc::crypto::config;
using namespace svc::crypto::config::test;
using namespace svc::crypto::util::test;
typedef int uid_t;

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::ReturnRef;
/// @brief Unit Test of class DeploymentConfigFileManager
///
/// @defgroup DeploymentConfigFileManager_Unit_Test DeploymentConfigFileManager Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: DeploymentConfigFileManager Unit Test
///      :id: TS_UNIT_DEPLPYMENTCONFIGFILEMANAGER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_DEPLOYMENTCONFIGFILEMANAGER
///
///      **Test Scope**
///
///      | Verify the behaviour of DeploymentConfigFileManager. This tests all elements and methods
///      of the class.
///
///      **Test Design**
///
///      Google test with interfaces for class DeploymentConfigFileManager.
///
/// @endverbatim
class DeploymentConfigFileManager_UT : public ::testing::Test
{
protected:
    DeploymentConfigFileManager* pDeploymentConfigFileManager;
    MockIKeyManagerConfig& keyC;

    DeploymentConfigFileManager_UT():
        keyC(static_cast<MockIKeyManagerConfig&>(svc::crypto::config::GetInstance()))
    {
        pDeploymentConfigFileManager = new DeploymentConfigFileManager();
        util::test::p_MockInputStream = new MockInputStream();
        util::test::p_MockOutputStream = new MockOutputStream();
    };

    virtual ~DeploymentConfigFileManager_UT()
    {
        delete pDeploymentConfigFileManager;
        delete util::test::p_MockInputStream;
        delete util::test::p_MockOutputStream;
    };

    std::streampos nonEmptyFileSize = static_cast<std::streampos>(
        sizeof(DeploymentConfigFileManager::PersistentStorageHeaderType) +
        sizeof(DeploymentConfigFileManager::PersistentStoragePayloadPropertiesType) +
        1);
    std::streampos badFileSize = static_cast<std::streampos>(
        sizeof(DeploymentConfigFileManager::PersistentStorageHeaderType) +
        sizeof(DeploymentConfigFileManager::PersistentStoragePayloadPropertiesType) -
        1);
};

TEST_F(DeploymentConfigFileManager_UT, UpdateDeploymentFileConfig_Success)
{
    // test data
    std::uint32_t updateCounter = 2;
    ksp::KeySlotId keyslotId = 2;
    std::uint8_t PayloadData = 1;
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    std::ofstream os;

    ara::crypto::CryptoObjectUid testUid{};
    testUid.mVersionStamp = static_cast<std::uint64_t>(0U);
    testUid.mGeneratorUid.mQwordMs = static_cast<std::uint64_t>(1U);
    testUid.mGeneratorUid.mQwordLs = static_cast<std::uint64_t>(2U);
    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;

    contentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));
    EXPECT_CALL(keyC, getAssociatedProviderHandle(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER));
    EXPECT_CALL(keyC, getPrototypeProps(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            ara::crypto::keys::KeySlotPrototypeProps{}));

    EXPECT_CALL(*p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockOutputStream, boolOp).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockOutputStream, write).Times(4).WillRepeatedly(ReturnRef(os));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->UpdateDeploymentFileConfig(keyslotId,
                                                                           contentProps,
                                                                           &PayloadData,
                                                                           sizeof(PayloadData),
                                                                           updateCounter);

    EXPECT_TRUE(retVal);

    std::ifstream is;
    auto correctPersistentStorageHeader =
        [&is, testUid, contentProps](char* s, std::streamsize n) -> std::ifstream& {
        struct PersistentStorageBuffer
        {
            DeploymentConfigFileManager::PersistentStorageHeaderType header;
            DeploymentConfigFileManager::PersistentStoragePayloadPropertiesType props;
        };

        auto persistentStorageBuffer = reinterpret_cast<PersistentStorageBuffer*>(s);
        persistentStorageBuffer->header.mMetadataVersionNumber =
            DeploymentConfigFileManager::kMetaDataVersionNumber;
        persistentStorageBuffer->header.mObjectEncoding =
            ksp::CryptoMaterialEncodingFormat::RAW;
        persistentStorageBuffer->header.mSkekEnabled = 0;
        persistentStorageBuffer->header.mSkekIv = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        persistentStorageBuffer->header.mUpdateCounter = 0;
        persistentStorageBuffer->header.mExportAllowed = 0;
        persistentStorageBuffer->header.mSkekReference = testUid;

        persistentStorageBuffer->props.mObjectUid = contentProps.mObjectUid;
        persistentStorageBuffer->props.mObjectSize = contentProps.mObjectSize;
        persistentStorageBuffer->props.mContentAllowedUsage = contentProps.mContentAllowedUsage;
        persistentStorageBuffer->props.mObjectType = contentProps.mObjectType;
        persistentStorageBuffer->props.mAlgId = contentProps.mAlgId;
        return is;
    };

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));
    EXPECT_CALL(keyC, getAssociatedProviderHandle(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER));

    EXPECT_CALL(*p_MockInputStream, good).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).WillRepeatedly(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(correctPersistentStorageHeader));
    EXPECT_CALL(*p_MockInputStream, close).Times(1).WillOnce(Return());
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal2 = pDeploymentConfigFileManager->GetContentProps(keyslotId);
    EXPECT_TRUE(retVal2);
    EXPECT_EQ(contentProps, retVal2.Value());
}

TEST_F(DeploymentConfigFileManager_UT, UpdateDeploymentFileConfig_getKeyDeployment_Failure)
{
    // test data
    const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps = {};
    std::uint32_t updateCounter = 2;
    ksp::KeySlotId keyslotId = 12;
    std::uint8_t PayloadData = 1;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultError(
            ara::crypto::CryptoErrc::kUnreservedResource));

    // call function under test
    auto retVal = pDeploymentConfigFileManager->UpdateDeploymentFileConfig(keyslotId,
                                                                           contentProps,
                                                                           &PayloadData,
                                                                           sizeof(PayloadData),
                                                                           updateCounter);

    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(DeploymentConfigFileManager_UT,
       UpdateDeploymentFileConfig_getAssociatedProviderHandle_Failure)
{
    // test data
    std::uint32_t updateCounter = 2;
    ksp::KeySlotId keyslotId = 2;
    std::uint8_t PayloadData = 1;
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    std::ofstream os;

    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    contentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));
    EXPECT_CALL(keyC, getAssociatedProviderHandle(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER));

    // call function under test
    auto retVal = pDeploymentConfigFileManager->UpdateDeploymentFileConfig(keyslotId,
                                                                           contentProps,
                                                                           &PayloadData,
                                                                           sizeof(PayloadData),
                                                                           updateCounter);

    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported));
}

TEST_F(DeploymentConfigFileManager_UT, UpdateDeploymentFileConfig_DeploymentTypeNotMatching_Failure)
{
    // test data
    std::uint32_t updateCounter = 2;
    ksp::KeySlotId keyslotId = 2;
    std::uint8_t PayloadData = 1;
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    std::ofstream os;

    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));
    EXPECT_CALL(keyC, getAssociatedProviderHandle(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER));

    // call function under test
    auto retVal = pDeploymentConfigFileManager->UpdateDeploymentFileConfig(keyslotId,
                                                                           contentProps,
                                                                           &PayloadData,
                                                                           sizeof(PayloadData),
                                                                           updateCounter);

    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported));
}

TEST_F(DeploymentConfigFileManager_UT, UpdateDeploymentFileConfig_doesFileExist_Failure)
{
    // test data
    std::uint32_t updateCounter = 2;
    ksp::KeySlotId keyslotId = 2;
    std::uint8_t PayloadData = 1;
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    std::ofstream os;

    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;
    contentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));
    EXPECT_CALL(keyC, getAssociatedProviderHandle(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER));

    EXPECT_CALL(*p_MockInputStream, good).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->UpdateDeploymentFileConfig(keyslotId,
                                                                           contentProps,
                                                                           &PayloadData,
                                                                           sizeof(PayloadData),
                                                                           updateCounter);

    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported));
}

TEST_F(DeploymentConfigFileManager_UT, IsPayloadEmpty_Failure)
{
    // test data
    ksp::KeySlotId keyslotId = 12;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(
            svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kRuntimeFault));

    // call function under test
    auto retVal = pDeploymentConfigFileManager->IsPayloadEmpty(keyslotId);

    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kRuntimeFault));
}

TEST_F(DeploymentConfigFileManager_UT, IsPayloadEmpty_empty_Success)
{
    // test data
    ksp::KeySlotId keyslotId = 2;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->IsPayloadEmpty(keyslotId);

    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(), true);
}

TEST_F(DeploymentConfigFileManager_UT, IsPayloadEmpty_notEmpty_Success)
{
    // test data
    ksp::KeySlotId keyslotId = 2;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(1).WillOnce(Return(1000));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->IsPayloadEmpty(keyslotId);

    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(), false);
}

TEST_F(DeploymentConfigFileManager_UT, Clear_badGetDeployment_Failure)
{
    // test data
    ksp::KeySlotId keyslotId = std::numeric_limits<uint32_t>::max();

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultError(
            ara::crypto::CryptoErrc::kUnreservedResource));

    // call function under test
    auto retVal = pDeploymentConfigFileManager->Clear(keyslotId);

    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(DeploymentConfigFileManager_UT, Clear_fileDoesNotExist_Failure)
{
    // test data
    ksp::KeySlotId keyslotId = 2;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->Clear(keyslotId);

    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported));
}

TEST_F(DeploymentConfigFileManager_UT, Clear_fileExistWithData_Success)
{
    // test data
    ksp::KeySlotId keyslotId = 2;
    std::ifstream is;
    std::ofstream os;

    auto randomArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 16> buffer =
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}; // footer
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(1).WillOnce(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(randomArray));
    EXPECT_CALL(*util::test::p_MockOutputStream, NotOp).WillOnce(Return(false));
    EXPECT_CALL(*util::test::p_MockOutputStream, write).Times(1).WillOnce(ReturnRef(os));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->Clear(keyslotId);

    EXPECT_TRUE(retVal);
}

TEST_F(DeploymentConfigFileManager_UT, Clear_fileopenError_Failure)
{
    // test data
    ksp::KeySlotId keyslotId = 2;
    std::ifstream is;

    auto randomArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 16> buffer =
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}; // footer
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(1).WillOnce(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(randomArray));
    EXPECT_CALL(*p_MockOutputStream, NotOp).WillOnce(Return(true));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->Clear(keyslotId);

    EXPECT_FALSE(retVal);

    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(DeploymentConfigFileManager_UT, Clear_emptyfileExist_Success)
{
    // test data
    ksp::KeySlotId keyslotId = 2;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->Clear(keyslotId);

    EXPECT_TRUE(retVal);
}

TEST_F(DeploymentConfigFileManager_UT, getContentProps_Success)
{
    // test data :
    ksp::KeySlotId keyslotId = 2;
    ara::crypto::CryptoObjectUid testUid{};
    testUid.mVersionStamp = static_cast<std::uint64_t>(0U);
    testUid.mGeneratorUid.mQwordMs = static_cast<std::uint64_t>(0U);
    testUid.mGeneratorUid.mQwordLs = static_cast<std::uint64_t>(0U);
    svc::crypto::ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType
        testContentProps;
    testContentProps.mIsSession = false;
    testContentProps.mIsExportable = false;
    testContentProps.mObjectUid = testUid;
    // testContentProps.TargetProvider = ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;
    testContentProps.mObjectSize = static_cast<std::size_t>(0U);
    testContentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    testContentProps.mObjectType = ara::crypto::CryptoObjectType::kUndefined;
    testContentProps.mAlgId = ara::crypto::kAlgIdAny;

    std::ifstream is;
    auto correctPersistentStorageHeader = [&is](char* s, std::streamsize n) -> std::ifstream& {
        auto persistentStorageHeader =
            reinterpret_cast<DeploymentConfigFileManager::PersistentStorageHeaderType*>(
                s);
        persistentStorageHeader->mMetadataVersionNumber =
            DeploymentConfigFileManager::kMetaDataVersionNumber;
        persistentStorageHeader->mObjectEncoding = ksp::CryptoMaterialEncodingFormat::RAW;
        persistentStorageHeader->mSkekEnabled = 0;
        return is;
    };

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));
    EXPECT_CALL(keyC, getAssociatedProviderHandle(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER));
    EXPECT_CALL(keyC, getPrototypeProps(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            ara::crypto::keys::KeySlotPrototypeProps{}));

    EXPECT_CALL(*p_MockInputStream, good).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).WillRepeatedly(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(correctPersistentStorageHeader));
    EXPECT_CALL(*p_MockInputStream, close).Times(1).WillOnce(Return());
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->GetContentProps(keyslotId);
    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(), testContentProps);
}

TEST_F(DeploymentConfigFileManager_UT, getContentProps_Undefined_Provider_Success)
{
    // test data :
    ksp::KeySlotId keyslotId = 2;
    ara::crypto::CryptoObjectUid testUid{};
    testUid.mVersionStamp = static_cast<std::uint64_t>(0U);
    testUid.mGeneratorUid.mQwordMs = static_cast<std::uint64_t>(0U);
    testUid.mGeneratorUid.mQwordLs = static_cast<std::uint64_t>(0U);
    svc::crypto::ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType
        testContentProps;
    testContentProps.mIsSession = false;
    testContentProps.mIsExportable = false;
    testContentProps.mObjectUid = testUid;
    // testContentProps.TargetProvider = ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;
    testContentProps.mObjectSize = static_cast<std::size_t>(0U);
    testContentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    testContentProps.mObjectType = ara::crypto::CryptoObjectType::kUndefined;
    testContentProps.mAlgId = ara::crypto::kAlgIdAny;

    std::ifstream is;
    auto correctPersistentStorageHeader = [&is](char* s, std::streamsize n) -> std::ifstream& {
        auto persistentStorageHeader =
            reinterpret_cast<DeploymentConfigFileManager::PersistentStorageHeaderType*>(
                s);
        persistentStorageHeader->mMetadataVersionNumber =
            DeploymentConfigFileManager::kMetaDataVersionNumber;
        persistentStorageHeader->mObjectEncoding = ksp::CryptoMaterialEncodingFormat::RAW;
        persistentStorageHeader->mSkekEnabled = 0;
        return is;
    };

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));
    EXPECT_CALL(keyC, getAssociatedProviderHandle(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultError(
            ara::crypto::CryptoErrc::kUnreservedResource));
    EXPECT_CALL(keyC, getPrototypeProps(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            ara::crypto::keys::KeySlotPrototypeProps{}));

    EXPECT_CALL(*p_MockInputStream, good).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).WillRepeatedly(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(correctPersistentStorageHeader));
    EXPECT_CALL(*p_MockInputStream, close).Times(1).WillOnce(Return());
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->GetContentProps(keyslotId);
    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(), testContentProps);
}

TEST_F(DeploymentConfigFileManager_UT, getContentProps_NoPrototypePros_Success)
{
    // test data :
    ksp::KeySlotId keyslotId = 2;
    ara::crypto::CryptoObjectUid testUid{};
    testUid.mVersionStamp = static_cast<std::uint64_t>(0U);
    testUid.mGeneratorUid.mQwordMs = static_cast<std::uint64_t>(0U);
    testUid.mGeneratorUid.mQwordLs = static_cast<std::uint64_t>(0U);
    svc::crypto::ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType
        testContentProps;
    testContentProps.mIsSession = false;
    testContentProps.mIsExportable = false;
    testContentProps.mObjectUid = testUid;
    // testContentProps.TargetProvider = ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;
    testContentProps.mObjectSize = static_cast<std::size_t>(0U);
    testContentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    testContentProps.mObjectType = ara::crypto::CryptoObjectType::kUndefined;
    testContentProps.mAlgId = ara::crypto::kAlgIdAny;

    std::ifstream is;
    auto correctPersistentStorageHeader = [&is](char* s, std::streamsize n) -> std::ifstream& {
        auto persistentStorageHeader =
            reinterpret_cast<DeploymentConfigFileManager::PersistentStorageHeaderType*>(
                s);
        persistentStorageHeader->mMetadataVersionNumber =
            DeploymentConfigFileManager::kMetaDataVersionNumber;
        persistentStorageHeader->mObjectEncoding = ksp::CryptoMaterialEncodingFormat::RAW;
        persistentStorageHeader->mSkekEnabled = 0;
        return is;
    };

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));
    EXPECT_CALL(keyC, getAssociatedProviderHandle(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER));
    EXPECT_CALL(keyC, getPrototypeProps(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultError(
            ara::crypto::CryptoErrc::kUnreservedResource));

    EXPECT_CALL(*p_MockInputStream, good).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).WillRepeatedly(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(correctPersistentStorageHeader));
    EXPECT_CALL(*p_MockInputStream, close).Times(1).WillOnce(Return());
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->GetContentProps(keyslotId);
    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(), testContentProps);
}

TEST_F(DeploymentConfigFileManager_UT, getContentProps_BadKeySlotSize_Failure)
{
    // test data :
    ksp::KeySlotId keyslotId = 2;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).WillRepeatedly(Return(10));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->GetContentProps(keyslotId);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(
        retVal.Error(),
        ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
            FromError(ara::crypto::CryptoErrc::kRuntimeFault));
}

TEST_F(DeploymentConfigFileManager_UT, getContentProps_UndefinedKeySlot_Failure)
{
    // test data :
    auto keyslotId = std::numeric_limits<uint32_t>::max();

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultError(
            ara::crypto::CryptoErrc::kUnreservedResource));

    // call function under test
    auto retVal = pDeploymentConfigFileManager->GetContentProps(keyslotId);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(
        retVal.Error(),
        ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
            FromError(ara::crypto::CryptoErrc::kRuntimeFault));
}

TEST_F(DeploymentConfigFileManager_UT, GetPayloadData_Success)
{
    ksp::KeySlotId keyslotId = 2;
    std::size_t payloadSize = 20;
    std::array<uint8_t, 10> keyPropBuffer = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    std::ifstream is;
    auto givenArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        auto persistentStorageHeader =
            reinterpret_cast<DeploymentConfigFileManager::PersistentStorageHeaderType*>(
                s);
        persistentStorageHeader->mMetadataVersionNumber =
            DeploymentConfigFileManager::kMetaDataVersionNumber;
        persistentStorageHeader->mObjectEncoding = ksp::CryptoMaterialEncodingFormat::RAW;
        persistentStorageHeader->mSkekEnabled = 0;
        return is;
    };

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(5).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(2).WillRepeatedly(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).WillRepeatedly(Invoke(givenArray));
    EXPECT_CALL(*p_MockInputStream, close).WillOnce(Return());
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->GetPayloadData(keyslotId,
                                                               (uint8_t*)(&keyPropBuffer),
                                                               payloadSize);
    EXPECT_TRUE(retVal);
}

TEST_F(DeploymentConfigFileManager_UT, GetPayloadData_Failure)
{
    // test data :
    auto keyslotId = std::numeric_limits<uint32_t>::max();
    size_t payloadSize = 10;
    std::array<uint8_t, 10> keyPropBuffer = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultError(
            ara::crypto::CryptoErrc::kUnreservedResource));

    // call function under test
    auto retVal = pDeploymentConfigFileManager->GetPayloadData(keyslotId,
                                                               (uint8_t*)(&keyPropBuffer),
                                                               payloadSize);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(
        retVal.Error(),
        ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
            FromError(ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(DeploymentConfigFileManager_UT, getRequiredFileSize_Success)
{
    size_t payloadSize = 10;
    auto retVal = pDeploymentConfigFileManager->getRequiredFileSize(payloadSize);
    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal, 90U);
}

TEST_F(DeploymentConfigFileManager_UT, getFileSize_badFile_Failure)
{
    // test data :
    const std::string filePath = "/opt/vrte/crypto_daemon/per/type2/ucm_verifier_Pub.bin";

    EXPECT_CALL(*p_MockInputStream, bad).WillOnce(Return(true));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->getFileSize(filePath);

    EXPECT_EQ(retVal, 0);
}

TEST_F(DeploymentConfigFileManager_UT, getFileSize_Success)
{
    // test data :
    const std::string filePath = "/opt/vrte/crypto_daemon/per/type2/ucm_verifier_Pub.bin";

    EXPECT_CALL(*p_MockInputStream, bad).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).WillOnce(Return(100));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->getFileSize(filePath);

    EXPECT_EQ(retVal, 100);
}

TEST_F(DeploymentConfigFileManager_UT, getFileSizeEmptyFile_Failure)
{
    // test data :
    const std::string filePath = "/opt/vrte/crypto_daemon/per/type2/ucm_verifier_Pub.bin";

    EXPECT_CALL(*p_MockInputStream, bad).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).WillOnce(Return(-1));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->getFileSize(filePath);

    EXPECT_EQ(retVal, 0);
}

TEST_F(DeploymentConfigFileManager_UT, doesFileExist_Success)
{
    // test data :
    const std::string filePath = "/opt/vrte/crypto_daemon/per/type2/ucm_verifier_Pub.bin";

    EXPECT_CALL(*p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->doesFileExist(filePath);

    EXPECT_TRUE(retVal);
}

TEST_F(DeploymentConfigFileManager_UT, isFileEmpty_Success)
{
    // test data
    const std::string& filePath = "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin";

    EXPECT_CALL(*p_MockInputStream, good).WillOnce(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).WillOnce(Return(0));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->isFileEmpty(filePath);

    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(), 1U);
}

TEST_F(DeploymentConfigFileManager_UT, isFileEmpty_Failure)
{
    // test data
    const std::string& filePath = "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin";

    EXPECT_CALL(*p_MockInputStream, good).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->isFileEmpty(filePath);

    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(), 1U);
}

TEST_F(DeploymentConfigFileManager_UT, processKeyFileData_fileEmpty_Failure)
{
    // test data
    DeploymentConfigFileManager::EnumKeyContentProp keyPropValue =
        DeploymentConfigFileManager::EnumKeyContentProp::kGetKeyUpdatecount;
    ksp::KeySlotId keyslotId = 2;
    std::uint32_t keyPropBuffer = static_cast<std::uint32_t>(0);
    std::size_t bufSize = 4;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal =
        pDeploymentConfigFileManager->processKeyFileData(keyPropValue,
                                                         keyslotId,
                                                         static_cast<void*>(&keyPropBuffer),
                                                         bufSize);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer));
}

TEST_F(DeploymentConfigFileManager_UT, processKeyFileData_noAllocatorResource_Failure)
{
    // test data
    DeploymentConfigFileManager::EnumKeyContentProp keyPropValue =
        DeploymentConfigFileManager::EnumKeyContentProp::kGetKeyUpdatecount;
    ksp::KeySlotId keyslotId = 2;
    std::uint32_t* keyPropBuffer = nullptr;
    std::size_t bufSize = 0;
    // call function under test
    auto retVal = pDeploymentConfigFileManager->processKeyFileData(keyPropValue,
                                                                   keyslotId,
                                                                   keyPropBuffer,
                                                                   bufSize);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument));
}

TEST_F(DeploymentConfigFileManager_UT, processKeyFileData_buffsizeLessFileSize_Failure)
{
    // test data
    DeploymentConfigFileManager::EnumKeyContentProp keyPropValue =
        DeploymentConfigFileManager::EnumKeyContentProp::kGetKeyUpdatecount;
    ksp::KeySlotId keyslotId = 2;
    std::uint32_t keyPropBuffer = static_cast<std::uint32_t>(0);
    std::size_t bufSize = 4;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(3).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(2).WillRepeatedly(Return(badFileSize));
    EXPECT_CALL(*p_MockInputStream, close).Times(1).WillOnce(Return());
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal =
        pDeploymentConfigFileManager->processKeyFileData(keyPropValue,
                                                         keyslotId,
                                                         static_cast<void*>(&keyPropBuffer),
                                                         bufSize);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kResourceFault));
}

TEST_F(DeploymentConfigFileManager_UT, processKeyFileData_get_key_updatecount_Success)
{
    // test data
    DeploymentConfigFileManager::EnumKeyContentProp keyPropValue =
        DeploymentConfigFileManager::EnumKeyContentProp::kGetKeyUpdatecount;
    ksp::KeySlotId keyslotId = 2;
    std::uint32_t keyPropBuffer = static_cast<std::uint32_t>(0);
    std::size_t bufSize = 4;

    std::ifstream is;
    auto givenArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        auto persistentStorageHeader =
            reinterpret_cast<DeploymentConfigFileManager::PersistentStorageHeaderType*>(
                s);
        persistentStorageHeader->mMetadataVersionNumber =
            DeploymentConfigFileManager::kMetaDataVersionNumber;
        persistentStorageHeader->mObjectEncoding = ksp::CryptoMaterialEncodingFormat::RAW;
        persistentStorageHeader->mSkekEnabled = 0;
        return is;
    };

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(4).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(2).WillRepeatedly(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(givenArray));
    EXPECT_CALL(*p_MockInputStream, close).Times(1).WillOnce(Return());
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal =
        pDeploymentConfigFileManager->processKeyFileData(keyPropValue,
                                                         keyslotId,
                                                         static_cast<void*>(&keyPropBuffer),
                                                         bufSize);

    EXPECT_TRUE(retVal);
}

TEST_F(DeploymentConfigFileManager_UT, processKeyFileData_get_key_Success)
{
    // test data
    DeploymentConfigFileManager::EnumKeyContentProp keyPropValue =
        DeploymentConfigFileManager::EnumKeyContentProp::kGetKey;
    ksp::KeySlotId keyslotId = 2;
    std::uint32_t keyPropBuffer = static_cast<std::uint32_t>(0);
    std::size_t bufSize = 4;

    std::ifstream is;
    auto givenArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        auto persistentStorageHeader =
            reinterpret_cast<DeploymentConfigFileManager::PersistentStorageHeaderType*>(
                s);
        persistentStorageHeader->mMetadataVersionNumber =
            DeploymentConfigFileManager::kMetaDataVersionNumber;
        persistentStorageHeader->mObjectEncoding = ksp::CryptoMaterialEncodingFormat::RAW;
        persistentStorageHeader->mSkekEnabled = 0;
        return is;
    };

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).WillRepeatedly(Return(true));
    auto& expectFirst = EXPECT_CALL(*p_MockInputStream, bad).Times(4).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(2).WillRepeatedly(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).WillRepeatedly(Invoke(givenArray));
    EXPECT_CALL(*p_MockInputStream, close).WillOnce(Return());
    EXPECT_CALL(*p_MockInputStream, bad).After(expectFirst).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal =
        pDeploymentConfigFileManager->processKeyFileData(keyPropValue,
                                                         keyslotId,
                                                         static_cast<void*>(&keyPropBuffer),
                                                         bufSize);
    EXPECT_TRUE(retVal);
}

TEST_F(DeploymentConfigFileManager_UT, ProcessKeyFileData_get_key_badFile_Failure)
{
    // test data
    DeploymentConfigFileManager::EnumKeyContentProp keyPropValue =
        DeploymentConfigFileManager::EnumKeyContentProp::kGetKey;
    ksp::KeySlotId keyslotId = 2;
    std::uint32_t keyPropBuffer = static_cast<std::uint32_t>(0);
    std::size_t bufSize = 4;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    std::ifstream is;
    auto givenArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        auto persistentStorageHeader =
            reinterpret_cast<DeploymentConfigFileManager::PersistentStorageHeaderType*>(
                s);
        persistentStorageHeader->mMetadataVersionNumber =
            DeploymentConfigFileManager::kMetaDataVersionNumber;
        persistentStorageHeader->mObjectEncoding = ksp::CryptoMaterialEncodingFormat::RAW;
        persistentStorageHeader->mSkekEnabled = 0;
        return is;
    };

    EXPECT_CALL(*p_MockInputStream, good).WillRepeatedly(Return(true));
    auto& expectFirst = EXPECT_CALL(*p_MockInputStream, bad).Times(4).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(2).WillRepeatedly(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).WillRepeatedly(Invoke(givenArray));
    EXPECT_CALL(*p_MockInputStream, close).WillOnce(Return());
    EXPECT_CALL(*p_MockInputStream, bad).After(expectFirst).WillOnce(Return(true));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal =
        pDeploymentConfigFileManager->processKeyFileData(keyPropValue,
                                                         keyslotId,
                                                         static_cast<void*>(&keyPropBuffer),
                                                         bufSize);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kRuntimeFault));
}

TEST_F(DeploymentConfigFileManager_UT, ProcessKeyFileData_invalidFileSize_Failure)
{
    // test data
    DeploymentConfigFileManager::EnumKeyContentProp keyPropValue =
        DeploymentConfigFileManager::EnumKeyContentProp::kGetKeyUpdatecount;
    ksp::KeySlotId keyslotId = 2;
    std::uint32_t keyPropBuffer = static_cast<std::uint32_t>(0);
    std::size_t bufSize = 4;

    std::ifstream is;
    auto givenArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        auto persistentStorageHeader =
            reinterpret_cast<DeploymentConfigFileManager::PersistentStorageHeaderType*>(
                s);
        persistentStorageHeader->mMetadataVersionNumber =
            DeploymentConfigFileManager::kMetaDataVersionNumber;
        persistentStorageHeader->mObjectEncoding = ksp::CryptoMaterialEncodingFormat::RAW;
        persistentStorageHeader->mSkekEnabled = 0;
        return is;
    };

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).WillRepeatedly(Return(true));
    auto& expectFirst = EXPECT_CALL(*p_MockInputStream, bad).Times(3).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(2).WillRepeatedly(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).WillRepeatedly(Invoke(givenArray));
    EXPECT_CALL(*p_MockInputStream, close).WillOnce(Return());
    EXPECT_CALL(*p_MockInputStream, bad).After(expectFirst).WillOnce(Return(true));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal =
        pDeploymentConfigFileManager->processKeyFileData(keyPropValue,
                                                         keyslotId,
                                                         static_cast<void*>(&keyPropBuffer),
                                                         bufSize);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kResourceFault));
}

TEST_F(DeploymentConfigFileManager_UT, ProcessKeyFileData_IncorrectPersistentStorageHeader_Failure)
{
    // test data
    DeploymentConfigFileManager::EnumKeyContentProp keyPropValue =
        DeploymentConfigFileManager::EnumKeyContentProp::kGetKeyUpdatecount;
    ksp::KeySlotId keyslotId = 2;
    std::uint32_t keyPropBuffer = static_cast<std::uint32_t>(0);
    std::size_t bufSize = 4;

    std::ifstream is;
    auto randomArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        std::array<char, 16> buffer =
            {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}; // footer
        std::copy(buffer.begin(), buffer.end(), s);
        return is;
    };

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(4).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(2).WillRepeatedly(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(randomArray));
    EXPECT_CALL(*p_MockInputStream, close).Times(1).WillOnce(Return());
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal =
        pDeploymentConfigFileManager->processKeyFileData(keyPropValue,
                                                         keyslotId,
                                                         static_cast<void*>(&keyPropBuffer),
                                                         bufSize);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kRuntimeFault));
}

TEST_F(DeploymentConfigFileManager_UT, ProcessKeyFileData_InvalidKeyFilesize_Failure)
{
    // test data
    DeploymentConfigFileManager::EnumKeyContentProp keyPropValue =
        DeploymentConfigFileManager::EnumKeyContentProp::kGetKeyUpdatecount;
    ksp::KeySlotId keyslotId = 2;
    std::uint16_t keyPropBuffer = static_cast<std::uint16_t>(0);
    std::size_t bufSize = 2;

    std::ifstream is;

    auto randomArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        auto persistentStorageHeader =
            reinterpret_cast<DeploymentConfigFileManager::PersistentStorageHeaderType*>(
                s);
        persistentStorageHeader->mMetadataVersionNumber =
            DeploymentConfigFileManager::kMetaDataVersionNumber;
        persistentStorageHeader->mObjectEncoding = ksp::CryptoMaterialEncodingFormat::RAW;
        persistentStorageHeader->mSkekEnabled = 0;
        return is;
    };

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(4).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(2).WillRepeatedly(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(randomArray));
    EXPECT_CALL(*p_MockInputStream, close).Times(1).WillOnce(Return());
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal =
        pDeploymentConfigFileManager->processKeyFileData(keyPropValue,
                                                         keyslotId,
                                                         static_cast<void*>(&keyPropBuffer),
                                                         bufSize);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument));
}

TEST_F(DeploymentConfigFileManager_UT, saveToFile_Success)
{
    // test Data:
    const std::string& filePath = "/opt/vrte/crypto_daemon/per/type2/ucm_verifier_Pub.bin";
    const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps = {};
    std::size_t keyMaterialSize = 10;
    std::array<uint8_t, 10> keyMaterial = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    std::uint32_t updateCounter = 2;
    std::ofstream os;

    EXPECT_CALL(*util::test::p_MockOutputStream, boolOp).WillOnce(Return(true));
    EXPECT_CALL(*util::test::p_MockOutputStream, write).Times(4).WillRepeatedly(ReturnRef(os));

    // call function under test
    auto retVal = pDeploymentConfigFileManager->saveToFile(filePath,
                                                           contentProps,
                                                           (const uint8_t*)(&keyMaterial),
                                                           keyMaterialSize,
                                                           updateCounter);

    EXPECT_TRUE(retVal);
}

TEST_F(DeploymentConfigFileManager_UT, saveToFile_openingFileError_Failure)
{
    // test Data:
    const std::string& filePath = "/opt/vrte/crypto_daemon/per/type2/ucm_verifier_Pub.bin";
    const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps = {};
    std::size_t keyMaterialSize = 10;
    std::array<uint8_t, 10> keyMaterial = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
    std::uint32_t updateCounter = 2;

    EXPECT_CALL(*util::test::p_MockOutputStream, boolOp).WillOnce(Return(false));

    // call function under test
    auto retVal = pDeploymentConfigFileManager->saveToFile(filePath,
                                                           contentProps,
                                                           (const uint8_t*)(&keyMaterial),
                                                           keyMaterialSize,
                                                           updateCounter);

    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported));
}

TEST_F(DeploymentConfigFileManager_UT, saveToFile_badKeyMaterial_Failure)
{
    // test Data:
    const std::string& filePath = "/opt/vrte/crypto_daemon/per/type2/ucm_verifier_Pub.bin";
    const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps = {};
    const std::uint8_t* keyMaterial = nullptr;
    std::size_t keyMaterialSize = 0;
    std::uint32_t updateCounter = 2;

    // call function under test
    auto retVal = pDeploymentConfigFileManager->saveToFile(filePath,
                                                           contentProps,
                                                           keyMaterial,
                                                           keyMaterialSize,
                                                           updateCounter);

    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument));
}

TEST_F(DeploymentConfigFileManager_UT, GetUpdateCounter_Failed)
{
    // test data
    ksp::KeySlotId keyslotId = 2;

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue());

    EXPECT_CALL(*p_MockInputStream, good).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->GetUpdateCounter(keyslotId);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(
        retVal.Error(),
        ara::core::Result<const std::uint32_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault));
}

TEST_F(DeploymentConfigFileManager_UT, GetUpdateCounter_Success)
{
    // test data
    ksp::KeySlotId keyslotId = 2;

    std::ifstream is;

    auto givenArray = [&is](char* s, std::streamsize n) -> std::ifstream& {
        auto persistentStorageHeader =
            reinterpret_cast<DeploymentConfigFileManager::PersistentStorageHeaderType*>(
                s);
        persistentStorageHeader->mMetadataVersionNumber =
            DeploymentConfigFileManager::kMetaDataVersionNumber;
        persistentStorageHeader->mObjectEncoding = ksp::CryptoMaterialEncodingFormat::RAW;
        persistentStorageHeader->mSkekEnabled = 0;
        return is;
    };

    EXPECT_CALL(keyC, getKeyDeployment(keyslotId))
        .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(
            std::make_pair(ksp::KeyDeploymentType::FILESYSTEM, "/path/to/bin/file")));

    EXPECT_CALL(*p_MockInputStream, ctor(_, _)).WillRepeatedly(Return());
    EXPECT_CALL(*p_MockInputStream, good).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_MockInputStream, bad).Times(4).WillRepeatedly(Return(false));
    EXPECT_CALL(*p_MockInputStream, tellg).Times(2).WillRepeatedly(Return(nonEmptyFileSize));
    EXPECT_CALL(*p_MockInputStream, read).Times(1).WillOnce(Invoke(givenArray));
    EXPECT_CALL(*p_MockInputStream, close).Times(1).WillOnce(Return());

    // call function under test
    auto retVal = pDeploymentConfigFileManager->GetUpdateCounter(keyslotId);

    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(), 0U);
}
} // namespace test
} // namespace config
} // namespace crypto
} // namespace svc
