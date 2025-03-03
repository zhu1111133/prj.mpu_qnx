//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins

// Unit under Test
#define private public
#define protected public
#include "pipc/ReturnCode.hpp"
#undef private
#undef protected

// Regular includes
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;

namespace test
{
namespace pipc_ut
{
/**
 * @brief Basic function test.
 */
class ReturnCode_UT : public ::testing::Test
{
public:
    ReturnCode_UT()
    {
    }
};

/** @test Call to ToString. */
TEST_F(ReturnCode_UT, ToString)
{
    // Coding for coverage
    for (size_t i = 0; i < 100; i++)
    {
        ReturnCode ret = static_cast<ReturnCode>(i);
        static_cast<void>(ToString(ret));
    }
}

} // namespace pipc_ut
} // namespace test
