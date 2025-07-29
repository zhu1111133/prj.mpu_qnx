//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/common_event/event_UT.cpp
/// @brief     Unit tests for functions in the event header.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for functions in the event header.</ts_dd>

#include "bosch/vrte/stm/event.hpp"

#include <gtest/gtest.h>

using namespace bosch::vrte::stm;

/// <dt>Description</dt><dd>Check an empty fg list and an empty state.</dd>
/// <dt>Expected result</dt><dd>Returns only the state add separator.</dd>
TEST(Events_Test, CreateFGRequestData_emptyVecAndEmptyString_onlySeparator)
{
    std::string result{FUNCTION_GROUP_STATE_ADD_DELIMITER};
    EXPECT_STREQ(CreateFGRequestData({}, "").c_str(), result.c_str());
}

/// <dt>Description</dt><dd>Check an fg list and a state.</dd>
/// <dt>Expected result</dt><dd>Returns all fgs and the state as a joined string.</dd>
TEST(Events_Test, CreateFGRequestData_fullVecAndState_joinedString)
{
    std::string result =
        std::string("Fg1") + FUNCTION_GROUP_LIST_DELIMITER + "FG2" + FUNCTION_GROUP_STATE_ADD_DELIMITER + "State";
    EXPECT_STREQ(CreateFGRequestData({"Fg1", "FG2"}, "State").c_str(), result.c_str());
}

/// <dt>Description</dt><dd>Check an empty string.</dd>
/// <dt>Expected result</dt><dd>Returns false, as empty string cannot be parsed.</dd>
TEST(Events_Test, ParseFGRequestData_emptyString_false)
{
    std::vector<std::string> fgNames;
    std::string              state;
    EXPECT_FALSE(ParseFGRequestData("", fgNames, state));
}

/// <dt>Description</dt><dd>Check a valid string with one fg.</dd>
/// <dt>Expected result</dt><dd>Returns one fg in list and the state.</dd>
TEST(Events_Test, ParseFGRequestData_oneFg_success)
{
    std::vector<std::string> fgNames;
    std::string              state;
    EXPECT_TRUE(ParseFGRequestData(std::string("FG1") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "State", fgNames, state));
    EXPECT_EQ(fgNames.size(), 1);
    EXPECT_STREQ(fgNames[0].c_str(), "FG1");
    EXPECT_STREQ(state.c_str(), "State");
}

/// <dt>Description</dt><dd>Check a valid string with two fgs.</dd>
/// <dt>Expected result</dt><dd>Returns two fgs in list and the state.</dd>
TEST(Events_Test, ParseFGRequestData_twoFgs_success)
{
    std::vector<std::string> fgNames;
    std::string              state;
    EXPECT_TRUE(ParseFGRequestData(std::string("FG1") + FUNCTION_GROUP_LIST_DELIMITER + "FG2" +
                                       FUNCTION_GROUP_STATE_ADD_DELIMITER + "State",
                                   fgNames, state));
    EXPECT_EQ(fgNames.size(), 2);
    EXPECT_STREQ(fgNames[0].c_str(), "FG1");
    EXPECT_STREQ(fgNames[1].c_str(), "FG2");
    EXPECT_STREQ(state.c_str(), "State");
}

/// <dt>Description</dt><dd>Check a valid string with no fgs.</dd>
/// <dt>Expected result</dt><dd>Returns an empty fg list and the state.</dd>
TEST(Events_Test, ParseFGRequestData_noFgs_success)
{
    std::vector<std::string> fgNames;
    std::string              state;
    EXPECT_TRUE(ParseFGRequestData(FUNCTION_GROUP_STATE_ADD_DELIMITER + std::string("State"), fgNames, state));
    EXPECT_EQ(fgNames.size(), 0);
    EXPECT_STREQ(state.c_str(), "State");
}

/// <dt>Description</dt><dd>Call strevent() with EV_INVALID</dd>
/// <dt>Expected result</dt><dd>Returns <EV_INVALID>.</dd>
TEST(Events_Test, strevent_invalidEvent_correctString)
{
    std::string str = strevent(EV_INVALID);
    EXPECT_EQ(str, "<EV_INVALID>");
}

/// <dt>Description</dt><dd>Call strevent() for every component.</dd>
/// <dt>Expected result</dt><dd>Return value contains component name.</dd>
TEST(Events_Test, strevent_validEvents_correctString)
{
    uint64_t    EV_STATEMACHINE_2 = 2UL << EV_OFFS_STATEMACHINE;
    std::string str;

    uint64_t EV_CM_DATA_BEEF = EV_VERSION | EV_CM | EV_MASK_LOGGING | EV_STATEMACHINE_2 | 0xBEEF;
    str                      = strevent(EV_CM_DATA_BEEF);
    EXPECT_EQ(str, "<1|CM|0x1|0x0002|0x00000BEEF>");

    uint64_t EV_EH_DATA_BEEF = EV_VERSION | EV_EH | EV_MASK_LOGGING | EV_STATEMACHINE_2 | 0xBEEF;
    str                      = strevent(EV_EH_DATA_BEEF);
    EXPECT_EQ(str, "<1|EH|0x1|0x0002|0x00000BEEF>");

    uint64_t EV_OSM_DATA_BEEF = EV_VERSION | EV_OSM | EV_MASK_LOGGING | EV_STATEMACHINE_2 | 0xBEEF;
    str                       = strevent(EV_OSM_DATA_BEEF);
    EXPECT_EQ(str, "<1|OSM|0x1|0x0002|0x00000BEEF>");

    uint64_t EV_FGM_DATA_BEEF = EV_VERSION | EV_FGM | EV_MASK_LOGGING | EV_STATEMACHINE_2 | 0xBEEF;
    str                       = strevent(EV_FGM_DATA_BEEF);
    EXPECT_EQ(str, "<1|FGM|0x1|0x0002|0x00000BEEF>");

    uint64_t EV_SM_DATA_BEEF = EV_VERSION | EV_SM | EV_MASK_LOGGING | EV_STATEMACHINE_2 | 0xBEEF;
    str                      = strevent(EV_SM_DATA_BEEF);
    EXPECT_EQ(str, "<1|SM|0x1|0x0002|0x00000BEEF>");

    uint64_t EV_PLG_DATA_BEEF = EV_VERSION | EV_PLG | EV_MASK_LOGGING | EV_STATEMACHINE_2 | 0xBEEF;
    str                       = strevent(EV_PLG_DATA_BEEF);
    EXPECT_EQ(str, "<1|PLG|0x1|0x0002|0x00000BEEF>");

    uint64_t EV_NM_DATA_BEEF = EV_VERSION | EV_NM | EV_MASK_LOGGING | EV_STATEMACHINE_2 | 0xBEEF;
    str                      = strevent(EV_NM_DATA_BEEF);
    EXPECT_EQ(str, "<1|NM|0x1|0x0002|0x00000BEEF>");

    uint64_t EV_SH_DATA_BEEF = EV_VERSION | EV_SH | EV_MASK_LOGGING | EV_STATEMACHINE_2 | 0xBEEF;
    str                      = strevent(EV_SH_DATA_BEEF);
    EXPECT_EQ(str, "<1|SH|0x1|0x0002|0x00000BEEF>");

    str = strevent(EV_EH_DATA_BEEF, "test");
    EXPECT_EQ(str, "<1|EH|0x1|0x0002|0x00000BEEF><test>");
}
