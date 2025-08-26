//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/eh_eventnames_UT/eventnames_UT.cpp
/// @brief     Unit tests for the STM class eh::CEventNames
/// @copyright Robert Bosch GmbH 2018-2023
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

/// @defgroup CEventNames_Test CEventNames unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CEventNames_Test
///     :id: TS_UNIT_CEventNames_Test
///     :tags: test_req_based
///
///     Tests add and get functions of EventName class in NOK and Ok scenarios.
///
///     .. doxygengroup:: CEventNames_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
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

/// @addtogroup CEventNames_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: add__withNotExistingEvent__returnTrue**
/// 
/// Description: 
///       At call of add() with not existing event.
/// Expected Result:
///       Return true.
///
/// @endverbatim
TEST_F(CEventNames_Test, add__withNotExistingEvent__returnTrue)
{
    uint64_t event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));
    bosch::vrte::stm::String eventName = "Test Event Name";

    EXPECT_TRUE(m_eventNames.add(event, eventName));
}

/// @addtogroup CEventNames_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: add__withAlreadyExistingEvent__returnFalse**
/// 
/// Description: 
///       At call of add() with already existing event.
/// Expected Result:
///       Return false.
///
/// @endverbatim
TEST_F(CEventNames_Test, add__withAlreadyExistingEvent__returnFalse)
{
    uint64_t event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));
    bosch::vrte::stm::String eventName = "Test Event Name";
    EXPECT_TRUE(m_eventNames.add(event, eventName));
    EXPECT_FALSE(m_eventNames.add(event, eventName));
}

/// @addtogroup CEventNames_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: get__withExistingEvent__returnTrueWithEventName**
/// 
/// Description: 
///       At call of get() with existing event.
/// Expected Result:
///       Return true with event name.
///
/// @endverbatim
TEST_F(CEventNames_Test, get__withExistingEvent__returnTrueWithEventName)
{
    uint64_t event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));
    bosch::vrte::stm::String eventName = "Test Event Name";
    EXPECT_TRUE(m_eventNames.add(event, eventName));

    bosch::vrte::stm::String ExpectedEventName;

    EXPECT_TRUE(m_eventNames.get(event, ExpectedEventName));

    EXPECT_STREQ("Test Event Name", ExpectedEventName.c_str());
}

/// @addtogroup CEventNames_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: get__withNotExistingEvent__returnFalseWithDecodedEventMaskPattern**
/// 
/// Description: 
///       At call of get() with not existing event.
/// Expected Result:
///       Return false with decoded event mask pattern.
///
/// @endverbatim
TEST_F(CEventNames_Test, get__withNotExistingEvent__returnFalseWithDecodedEventMaskPattern)
{
    uint64_t event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xBEEFDEAD1UL << EV_OFFS_DATA));

    bosch::vrte::stm::String eventName;

    EXPECT_FALSE(m_eventNames.get(event, eventName));

    EXPECT_STREQ("<1|EH|0x1|0x7FFF|0xBEEFDEAD1>", eventName.c_str());
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
