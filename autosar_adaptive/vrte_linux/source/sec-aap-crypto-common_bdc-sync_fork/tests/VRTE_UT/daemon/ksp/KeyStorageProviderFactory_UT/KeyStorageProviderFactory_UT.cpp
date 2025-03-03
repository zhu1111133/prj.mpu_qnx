//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  | | /   \   /  /  /_                  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file
/// @brief     Unit test  for KeyStorageProviderFactory class
/// @author    VRTE security team
/// @copyright 2022
///

#include <iostream>

#define private public
#include "ksp/KeyStorageProviderFactory.hpp"
#undef private

#include "MockIKeyManagerConfigksp.hpp"
#include "MockIKeyStorageProvider.hpp"
#include "MockIMemoryManager.hpp"
#include "MockIRamKeyContainer.hpp"

namespace svc
{
namespace crypto
{
namespace test
{

using namespace keystore;
using namespace svc::crypto::keystore::test;
using ::testing::NiceMock;

/// @brief Unit Test of class KeyStorageProviderFactory
///
/// @defgroup KeyStorageProviderFactory_Unit_Test KeyStorageProviderFactory Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: KeyStorageProviderFactory Unit Test
///      :id: TS_UNIT_KEYSTORAGEPROVIDERFACTORY
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_KEYSTORAGEPROVIDERFACTORY
///
///      **Test Scope**
///
///      | Verify the behaviour of KeyStorageProviderFactory. This tests all elements and methods of
///      the class.
///
///      **Test Design**
///
///      Google test with interfaces for class KeyStorageProviderFactory.
///
///      **Test Result Overview**
///
///      | Zero failed tests.
///
/// @endverbatim

class KeyStorageProviderFactory_UT : public ::testing::Test
{
public:
    NiceMock<MockIKeyManagerConfig> pMockIKeyManagerConfig;
    std::shared_ptr<KeyStorageProviderFactory> pKeyStorageProviderFactory;
    MockIKeyStorageProvider KeyStorageProviderObj;

    KeyStorageProviderFactory_UT()
    {
        pKeyStorageProviderFactory = std::make_shared<KeyStorageProviderFactory>();
        pKeyStorageProviderFactory->m_config = pMockIKeyManagerConfig;
    }
    virtual ~KeyStorageProviderFactory_UT() = default;
};

TEST_F(KeyStorageProviderFactory_UT, GetInstance)
{
    pKeyStorageProviderFactory->GetInstance();
}

TEST_F(KeyStorageProviderFactory_UT, GeKeySlotIdFailure)
{
    const ara::core::InstanceSpecifier kWolfsslInstanceSpecifier("wolfssl");
    uid_t peerUid = 112;
    mockgetKeySlotIdFlag = 0;

    auto returnValue = pKeyStorageProviderFactory->Get(kWolfsslInstanceSpecifier, peerUid);

    ASSERT_FALSE(returnValue.HasValue()) << returnValue.Error().Message();
}

TEST_F(KeyStorageProviderFactory_UT, GetgetAssociatedProviderHandleFailure)
{
    const ara::core::InstanceSpecifier kWolfsslInstanceSpecifier("wolfssl");
    uid_t peerUid = 112;
    mockgetKeySlotIdFlag = 1;
    mockgetAssociatedProviderHandleFlag = 0;

    auto returnValue = pKeyStorageProviderFactory->Get(kWolfsslInstanceSpecifier, peerUid);

    ASSERT_FALSE(returnValue.HasValue()) << returnValue.Error().Message();
}

TEST_F(KeyStorageProviderFactory_UT, GetgetAssociatedProviderHandleSuccess)
{
    const ara::core::InstanceSpecifier kWolfsslInstanceSpecifier("wolfssl");
    uid_t peerUid = 112;
    mockgetKeySlotIdFlag = 1;
    mockgetAssociatedProviderHandleFlag = 1;

    auto returnValue = pKeyStorageProviderFactory->Get(kWolfsslInstanceSpecifier, peerUid);

    ASSERT_FALSE(returnValue.HasValue()) << returnValue.Error().Message();
}

TEST_F(KeyStorageProviderFactory_UT, GetCryptoProviderHandleSuccess)
{
    ara::crypto::ipc::crypto_providers::CryptoProviderId cryptoProviderHandle =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    pKeyStorageProviderFactory->m_keyStorageProvidersByCryptoProviderHandle.insert(
        std::pair<ara::crypto::ipc::crypto_providers::CryptoProviderId, IKeyStorageProvider&>(
            cryptoProviderHandle,
            KeyStorageProviderObj));

    auto returnValue = pKeyStorageProviderFactory->Get(cryptoProviderHandle);

    ASSERT_TRUE(returnValue.HasValue());
}

TEST_F(KeyStorageProviderFactory_UT, initSuccess)
{
    auto returnValue = pKeyStorageProviderFactory->init();

    ASSERT_TRUE(returnValue);
}

} // namespace test
} // namespace crypto
} // namespace svc
