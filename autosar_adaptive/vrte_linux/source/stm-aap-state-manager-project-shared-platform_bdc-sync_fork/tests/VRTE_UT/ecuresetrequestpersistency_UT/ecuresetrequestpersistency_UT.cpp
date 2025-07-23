//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/ecuresetrequestpersistency_UT/ecuresetrequestpersistency_UT.cpp
/// @brief     Unit test of CEcuResetPersistency class
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CEcuResetPersistency class.</ts_dd>

#include "external_interfaces/ecureset_request/ecuresetrequestpersistency.hpp"

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/processconfig.hpp"  // check
#include "bosch/vrte/stm/stringutils.hpp"
#include "bosch/vrte/stm/types.hpp"

// Mocks
#include "mocks/bosch/vrte/stm/mock_logging.h"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgReferee;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
namespace test
{

class CEcuResetPersistency_UT : public ::testing::Test
{
protected:
    void SetUp() override {}

    persistency::testing::CMockIPersistencyHandler m_handler;
    CEcuResetPersistency                           m_persistency{m_handler};
};

/// <dt>Description</dt><dd>Read persisted rapid shutdown session value which was set to "true".</dd>
/// <dt>Expected result</dt><dd>isRapidShutdownEnabled returns false.</dd>
TEST_F(CEcuResetPersistency_UT, isRapidShutdownEnabled_persisted_trueSucces)
{
    EXPECT_CALL(m_handler, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_RAPID_SHUTDOWN_ENABLED), Return(true)));

    EXPECT_TRUE(m_persistency.isRapidShutdownEnabled());
}

/// <dt>Description</dt><dd>Read persisted rapid shutdown session value which was set to "false".</dd>
/// <dt>Expected result</dt><dd>isRapidShutdownEnabled returns true.</dd>
TEST_F(CEcuResetPersistency_UT, isRapidShutdownEnabled_persisted_trueFails)
{
    EXPECT_CALL(m_handler, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_RAPID_SHUTDOWN_DISABLED), Return(true)));

    EXPECT_FALSE(m_persistency.isRapidShutdownEnabled());
}

/// <dt>Description</dt><dd>Read persisted rapid shutdown session but readFromFile() fails.</dd>
/// <dt>Expected result</dt><dd>isRapidShutdownEnabled returns true and an error trace is generated.</dd>
TEST_F(CEcuResetPersistency_UT, isRapidShutdownEnabled_persisted_falseFails)
{
    EXPECT_CALL(m_handler, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(false));

    bosch::vrte::stm::testing::CCaptureTraces traces;
    EXPECT_TRUE(m_persistency.isRapidShutdownEnabled());
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Error reading"));
}

/// <dt>Description</dt><dd>Call changeRapidShutdownFlag()</dd>
/// <dt>Expected result</dt><dd>Rapid Shutdown session value gets passed the parameter value for persistency.</dd>
TEST_F(CEcuResetPersistency_UT, clear_writeToFileSucceeds_valuesPassed)
{
    EXPECT_CALL(m_handler, writeToFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, PER_VALUE_RAPID_SHUTDOWN_ENABLED))
        .Times(1)
        .WillOnce(Return(true));
    EXPECT_CALL(m_handler, flush()).Times(1);

    m_persistency.changeRapidShutdownFlag(true);

    EXPECT_CALL(m_handler, writeToFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, PER_VALUE_RAPID_SHUTDOWN_DISABLED))
        .Times(1)
        .WillOnce(Return(true));
    EXPECT_CALL(m_handler, flush()).Times(1);

    m_persistency.changeRapidShutdownFlag(false);
}

/// <dt>Description</dt><dd>Call changeRapidShutdownFlag() but writeToFile fails.</dd>
/// <dt>Expected result</dt><dd>Error traces are generated.</dd>
TEST_F(CEcuResetPersistency_UT, clear_writeToFileFailsOnce_errorTrace)
{
    {
        EXPECT_CALL(m_handler, writeToFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, PER_VALUE_RAPID_SHUTDOWN_ENABLED))
            .Times(1)
            .WillOnce(Return(false));
        EXPECT_CALL(m_handler, flush()).Times(1);

        bosch::vrte::stm::testing::CCaptureTraces traces;
        m_persistency.changeRapidShutdownFlag(true);
        EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Error writing"));
    }
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
