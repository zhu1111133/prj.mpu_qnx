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

#include "MockIDeploymentManager.hpp"
#include "MockIKeyManagerConfig.hpp"
#include "MockIKeyStorageProvider.hpp"
#include "MockIRuntimeKeyContainer.hpp"
#include "StubConfigFactoryEcucfg.hpp"

namespace svc
{
namespace crypto
{
namespace test
{

using namespace ksp;
using namespace svc::crypto::ksp::test;
using ::testing::NiceMock;
using namespace svc::crypto::config::test;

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
    std::shared_ptr<KeyStorageProviderFactory> pKeyStorageProviderFactory;
    std::unique_ptr<MockIKeyStorageProvider> pMockKeyStorageProvider;

    KeyStorageProviderFactory_UT()
    {
        pKeyStorageProviderFactory = std::make_shared<KeyStorageProviderFactory>();
    }
    
    virtual ~KeyStorageProviderFactory_UT() = default;
};

TEST_F(KeyStorageProviderFactory_UT, GetKeyStorageProvider)
{
    pKeyStorageProviderFactory->GetKeyStorageProvider();
}

} // namespace test
} // namespace crypto
} // namespace svc
