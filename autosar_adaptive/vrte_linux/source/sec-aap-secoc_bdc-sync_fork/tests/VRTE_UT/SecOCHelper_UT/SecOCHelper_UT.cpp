//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility model or design.
//
//*********************************************************************************************************************
/// @file
/// @brief     Unit test for SecOCHelper
/// @author    VRTE security team
/// @copyright 2021
///

#include <secoc/SecOCHelper.hpp>

#include <gmock/gmock.h> //This is a standard header file required to utilize gtest features.
#include <gtest/gtest.h> //This is a standard header file required to utilize gmock features.

/// @defgroup  SecOCHelperUnitTest Unit Test of SecOCHelper
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SecOCHelper_UT
///      :id: TS_SecOCHelper_UT
///      :status: accepted
///      :tests: 
///
///      **Test Scope**
///
///          This unit test case is to verify the functionality of SecOCHelper
///
///      **Test Design**
///
///          Entire SecOCHelper.hpp and cpp file is treated as a unit and Unit testing is carried out.
///          These are tested with GTest
///
///      **Test cases**
///
///      .. doxygengroup:: SecOCHelper_Unit_Test_Cases
///         :project: sec-aap-secoc
///
/// @endverbatim
/// @}

using namespace bosch::vrte::sec::secoc;
using namespace ara::com::secoc;

namespace testing
{

namespace SecOCHelper_UT
{

TEST(SecOCHelper_UT, getMinBytesToStoreBits)
{
  ASSERT_EQ(0, getMinBytesToStoreBits(0));
  ASSERT_EQ(1, getMinBytesToStoreBits(1));
  ASSERT_EQ(1, getMinBytesToStoreBits(8));
  ASSERT_EQ(2, getMinBytesToStoreBits(9));
  ASSERT_EQ(8, getMinBytesToStoreBits(64));
}

TEST(SecOCHelper_UT, getCompleteFvAsPerLength_invalidInput_fvToSmall)
{
  FVContainer fvc{64U, {0xAA}};
  auto res = getCompleteFvAsPerLength(fvc, 8U);

  ASSERT_FALSE(res.HasValue());
}

TEST(SecOCHelper_UT, getCompleteFvAsPerLength_invalidInput_expectedFVLongerThanInput)
{
  FVContainer fvc{8U, {0xAA}};
  auto res = getCompleteFvAsPerLength(fvc, 12U);

  ASSERT_FALSE(res.HasValue());
}

TEST(SecOCHelper_UT, getCompleteFvAsPerLength_64BitTo8Bit)
{
  FVContainer fvc{64U, {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x11, 0x22}};
  auto res = getCompleteFvAsPerLength(fvc, 8U);

  ASSERT_TRUE(res.HasValue());
  ASSERT_EQ(8U, res.Value().length);
  ASSERT_EQ(1U, res.Value().value.size());
  ASSERT_EQ(0x22, res.Value().value[0]);
}
TEST(SecOCHelper_UT, getCompleteFvAsPerLength_64BitTo12Bit)
{
  FVContainer fvc{64U, {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x11, 0x22}};
  auto res = getCompleteFvAsPerLength(fvc, 12U);

  ASSERT_TRUE(res.HasValue());
  ASSERT_EQ(12U, res.Value().length);
  ASSERT_EQ(2U, res.Value().value.size());
  ASSERT_EQ(0x12, res.Value().value[0]);
  ASSERT_EQ(0x20, res.Value().value[1]);
}

TEST(SecOCHelper_UT, getCompleteFvAsPerLength_16BitTo12Bit)
{
  FVContainer fvc{16U, {0xAA, 0xBB}};
  auto res = getCompleteFvAsPerLength(fvc, 12U);

  ASSERT_TRUE(res.HasValue());
  ASSERT_EQ(12U, res.Value().length);
  ASSERT_EQ(2U, res.Value().value.size());
  ASSERT_EQ(0xAB, res.Value().value[0]);
  ASSERT_EQ(0xB0, res.Value().value[1]);
}

} // namespace SecOCHelper_UT
} // namespace testing

int main(int argc, char** argv)
{
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);
  return RUN_ALL_TESTS();
}
