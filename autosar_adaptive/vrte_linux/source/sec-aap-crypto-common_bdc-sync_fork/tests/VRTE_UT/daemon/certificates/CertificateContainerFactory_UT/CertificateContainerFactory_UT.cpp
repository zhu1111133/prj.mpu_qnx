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
/// @file
/// @brief     Unit test  for CertificateContainerFactory class
/// @author    VRTE security team
/// @copyright 2022
///

#include "MockCertLib.hpp"
#include "MockCertSlotManager.hpp"
#include "MockCertificateContainer.hpp"
#include "MockIRamCertContainer.hpp"
#include "MockMemoryManager.hpp"

#define private public
#include "certificates/CertificateContainerFactory.hpp"
#undef private

#include "gtest/gtest.h"
#include <gmock/gmock.h>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto::certstore;
/// @brief Unit Test of class CertificateContainerFactory
///
/// @defgroup CertificateContainerFactory_Unit_Test CertificateContainerFactory Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: CertificateContainerFactory Unit Test
///      :id: TS_UNIT_CERTIFICATECONTAINERFACTORY
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_CERTIFICATECONTAINERFACTORY
///
///      **Test Scope**
///
///      | Verify the behaviour of CertificateContainerFactory. This tests all elements and methods
///      of the class.
///
///      **Test Design**
///
///      Google test with interfaces for class CertificateContainerFactory.
///
/// @endverbatim
TEST(TestCertificateContainerFactory, GetInstance)
{
    CertificateContainerFactory::GetInstance();
}

TEST(TestCertificateContainerFactory, GetHandleUtils)
{
    const auto& HandleUtils = CertificateContainerFactory::GetInstance().GetHandleUtils();
    ASSERT_NE(&HandleUtils, nullptr);
}

TEST(TestCertificateContainerFactory, GetCryptoProviderHandleFailure)
{
    ara::crypto::ipc::crypto_providers::CryptoProviderId cryptoProviderHandle =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto returnValue = CertificateContainerFactory::GetInstance().Get(cryptoProviderHandle);

    ASSERT_FALSE(returnValue.HasValue());
}

TEST(TestCertificateContainerFactory, Init)
{
    std::string prefixpath{""};
    auto returnValue = CertificateContainerFactory::GetInstance().init(prefixpath);

    ASSERT_TRUE(returnValue);
}

TEST(TestCertificateContainerFactory, GetCryptoProviderHandleSuccess)
{
    MockCertificateContainer KeyStorageProviderObj;
    ara::crypto::ipc::crypto_providers::CryptoProviderId cryptoProviderHandle =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    CertificateContainerFactory::GetInstance().mCertContainerByCryptoProviderHandle.insert(
        std::pair<ara::crypto::ipc::crypto_providers::CryptoProviderId, ICertificateContainer&>(
            cryptoProviderHandle,
            KeyStorageProviderObj));

    auto returnValue = CertificateContainerFactory::GetInstance().Get(cryptoProviderHandle);

    ASSERT_TRUE(returnValue.HasValue());
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
