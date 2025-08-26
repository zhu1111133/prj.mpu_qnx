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
/// @file	   UcmTriggerReceiver
/// @brief     Unit test  for UcmTriggerReceiver class
/// @author    VRTE security team
/// @copyright 2022
///

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#ifdef USE_UCM 
    #include "UcmTriggerReceiver.hpp"
#endif

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
/// @brief Unit Test of class UcmTriggerReceiver
///
/// @defgroup UcmTriggerReceiver_Unit_Test UcmTriggerReceiver Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: UcmTriggerReceiver_UT
///      :id: TS_UNIT_UCMTRIGGERRECEIVER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_UCMTRIGGERRECEIVER
///
///      **Test Scope**
///
///      | Test the UcmTriggerReceiver functions.
///
///      **Test Design**
///
///      Google test with interfaces for class UcmTriggerReceiver.
///
/// @endverbatim

TEST(UtDaemonExeUcmTriggerReceiver, CallUcmTriggerReceiver)
{
    ara::crypto::daemon::UcmTriggerReceiver ucmTrigger;
    ucmTrigger();
    UcmTriggerReceiver::Terminate();
}

} // namespace test
}// namespace daemon
}// namespace crypto
} // namespace  ara
