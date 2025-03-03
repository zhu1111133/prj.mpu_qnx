/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         tests/APP_UT/app/otaclient/ucmm_hanlder_UT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <gtest/gtest.h>
#include "ucmm_hanlder.hpp"

using namespace bosch::bsw::otaclient;
using namespace std;

class UCMMHanlder_Test : public ::testing::Test
{
protected:
    virtual void TearDown()
    {
    }
    virtual void SetUp()
    {
    }

    UCMMHanlder ucmmHanlder;
};

TEST_F(UCMMHanlder_Test, TestName)
{
}
