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

#include "common.hpp"
#include "pipc/field/LoanSubscriber.hpp"
#include "pipc/network/Listener.hpp"
#include "pipc/rte/App.hpp"

#include "gtest/gtest.h"
#include <iostream>

/// @defgroup BT_Lib_Subscriber_B_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Lib_Subscriber_B
///     :id: TS_BT_Lib_Subscriber_B
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///             TODO
///
///         **Test Design**
///             TODO
///
///         .. doxygengroup:: BT_Lib_Subscriber_B_Test_Cases
///             :project: PIPC
/// @endverbatim
class BT_Lib_Subscriber_B : public testing::Test
{
public:
    BT_Lib_Subscriber_B()
    {
        // TODO
    }

    ~BT_Lib_Subscriber_B()
    {
        // TODO
    }
};

/// @addtogroup BT_Lib_Subscriber_B_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: TODO**
///
/// **Test Steps**
///     TODO
///
/// **Expected Result:**
///     TODO
/// @endverbatim
TEST_F(BT_Lib_Subscriber_B, TODO)
{
    // TODO
    ASSERT_EQ(true, true);
}
