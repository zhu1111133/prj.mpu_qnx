/*!
 * \file
 *
 * \brief      unit test for P2PeakMeasurementHandler
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// process headers
#include "DoIP_P2PeakMeasurementHandler.h"

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::_;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

namespace dia {

namespace doip {

class P2PeakMeasurementHandler_UT
   : public ::testing::Test
{
protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

// This test is for coverage of static void onRxMsg( DoIP_Channel* f_channel_p ) for the case that f_channel_p is nullptr
// There is no EXPECT_CALL or similar possible for this use case.
TEST_F( P2PeakMeasurementHandler_UT, onRxMsg_f_channel_p_is_nullptr )
{
   DoIP_Channel* channel_p { nullptr };

   mP2PeakMeasurementHandler.onRxMsg( channel_p );
}

} // namespace doip

} // namespace dia
