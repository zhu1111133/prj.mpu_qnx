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
/// @file      tests/VRTE_UT/lookupdefaultimpl_UT/lookupdefaultimpl_UT.cpp
/// @brief     Unit test for CLookUpDefaultImpl
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit tests for the lookupdefault plugin.</ts_dd>

#include <gtest/gtest.h>

#include "lookupdefaultimpl.hpp"
#include "mocks/bosch/vrte/stm/cm/mock_component.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"

#include "bosch/vrte/stm/event.hpp"

using namespace bosch::vrte::stm;
using bosch::vrte::stm::cm::testing::CMockComponent;
using ::testing::_;
using ::testing::Invoke;

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern bosch::vrte::stm::pluginmanager::CIPlugin* plugin_init();
}
#endif

class CLookupDefaultImpl_Test : public ::testing::TestWithParam<std::tuple<uint64_t, const char*>>
{
protected:
    void SetUp()
    {
        m_plugin = std::make_shared<cm::CLookUpDefaultImpl>();
    }

    std::shared_ptr<cm::CLookUpDefaultImpl> m_plugin;
    CMockComponent                          m_component;
};

#ifndef STM_USES_STATIC_LINKING
/// <dt>Description</dt><dd>Initialize plugin</dd>
/// <dt>Expected result</dt><dd>Plugin is initialized</dd>
TEST_F(CLookupDefaultImpl_Test, initPlugin)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

/// <dt>Description</dt><dd>Test all possible state transitions.</dd>
/// <dt>Expected result</dt><dd>Expected states are reached.</dd>
TEST_P(CLookupDefaultImpl_Test, acceptEvent__Parameterized)
{
    cm::callback_t callback;
    m_plugin->registerComponent(&m_component);
    EXPECT_CALL(m_component, requestState(std::get<1>(GetParam()), _, _, _, _))
        .Times(1)
        .WillOnce(Invoke([this](const std::string& f_state, cm::ERequestMode, uint32_t, std::chrono::milliseconds,
                                bool) { m_plugin->requestCallback(&m_component, f_state, EStdReturnType::OK); }));
    m_plugin->acceptEvent(std::get<0>(GetParam()), "");
}

INSTANTIATE_TEST_CASE_P(Parameterized,
                        CLookupDefaultImpl_Test,
                        ::testing::Values(std::make_tuple(EV_OSM_RUN_ENTERED, "kOn"),
                                          std::make_tuple(EV_OSM_PREPARE_SHUTDOWN_ENTERED, "kOff"),
                                          std::make_tuple(EV_OSM_SHUTDOWN_ENTERED, "kOff")));

/// <dt>Description</dt><dd>Test that an event that is unknown to the plugin does not lead to a component state
/// request.</dd>
/// <dt>Expected result</dt><dd>No component state change request.</dd>
TEST_F(CLookupDefaultImpl_Test, acceptEvent_ivalidEvent_noRequest)
{
    m_plugin->registerComponent(&m_component);
    EXPECT_CALL(m_component, requestState(_, _, _, _, _)).Times(0);
    m_plugin->acceptEvent(EV_INVALID, "");
}

/// <dt>Description</dt><dd>Test that error is reported via callback function</dd>
/// <dt>Expected result</dt><dd>Error trace is generated </dd>
TEST_F(CLookupDefaultImpl_Test, acceptEvent__errorReportedByCM)
{
    m_plugin->registerComponent(&m_component);
    EXPECT_CALL(m_component, requestState("kOn", _, _, _, _)).Times(1);

    m_plugin->acceptEvent(EV_OSM_RUN_ENTERED, "");

    bosch::vrte::stm::testing::CCaptureTraces traces;
    m_plugin->requestCallback(&m_component, "", EStdReturnType::NOT_OK);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, ""));
}
