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
/// @brief     Unit test  for CertConfigFactory file
/// @author    VRTE security team
/// @copyright 2021
///

#include "certificates/config/CertConfigFactory.hpp"
#include "certificates/config/EcuCfgCertManagerConfig.hpp"
#include "gtest/gtest.h"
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

/// @brief Unit Test of class CertConfigFactory
///
/// @defgroup CertConfigFactory_Unit_Test CertConfigFactory Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: CertConfigFactory Unit Test
///      :id: TS_UNIT_CERTCONFIGFACTORY
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_CERTCONFIGFACTORY
///
///      **Test Scope**
///
///      | Verify the behaviour of CertConfigFactory. This tests all elements and methods of the
///      class
///
///      **Test Design**
///
///      Google test with interfaces for class CertConfigFactory.
///
/// @endverbatim

TEST(CertConfigFactory_UT, GetCertManagerInstance)
{
    ICertLib::Sptr lib;
    /*auto& certMgrInst = */ GetCertManagerInstance(*lib);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
