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
/// @brief     Unit test for CertificateIOIHandleIdUtils class
/// @author    VRTE security team
/// @copyright 2022
///

#include "ara/crypto/common/serializable.h"
#include "certificates/certstore/CertificateIOIHandleIdUtils.hpp"
#include "gtest/gtest.h"
#include <cstring>
#include <gmock/gmock.h>
#include <memory>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto::certstore;

using ::testing::_;
using ::testing::An;
using ::testing::DoAll;
using ::testing::IgnoreResult;
using ::testing::NiceMock;
using ::testing::Return;

/// @brief Unit Test of class  CertificateIOIHandleIdUtils
///
/// @defgroup CertificateContainer_Unit_Test KeySlot Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec::  CertificateIOIHandleIdUtils Unit Test
///      :id: TS_UNIT_CERTIFICATEIOIHANDLEIDUTILS
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_CERTIFICATEIOIHANDLEIDUTILS
///
///      **Test Scope**
///
///      | Verify the behaviour of  CertificateIOIHandleIdUtils. This tests all elements and methods
///      of the class.
///
///      **Test Design**
///
///      Google test with interfaces for class  CertificateIOIHandleIdUtils.
///      Private methods are tested indirectly, as public methods get tested.
///      No external dependencies, therefore no mocked modules were necessary.
///
/// @endverbatim
class CertificateIOIHandleIdUtils_UT : public ::testing::Test
{
public:
protected:
    std::unique_ptr<CertificateIOIHandleIdUtils> m_certIoiUtils; // class under test

    // mocks of dependencies
    // for test data
    // setup and teardown

    virtual void SetUp()
    {
        m_certIoiUtils = std::make_unique<CertificateIOIHandleIdUtils>();
    }
    virtual void TearDown()
    {
        // nothing to tear down , all are smart ptrs !
    }
};

// test strategy for UT :  test cases should be positive , negative, boundary value test cases

TEST_F(CertificateIOIHandleIdUtils_UT, CertificateHandleIsVolatile_volatile)
{
    // test data :
    CertificateIOIHandleId certIOIHandleId = 0xa4 | kVolatileCertContainer;
    // for sequence control
    auto result = m_certIoiUtils->CertificateHandleIsVolatile(certIOIHandleId);

    EXPECT_TRUE(result);
}

TEST_F(CertificateIOIHandleIdUtils_UT, CertificateHandleIsVolatile_persistent)
{
    // test data :
    CertificateIOIHandleId certIOIHandleId = 0xb5;
    // for sequence control
    auto result = m_certIoiUtils->CertificateHandleIsVolatile(certIOIHandleId);

    EXPECT_FALSE(result);
}

TEST_F(CertificateIOIHandleIdUtils_UT, CertificateHandleResetMSB)
{
    // test data :
    CertificateIOIHandleId certIOIHandleId = 0xc6 | kVolatileCertContainer;
    // for sequence control
    auto result = m_certIoiUtils->CertificateHandleResetMSB(certIOIHandleId);

    EXPECT_EQ(result, 0xc6);
}

TEST_F(CertificateIOIHandleIdUtils_UT, CertificateHandleSetMSB)
{
    // test data :
    CertificateIOIHandleId certIOIHandleId = 0xd7;
    // for sequence control
    auto result = m_certIoiUtils->CertificateHandleSetMSB(certIOIHandleId);

    EXPECT_EQ(result, 0xd7 | kVolatileCertContainer);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
