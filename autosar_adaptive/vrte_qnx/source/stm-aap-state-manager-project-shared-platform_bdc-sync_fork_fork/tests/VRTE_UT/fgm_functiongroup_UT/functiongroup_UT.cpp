//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/fgm_functiongroup_UT/functiongroup_UT.cpp
/// @brief     TestCase implementation of function group class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/fgm/mock_ifunctiongroupmanager.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_thread.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_ipluginmanager.hpp"

#define protected public
#include "bosch/vrte/stm/fgm/functiongroup.cpp"
#undef protected

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Return;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

/// @brief Subclass of CFunctionGroup in order to implement some pure-virtual methods.
class CFunctionGroupTest : public fgm::CFunctionGroup
{
public:
    CFunctionGroupTest(const String& f_name, eh::CIEventHandler& f_eh, fgm::CIFunctionGroupManager& f_fgm)
        : fgm::CFunctionGroup(f_name, f_eh, f_fgm)
    {
    }

    void stateChangeResult(const bosch::vrte::stm::String& /*f_fgName*/,
                           const bosch::vrte::stm::String& /*f_state*/,
                           bool /*f_success*/)
    {
    }
    void setState(const bosch::vrte::stm::String& /*f_state*/) {}
    void requestGetInitialMachineStateTransitionResult() {}
    void stopEventHandling(){};
};

/// @defgroup FunctionGroup_Test FunctionGroup unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: FunctionGroup_Test
///     :id: TS_UNIT_FunctionGroup_Test
///     :tags: test_interface
///
///     Tests acceptEvent, getName and handleEvent methods of FunctionGroup class.
///
/// @endverbatim
class FunctionGroup_Test : public ::StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }

protected:
    eh::CIEventHandlerMockDelegate           m_eh;
    fgm::testing::CMockIFunctionGroupManager m_fgm;
};

TEST_F(FunctionGroup_Test, getName)
{
    EXPECT_CALL(*g_mockCEventLoop, start());
    EXPECT_CALL(*g_mockCEventLoop, stop());

    CFunctionGroupTest fg("Name", m_eh, m_fgm);

    EXPECT_EQ(0, strcmp(fg.getName().c_str(), "Name"));
}

TEST_F(FunctionGroup_Test, acceptEvent)
{
    EXPECT_CALL(*g_mockCEventLoop, start());
    EXPECT_CALL(*g_mockCEventLoop, stop());

    CFunctionGroupTest fg("Name", m_eh, m_fgm);

    EXPECT_CALL(*g_mockCEventLoop, push(42, bosch::vrte::stm::String("some-string")));
    fg.acceptEvent(42, "some-string");
}

TEST_F(FunctionGroup_Test, handleEvent_noPlugin)
{
    EXPECT_CALL(*g_mockCEventLoop, start());
    EXPECT_CALL(*g_mockCEventLoop, stop());

    CFunctionGroupTest fg("Name", m_eh, m_fgm);
    fg.handleEvent(42, "some-string");
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
