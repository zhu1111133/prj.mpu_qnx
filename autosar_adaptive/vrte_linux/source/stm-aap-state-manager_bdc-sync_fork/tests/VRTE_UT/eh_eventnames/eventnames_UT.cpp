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
/// @file      tests/VRTE_UT/eh_eventnames/eventnames_UT.cpp
/// @brief     Unit tests for the STM class eh::CEventNames
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit tests for the STM class eh::CEventNames.</ts_dd>

#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"

#include <gtest/gtest.h>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

class CEventNames_Test : public ::testing::Test
{
public:
    CEventNames_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

protected:
    eh::CEventNames m_eventNames;
};

/// <dt>Description</dt><dd>At call of add() with not existing event</dd>
/// <dt>Expected result</dt><dd>Return true</dd>
TEST_F(CEventNames_Test, add__withNotExistingEvent__returnTrue)
{
    uint64_t event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));
    std::string eventName = "Test Event Name";

    EXPECT_TRUE(m_eventNames.add(event, eventName));
}

/// <dt>Description</dt><dd>At call of add() with already existing event</dd>
/// <dt>Expected result</dt><dd>Return false</dd>
TEST_F(CEventNames_Test, add__withAlreadyExistingEvent__returnFalse)
{
    uint64_t event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));
    std::string eventName = "Test Event Name";

    EXPECT_FALSE(m_eventNames.add(event, eventName));
}

/// <dt>Description</dt><dd>At call of get() with existing event</dd>
/// <dt>Expected result</dt><dd>Return true with event name</dd>
TEST_F(CEventNames_Test, get__withExistingEvent__returnTrueWithEventName)
{
    uint64_t event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));

    std::string eventName;

    EXPECT_TRUE(m_eventNames.get(event, eventName));

    EXPECT_STREQ("Test Event Name", eventName.c_str());
}

/// <dt>Description</dt><dd>At call of get() with not existing event</dd>
/// <dt>Expected result</dt><dd>Return false with decoded event mask pattern</dd>
TEST_F(CEventNames_Test, get__withNotExistingEvent__returnFalseWithDecodedEventMaskPattern)
{
    uint64_t event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xBEEFDEAD1UL << EV_OFFS_DATA));

    std::string eventName;

    EXPECT_FALSE(m_eventNames.get(event, eventName));

    EXPECT_STREQ("<1|EH|0x1|0x7FFF|0xBEEFDEAD1>", eventName.c_str());
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
