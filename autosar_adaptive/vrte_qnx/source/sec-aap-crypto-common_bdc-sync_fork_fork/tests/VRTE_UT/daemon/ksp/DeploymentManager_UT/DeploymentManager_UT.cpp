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

#include "AraCoreResultHelper.hpp"
#include "MockDeploymentConfig.hpp"
#include "MockIKeyManagerConfig.hpp"
#include "MockIPersistantKeyManager.hpp"
#include "MockIRuntimeObject.hpp"
#include "StubConfigFactoryEcucfg.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ksp/DeploymentManager.hpp"
#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "CryptoLog.hpp"

using namespace testing;
using namespace svc::crypto::providers::test;
using namespace svc::crypto::config::test;

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace test
{

/// @brief Unit Test of class DeploymentManager
///
/// @defgroup DeploymentManager_Unit_Test DeploymentManager Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: DeploymentManager Unit Test
///      :id: TS_UNIT_DEPLOYMENTMANAGER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_DEPLOYMENTMANAGER
///
///      **Test Scope**
///
///      | Verify the behaviour of DeploymentManager. This tests all elements and methods of the
///      class.
///
///      **Test Design**
///
///      Google test with interfaces for class DeploymentManager.
///
///      **Test Result Overview**
///
///      | Zero failed tests.
///
/// @endverbatim

MATCHER_P(MatchContainerProps, expectedValue, "")
{
    return ((arg.DeploymentType == expectedValue.DeploymentType) &&
            (arg.Format == expectedValue.Format) &&
            (arg.TargetProvider == expectedValue.TargetProvider));
}

class DeploymentManagerTest : public ::testing::Test {
 protected:
 MockDeploymentConfig  mockDeploymentConfig;
 MockIKeyManagerConfig& mockIKeyManagerConfig;
 std::shared_ptr<svc::crypto::ksp::deployment::test::MockIRuntimeObject> runM;
 std::shared_ptr<svc::crypto::ksp::deployment::test::MockIPersistantKeyManager> perM;
 std::unique_ptr<DeploymentManager> m_deploymentManager;

 DeploymentManagerTest() :
    mockIKeyManagerConfig(static_cast<MockIKeyManagerConfig&>(svc::crypto::config::GetInstance())),
    runM(new svc::crypto::ksp::deployment::test::MockIRuntimeObject),
    perM(new svc::crypto::ksp::deployment::test::MockIPersistantKeyManager)
 {
    m_deploymentManager = std::make_unique<DeploymentManager>();;
 }
  
};

TEST_F(DeploymentManagerTest, GetPersistantKeyDeploymentManager_ValidKeySlotId_Success){
    ksp::KeySlotId keyslotId = 1;

    auto keyDeploymentValue = std::make_pair(ksp::KeyDeploymentType::FILESYSTEM,
                        "/path/to/bin/file");

    EXPECT_CALL(mockIKeyManagerConfig, getKeyDeployment(keyslotId))
    .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(keyDeploymentValue));

    EXPECT_CALL(mockDeploymentConfig, GetPersistantKeyStorageHandler(keyDeploymentValue.first))
    .WillOnce(Return(perM));

    auto result = m_deploymentManager->GetPersistentKeyDeploymentManager(keyslotId);

    EXPECT_TRUE(result.HasValue());
    ASSERT_EQ(result.Value(), perM);
}

TEST_F(DeploymentManagerTest, GetPersistantKeyDeploymentManager_ValidKeySlotId_Invalid_PersistentHandler){
    ksp::KeySlotId keyslotId = 1;

    auto keyDeploymentValue = std::make_pair(ksp::KeyDeploymentType::CUSTOM2,
                        "/path/to/bin/file");

    EXPECT_CALL(mockIKeyManagerConfig, getKeyDeployment(keyslotId))
    .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(keyDeploymentValue));

    EXPECT_CALL(mockDeploymentConfig, GetPersistantKeyStorageHandler(keyDeploymentValue.first))
    .WillOnce(Return(nullptr));

    auto result = m_deploymentManager->GetPersistentKeyDeploymentManager(keyslotId);

    EXPECT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(DeploymentManagerTest, GetPersistantKeyDeploymentManager_InvalidKeySlotID_Failure){

    ksp::KeySlotId keyslotId = 1;

    EXPECT_CALL(mockIKeyManagerConfig, getKeyDeployment(keyslotId))
    .WillOnce(svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnreservedResource));

    auto result = m_deploymentManager->GetPersistentKeyDeploymentManager(keyslotId);

    EXPECT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(DeploymentManagerTest, GetRuntimeKeyDeploymentManager_WithValidHandler_ReturnsResultWithValue) {

    ksp::IKeyStorageProvider::CryptoObjectContainerProps materialProps;
    materialProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;

    EXPECT_CALL(mockDeploymentConfig, GetRuntimeKeyStorageHandler(materialProps.DeploymentType))
    .WillOnce(Return(runM));

    auto result = m_deploymentManager->GetRuntimeKeyDeploymentManager(materialProps);

    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(result.Value(), runM);
}

TEST_F(DeploymentManagerTest, GetRuntimeKeyDeploymentManager_WithNullptrHandler_ReturnsResultWithError) {

    ksp::IKeyStorageProvider::CryptoObjectContainerProps materialProps;
    materialProps.DeploymentType = ksp::KeyDeploymentType::RT_CUSTOM2;

    EXPECT_CALL(mockDeploymentConfig, GetRuntimeKeyStorageHandler(materialProps.DeploymentType))
    .WillOnce(Return(nullptr));

    auto result = m_deploymentManager->GetRuntimeKeyDeploymentManager(materialProps);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(DeploymentManagerTest, CheckCryptoDeploymentCompatibility_fromKeyslotId_toProps_Success) {
  
    ksp::KeySlotId fromKeyslotId = 1;

    auto keyDeploymentValue = std::make_pair(ksp::KeyDeploymentType::FILESYSTEM,
                        "/path/to/bin/file");

    EXPECT_CALL(mockIKeyManagerConfig, getKeyDeployment(fromKeyslotId))
    .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(keyDeploymentValue));

    EXPECT_CALL(mockIKeyManagerConfig, getAssociatedProviderHandle(fromKeyslotId))
    .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER));

    ksp::IKeyStorageProvider::CryptoObjectContainerProps toProps;
    toProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;
    toProps.TargetProvider = ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;

    ksp::IKeyStorageProvider::CryptoObjectContainerProps FromType;
    FromType.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;
    FromType.TargetProvider = ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;

    EXPECT_CALL(mockDeploymentConfig, GetDeploymentCompatibility(MatchContainerProps(FromType), MatchContainerProps(toProps)))
    .WillOnce(Return(true));

  auto result = m_deploymentManager->CheckCryptoDeploymentCompatibility(fromKeyslotId, toProps);

  EXPECT_TRUE(result.HasValue());
  ASSERT_TRUE(result.Value());

}

TEST_F(DeploymentManagerTest, CheckCryptoDeploymentCompatibility_fromKeyslotId_toProps_Failure) {
  
    ksp::KeySlotId fromKeyslotId = 1;

    EXPECT_CALL(mockIKeyManagerConfig, getKeyDeployment(fromKeyslotId))
    .WillOnce(svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnreservedResource));

    EXPECT_CALL(mockIKeyManagerConfig, getAssociatedProviderHandle(fromKeyslotId))
    .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER));

    ksp::IKeyStorageProvider::CryptoObjectContainerProps toProps;
    toProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;
    toProps.TargetProvider = ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;

  auto result = m_deploymentManager->CheckCryptoDeploymentCompatibility(fromKeyslotId, toProps);

  EXPECT_FALSE(result.HasValue());
  ASSERT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(DeploymentManagerTest, CheckCryptoDeploymentCompatibility_fromProps_toKeyslotId_Success) {
  
    ksp::KeySlotId toKeyslotId = 1;
    auto keyDeploymentValue = std::make_pair(ksp::KeyDeploymentType::FILESYSTEM,
                        "/path/to/bin/file");

    EXPECT_CALL(mockIKeyManagerConfig, getKeyDeployment(toKeyslotId))
    .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(keyDeploymentValue));

    EXPECT_CALL(mockIKeyManagerConfig, getAssociatedProviderHandle(toKeyslotId))
    .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER));

    ksp::IKeyStorageProvider::CryptoObjectContainerProps ToInfo;
    ToInfo.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;
    ToInfo.TargetProvider = ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;

    ksp::IKeyStorageProvider::CryptoObjectContainerProps fromProps;
    fromProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;
    fromProps.TargetProvider = ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;

    EXPECT_CALL(mockDeploymentConfig, GetDeploymentCompatibility(MatchContainerProps(fromProps), MatchContainerProps(ToInfo)))
    .WillOnce(Return(true));

  auto result = m_deploymentManager->CheckCryptoDeploymentCompatibility(fromProps, toKeyslotId);

  EXPECT_TRUE(result.HasValue());
  ASSERT_TRUE(result.Value());
}

TEST_F(DeploymentManagerTest, CheckCryptoDeploymentCompatibility_fromProps_toKeyslotId_Failure) {
  
    ksp::KeySlotId toKeyslotId = 1;

    EXPECT_CALL(mockIKeyManagerConfig, getKeyDeployment(toKeyslotId))
    .WillOnce(svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnreservedResource));

    EXPECT_CALL(mockIKeyManagerConfig, getAssociatedProviderHandle(toKeyslotId))
    .WillOnce(svc::crypto::test::ReturnAraCoreResultValue(ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER));

    ksp::IKeyStorageProvider::CryptoObjectContainerProps fromProps;
    fromProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;
    fromProps.TargetProvider = ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;


   auto result = m_deploymentManager->CheckCryptoDeploymentCompatibility(fromProps, toKeyslotId);

   EXPECT_FALSE(result.HasValue());
   ASSERT_EQ(result.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(DeploymentManagerTest, CheckCryptoDeploymentCompatibility_fromProps_toProps_Success) {

    ksp::IKeyStorageProvider::CryptoObjectContainerProps fromProps;
    fromProps.DeploymentType = ksp::KeyDeploymentType::HARDWARE;

    ksp::IKeyStorageProvider::CryptoObjectContainerProps toProps;
    toProps.DeploymentType = ksp::KeyDeploymentType::HARDWARE;

    EXPECT_CALL(mockDeploymentConfig, GetDeploymentCompatibility(MatchContainerProps(fromProps), MatchContainerProps(toProps)))
    .WillOnce(Return(true));

  auto result = m_deploymentManager->CheckCryptoDeploymentCompatibility(fromProps, toProps);

  EXPECT_TRUE(result.HasValue());
  ASSERT_TRUE(result.Value());
}

} // namespace test
} // namespace ksp
} // namespace crypto
} // namespace svc
