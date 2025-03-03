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
/// @file	   EcuCfgKeyManagerConfig_UT.cpp
/// @brief     Unit test  for EcuCfgKeyManagerConfig class
/// @author    VRTE security team
/// @copyright 2022
///

#include "gmock/gmock.h"
#include <gtest/gtest.h>
#include <utility>

#include "IpcCommonTypes.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#define private public
#include "config/flatcfg/EcuCfgKeyManagerConfig.hpp"
#undef private
#include <string>
#include <unistd.h>

namespace svc
{
namespace crypto
{
namespace config
{
namespace test
{
using namespace svc::crypto;
using namespace ara::crypto;
using namespace svc::crypto::config::test;
typedef int uid_t;

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::ReturnRef;
/// @brief Unit Test of class EcuCfgKeyManagerConfig
///
/// @defgroup EcuCfgKeyManagerConfig_Unit_Test EcuCfgKeyManagerConfig Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: EcuCfgKeyManagerConfig Unit Test
///      :id: TS_UNIT_ECUCFGKEYMANAGERCONFIG
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_ECUCFGKEYMANAGERCONFIG
///
///      **Test Scope**
///
///      | Verify the behaviour of EcuCfgKeyManagerConfig. This tests all elements and methods of
///      the class.
///
///      **Test Design**
///
///      Google test with interfaces for class EcuCfgKeyManagerConfig.
///
/// @endverbatim
class EcuCfgKeyManagerConfig_UT : public ::testing::Test
{
protected:
    EcuCfgKeyManagerConfig* pEcuCfgKeyManagerConfig;
    std::unique_ptr<uint8_t const> mKeyMaterial;
    std::unique_ptr<uint8_t> mKeyPropBuffer;

    EcuCfgKeyManagerConfig_UT()
    {
        pEcuCfgKeyManagerConfig = new EcuCfgKeyManagerConfig();

        // Loop through existing keySlotConfiguration and add the data to mIspecToKeySlotIdMap
        for (auto const&keyslotdata: pEcuCfgKeyManagerConfig->keySlotConfiguration)
        {
            // Add the Ispec along with Keyslot ID to the map
            pEcuCfgKeyManagerConfig->mIspecToKeySlotIdMap.insert({keyslotdata.second.KeySlotInstanceSpecifier, keyslotdata.first});
        }
        
        // insert a valid key slot for test
        pEcuCfgKeyManagerConfig->keySlotConfiguration.insert(
            {1,
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CustomKeyslot1")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     4096, // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false, // mAllocateSpareSlot
                     true,  // mAllowContentTypeChange
                     100,   // Max update allowed
                     false, // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
                 std::make_pair(ksp::KeyDeploymentType::FILESYSTEM,
                                "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot1.bin"),
                 ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER, // Associated provider
                 0,
                 {}
            }
        });
        pEcuCfgKeyManagerConfig->mIspecToKeySlotIdMap.insert({ara::core::InstanceSpecifier(
                "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CustomKeyslot1"), ksp::KeySlotId(1)});

        // insert an unsupported deployment type key slot for test
        pEcuCfgKeyManagerConfig->keySlotConfiguration.insert(
            {99, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CustomKeyslot2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     static_cast<std::size_t>(4096), // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false,                          // mAllocateSpareSlot
                     true,                           // mAllowContentTypeChange
                     static_cast<std::int32_t>(100), // Max update allowed
                     false,                          // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
                 std::make_pair(ksp::KeyDeploymentType::CUSTOM2,
                                "/opt/vrte/sec-aap-crypto/per/type2/customkeyslot2.bin"),
                 ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER, // Associated provider
                 0,
                 {}
            }
        });
    };

    virtual ~EcuCfgKeyManagerConfig_UT()
    {
        delete pEcuCfgKeyManagerConfig;
        mKeyMaterial.reset();
        mKeyPropBuffer.reset();
    };
   
    void mapInstanceToCryptoConfig()
    {
        ara::core::Map<ara::core::InstanceSpecifier, std::string> testMappedInstSpecifier
        {
            {
                ara::core::InstanceSpecifier{"test/specifier"},
                "test"
            }
        };

        pEcuCfgKeyManagerConfig->mCryptoProviderConfiguration.insert({
            "PROVIDER_NOT_DEFINED", 
            {
                static_cast<std::uint16_t>(ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED),
                testMappedInstSpecifier
            }
        });
    }

};

TEST_F(EcuCfgKeyManagerConfig_UT, parseSuccess)
{
    auto resVal = pEcuCfgKeyManagerConfig->parse();
    ASSERT_TRUE(resVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getAssociatedProviderHandle_Failure)
{
    ksp::KeySlotId keyslotId = 101;
    auto resVal = pEcuCfgKeyManagerConfig->getAssociatedProviderHandle(keyslotId);
    ASSERT_FALSE(resVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getAssociatedProviderHandle_Success)
{
    ksp::KeySlotId keyslotId = 1;

    auto retVal = pEcuCfgKeyManagerConfig->getAssociatedProviderHandle(keyslotId);
    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(),ipc::crypto_providers::DEFAULT_PROVIDER);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getKeySlotId_failed)
{
    // test data :
    auto instSpecRes = ara::core::InstanceSpecifier::Create("invalidSlot");
    uid_t peerUid = 10;

    // expect instance specifier to be valid
    EXPECT_TRUE(instSpecRes);

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getKeySlotId(*instSpecRes, peerUid);

    // expect slot id to be invalid
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<svc::crypto::ksp::KeySlotId>::FromError(
                  ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(EcuCfgKeyManagerConfig_UT, getKeySlotId_Success)
{
    // test data :
    auto instSpecRes = ara::core::InstanceSpecifier::Create(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CustomKeyslot1");

    uid_t peerUid = 0;
    // expect instance specifier to be valid
    EXPECT_TRUE(instSpecRes);    

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getKeySlotId(*instSpecRes, peerUid);
    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(), 1U);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getPrototypeProps_UndefinedKeySlot_Failure)
{
    ksp::KeySlotId keyslotId = 101;
    auto retVal = pEcuCfgKeyManagerConfig->getPrototypeProps(keyslotId);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromError(
              ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(EcuCfgKeyManagerConfig_UT, getPrototypeProps_FoundKeySlot_Success)
{
    ksp::KeySlotId keyslotId = 1;
    auto retVal = pEcuCfgKeyManagerConfig->getPrototypeProps(keyslotId);
    ara::crypto::keys::KeySlotPrototypeProps givenProps{
        ara::crypto::KeySlotType::kApplication,
        ara::crypto::kAlgIdAny,
        static_cast<std::size_t> (4096), // mSlotCapacity
        ara::crypto::CryptoObjectType::kUndefined,
        false, // mAllocateSpareSlot
        true,  // mAllowContentTypeChange
        static_cast<std::int32_t> (100),   // Max update allowed
        false, // mExportAllowed
        ara::crypto::kAllowSignature,
    };

    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(), givenProps);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getDeployment_Failure)
{
    ksp::KeySlotId keyslotId = 101;
    auto retVal = pEcuCfgKeyManagerConfig->getKeyDeployment(keyslotId);

    EXPECT_EQ(retVal.Error(),
              ara::core::Result<const ksp::KeyDeploymentProperties>::FromError(
                  ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(EcuCfgKeyManagerConfig_UT, getAllKeySlotIds_Success)
{
    // test data
    FlatCfgParser::CryptoProviderHandleType providerHandle =
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;
    const IKeyManagerConfig::KeySlotIdVecType keySlotVec = {1, 99};

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getAllKeySlotIds(providerHandle);
    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(), keySlotVec);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getAllKeySlotIds_NotAssociatedProvider_Success)
{
    // test data
    FlatCfgParser::CryptoProviderHandleType providerHandle =
        ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    const IKeyManagerConfig::KeySlotIdVecType keySlotVec = {};

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getAllKeySlotIds(providerHandle);
    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(), keySlotVec);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getAllKeySlotIds_Failure)
{
    // test data
    FlatCfgParser::CryptoProviderHandleType providerHandle =
        ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    const IKeyManagerConfig::KeySlotIdVecType keySlotVec = {};

    // clear keySlotConfiguration data
    pEcuCfgKeyManagerConfig->keySlotConfiguration.clear();
    auto retVal = pEcuCfgKeyManagerConfig->getAllKeySlotIds(providerHandle);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(
                  ara::crypto::CryptoErrc::kEmptyContainer));
}

TEST_F(EcuCfgKeyManagerConfig_UT, GetCryptoProviderConfigMapping_emptyMap_Success)
{
    auto retVal = pEcuCfgKeyManagerConfig->GetCryptoProviderConfigMapping();
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(
                  ara::crypto::CryptoErrc::kEmptyContainer));
}

TEST_F(EcuCfgKeyManagerConfig_UT, GetCryptoProviderConfigMapping_parsedMap_Success)
{
    mapInstanceToCryptoConfig();
    auto retVal = pEcuCfgKeyManagerConfig->GetCryptoProviderConfigMapping();
    EXPECT_TRUE(retVal);

    CryptoProviderConfigMapping givenStubMap {
        {
            "test/specifier",
            "PROVIDER_NOT_DEFINED",
        }
    };
    EXPECT_EQ(retVal.Value(), givenStubMap);
}

TEST_F(EcuCfgKeyManagerConfig_UT, GetCryptoProviderIdMapping_success)
{
    mapInstanceToCryptoConfig();
    auto retVal = pEcuCfgKeyManagerConfig->GetCryptoProviderIdMapping();
    CryptoProviderIdMapping testMap = {
        {
            "PROVIDER_NOT_DEFINED",
            static_cast<std::uint16_t>(ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED)
        }
    };
    
    EXPECT_TRUE(retVal);
    EXPECT_EQ(retVal.Value(),testMap);
}

TEST_F(EcuCfgKeyManagerConfig_UT, GetCryptoProviderIdMapping_emptyMap_Failure)
{
    auto retVal = pEcuCfgKeyManagerConfig->GetCryptoProviderIdMapping();
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(
                  ara::crypto::CryptoErrc::kEmptyContainer));
}

TEST_F(EcuCfgKeyManagerConfig_UT, GetCryptoProviderId_Failure)
{
    auto retRes = pEcuCfgKeyManagerConfig->parse();
    ASSERT_TRUE(retRes);

    const ara::core::InstanceSpecifier instSpecRes{"test/specifier/not/there"};
    auto retVal = pEcuCfgKeyManagerConfig->GetCryptoProviderId(instSpecRes, 0U);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<std::uint16_t>::FromError(
                  ara::crypto::CryptoErrc::kUnreservedResource));
}

TEST_F(EcuCfgKeyManagerConfig_UT, GetCryptoProviderId_Success)
{
    mapInstanceToCryptoConfig();
    const ara::core::InstanceSpecifier instSpecRes{"test/specifier"};
    auto retVal = pEcuCfgKeyManagerConfig->GetCryptoProviderId(instSpecRes, 0U);
    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getKeySlotId_CorrectAccess)
{
    // test data :
    auto instSpecRes = ara::core::InstanceSpecifier::Create(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/AccessControlKS1");
    pEcuCfgKeyManagerConfig->keySlotConfiguration.insert(
        {11,
         {
             {ara::core::InstanceSpecifier(
                 "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/AccessControlKS1")},
             {
                 ara::crypto::KeySlotType::kApplication,
                 ara::crypto::kAlgIdAny,
                 4096, // mSlotCapacity
                 ara::crypto::CryptoObjectType::kUndefined,
                 false, // mAllocateSpareSlot
                 true,  // mAllowContentTypeChange
                 100,   // Max update allowed
                 false, // mExportAllowed
                 ara::crypto::kAllowSignature,
             },
             std::make_pair(ksp::KeyDeploymentType::FILESYSTEM,
                            "/opt/vrte/sec-aap-crypto/per/type2/AccessControlKS1.bin"),
             ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER, // Associated provider
             5001,
             {}
         }});

    pEcuCfgKeyManagerConfig->mIspecToKeySlotIdMap.insert({ara::core::InstanceSpecifier(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/AccessControlKS1"), ksp::KeySlotId(11)});

    uid_t peerUid = 5001;
    // expect instance specifier to be valid
    EXPECT_TRUE(instSpecRes);

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getKeySlotId(*instSpecRes, peerUid);
    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getKeySlotId_AccessViolation)
{
    // test data :
    pEcuCfgKeyManagerConfig->keySlotConfiguration.erase(11);
    auto instSpecRes = ara::core::InstanceSpecifier::Create(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/AccessControlKS1");
    pEcuCfgKeyManagerConfig->keySlotConfiguration.insert(
        {11,
         {
             {ara::core::InstanceSpecifier(
                 "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/AccessControlKS1")},
             {
                 ara::crypto::KeySlotType::kApplication,
                 ara::crypto::kAlgIdAny,
                 4096, // mSlotCapacity
                 ara::crypto::CryptoObjectType::kUndefined,
                 false, // mAllocateSpareSlot
                 true,  // mAllowContentTypeChange
                 100,   // Max update allowed
                 false, // mExportAllowed
                 ara::crypto::kAllowSignature,
             },
             std::make_pair(ksp::KeyDeploymentType::FILESYSTEM,
                            "/opt/vrte/sec-aap-crypto/per/type2/AccessControlKS1.bin"),
             ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER, // Associated provider
             5001,
             {}
         }});

    pEcuCfgKeyManagerConfig->mIspecToKeySlotIdMap.insert({ara::core::InstanceSpecifier(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/AccessControlKS1"), ksp::KeySlotId(11)});

    uid_t peerUid = 5002;
    // expect instance specifier to be valid
    EXPECT_TRUE(instSpecRes);

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getKeySlotId(*instSpecRes, peerUid);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kAccessViolation));
}

TEST_F(EcuCfgKeyManagerConfig_UT, getKeySlotId_AccessCheckForMachineKeyslot)
{
    // test data :
                    // insert a machine type keyslot
        pEcuCfgKeyManagerConfig->keySlotConfiguration.insert(
            {100, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/MachineKS1")},
                 {
                     ara::crypto::KeySlotType::kMachine,
                     ara::crypto::kAlgIdAny,
                     static_cast<std::size_t>(4096), // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false,                          // mAllocateSpareSlot
                     true,                           // mAllowContentTypeChange
                     static_cast<std::int32_t>(100), // Max update allowed
                     false,                          // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
                 std::make_pair(ksp::KeyDeploymentType::CUSTOM2,
                                "/opt/vrte/sec-aap-crypto/per/type2/MachineKS1.bin"),
                 ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER, // Associated provider
                 5009,
                 {5001}
            }
        });
    
    pEcuCfgKeyManagerConfig->mIspecToKeySlotIdMap.insert({ara::core::InstanceSpecifier(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/MachineKS1"), ksp::KeySlotId(100)});

    auto instSpecRes = ara::core::InstanceSpecifier::Create(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/MachineKS1");
    uid_t peerUid = 5001; // UID is supported in RO_UIDs
    // expect instance specifier to be valid
    EXPECT_TRUE(instSpecRes);

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getKeySlotId(*instSpecRes, peerUid);
    EXPECT_TRUE(retVal);
}

TEST_F(EcuCfgKeyManagerConfig_UT, getKeySlotId_NoAccessControlForRootSubject)
{
    // test data :
                    // insert a machine type keyslot
        pEcuCfgKeyManagerConfig->keySlotConfiguration.insert(
            {101, // KeySlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/AccessControlKS2")},
                 {
                     ara::crypto::KeySlotType::kApplication,
                     ara::crypto::kAlgIdAny,
                     static_cast<std::size_t>(4096), // mSlotCapacity
                     ara::crypto::CryptoObjectType::kUndefined,
                     false,                          // mAllocateSpareSlot
                     true,                           // mAllowContentTypeChange
                     static_cast<std::int32_t>(100), // Max update allowed
                     false,                          // mExportAllowed
                     ara::crypto::kAllowSignature,
                 },
                 std::make_pair(ksp::KeyDeploymentType::CUSTOM2,
                                "/opt/vrte/sec-aap-crypto/per/type2/AccessControlKS2.bin"),
                 ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER, // Associated provider
                 5009,
                 {}
            }
        });

        pEcuCfgKeyManagerConfig->mIspecToKeySlotIdMap.insert({ara::core::InstanceSpecifier(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/AccessControlKS2"), ksp::KeySlotId(101)});

    auto instSpecRes = ara::core::InstanceSpecifier::Create(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/AccessControlKS2");
    uid_t peerUid = 0; 
    // expect instance specifier to be valid
    EXPECT_TRUE(instSpecRes);

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getKeySlotId(*instSpecRes, peerUid);
    EXPECT_TRUE(retVal); // should be allowed despite different UIDs

}

TEST_F(EcuCfgKeyManagerConfig_UT, getKeySlotId_Failure_NoUidForKeyslot)
{
    // Add a Ispec to KeySlot mapping but no keySlotConfiguration for a keyslot   
    pEcuCfgKeyManagerConfig->mIspecToKeySlotIdMap.insert({ara::core::InstanceSpecifier(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/MachineKS2"), ksp::KeySlotId(101)});

    auto instSpecRes = ara::core::InstanceSpecifier::Create(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/MachineKS2");
    EXPECT_TRUE(instSpecRes);

    uid_t peerUid = 5001;    

    // call function under test
    auto retVal = pEcuCfgKeyManagerConfig->getKeySlotId(*instSpecRes, peerUid);
    EXPECT_FALSE(retVal);
    EXPECT_EQ(retVal.Error(),
              ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource));
}

} // namespace test
} // namespace config
} // namespace crypto
} // namespace svc
