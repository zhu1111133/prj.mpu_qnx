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
/// @brief     Unit test for EcuCfgCertManagerConfigTable class
/// @author    VRTE security team
/// @copyright 2022
///

#include "certificates/config/EcuCfgCertManagerConfigTable.hpp"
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
// using namespace svc::crypto::keystore;

using ::testing::_;
using ::testing::An;
using ::testing::DoAll;
using ::testing::IgnoreResult;
using ::testing::NiceMock;
using ::testing::Return;

/// @brief Unit Test of class EcuCfgCertManagerConfigTable
///
/// @defgroup EcuCfgCertManagerConfig_Unit_Test KeySlot Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: EcuCfgCertManagerConfigTable Unit Test
///      :id: TS_UNIT_ECUCFGCERTMANAGERCONFIGTABLE
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_ECUCFGCERTMANAGERCONFIGTABLE
///
///      **Test Scope**
///
///      | this class just returns the values of the hard coded table. for now we
///        focus just in coverage.
///
///      **Test Design**
///
///      Google test with interfaces for class EcuCfgCertManagerConfigTable.
///      Private methods are tested indirectly, as public methods get tested.
///      All dependencies have been mocked.
///
/// @endverbatim
class EcuCfgCertManagerConfigTable_UT : public ::testing::Test
{
public:
protected:
    std::shared_ptr<EcuCfgCertManagerConfigTable> m_configTable; // class under test

    // // // mocks of dependencies
    // std::shared_ptr<NiceMock<MockCertLib>> m_certLib;

    // setup and teardown

    virtual void SetUp()
    {
        // m_mockCertLib = std::make_shared<NiceMock<MockCertLib>>();
        m_configTable = std::make_shared<EcuCfgCertManagerConfigTable>();
    }
    virtual void TearDown()
    {
        // nothing to tear down , all are smart ptrs !
    }
};

// test strategy for UT : this class just returns the values of the hard coded table. for now we
// focus just in coverage.

/**************************** Test cases for Update *****************************/
TEST_F(EcuCfgCertManagerConfigTable_UT, GetCertSlotId_failed)
{
    // // test data :

    // // expect instance specifier to be valid

    // // call function under test
    auto slotIdRes = m_configTable->GetCertSlotConfiguration();

    // // expect slot id to be invalid
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
