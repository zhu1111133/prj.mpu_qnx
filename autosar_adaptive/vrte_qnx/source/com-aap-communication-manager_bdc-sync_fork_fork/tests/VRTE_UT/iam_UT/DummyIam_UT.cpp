//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "iam/DummyIam.hpp"

#include <gtest/gtest.h>

using namespace com::iam;

namespace test
{
namespace iam_ut
{
namespace iam
{
/// @defgroup DummyIam_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: DummyIam_UT
///     :id: TS_UT_DummyIam
///     :status: accepted
///     :tests: SC_COM_IAM
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of DummyIam.
///
///     **Test Design**
///
///         Call methods of DummyIam and check the results.
///
///     .. doxygengroup:: DummyIam_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim

/// @addtogroup DummyIam_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: DummyIam Interface**
///
/// **Test Steps**
///  1. Call methods of DummyIam.
///
/// **Expected Result**
///  1. DummyIam methods return always true.
///
/// @endverbatim
TEST(DummyIam_UT, TestDummy)
{
    DummyIam dummy;
    EXPECT_TRUE(dummy.isOfferGranted(OfferGrantInfo{}));
    EXPECT_TRUE(dummy.isFindGranted(FindGrantInfo{}));
    EXPECT_TRUE(dummy.isProviderComponentGranted(ComponentGrantInfo{}));
    EXPECT_TRUE(dummy.isRequiredComponentGranted(ComponentGrantInfo{}));
}
} // namespace iam
} // namespace iam_ut
} // namespace test
