//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      oneshot.cpp
/// @brief     Simple one shot application
/// @copyright Robert Bosch GmbH 2018
/// @author    Arnaud Riess
//=============================================================================


#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "bosch/vrte/exm/StateClient.hpp"
#include "mocks/Mock_IStateClientNotificator.hpp"

namespace exm 
{
namespace testing 
{

/// \test [SWS_EM_02297]Try to use State Client interface when Process not configured with the role SM
TEST(OneShotApplication, SetStateWhenNoSM)
{
    ::bosch::vrte::exm::StateClient stateClient;
    ::testing::NiceMock<Mock_IStateClientNotificator> notified;
    bosch::vrte::exm::StateClientResult result = stateClient.SetState("Diagnostics", "Workshop", notified);
    ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::CHANNEL_ERROR);

}
}
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    TEST_START("state_client_ifs_one_shot_dummy");

    int result = RUN_ALL_TESTS();
    if (result != 0) 
    {
      TEST_FAILED("One or more test cases failed.");
    }
    else
    {
        TEST_PASSED();
    }

    return result;
}