//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "common.hpp"

#include "gtest/gtest.h"
#include <iostream>

TEST(BT_sd_rpc_loan_app2_2, Connect_Request_Reply)
{
    BarrierAppAborted1.wait();
    app2Scenario(false);
}
