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
/// @file      tests/VRTE_UT/fsmexamplecomponentimpl_UT/fsmexamplecomponentimpl_UT.cpp
/// @brief     Unit test for fsmexamplecomponentimpl.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CFsmExampleComponent class.</ts_dd>

#include "mocks/bosch/vrte/stm/cm/mock_component.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"

#include "bosch/vrte/stm/event.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <memory>

#define private public
#include "fsmexamplecomponentimpl.hpp"
#undef private

#ifndef STM_USES_STATIC_LINKING
extern "C"
{
    extern bosch::vrte::stm::pluginmanager::CIPlugin* plugin_init();
}
#endif

using ::testing::_;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{
namespace test
{

using namespace pluginmanager;
using bosch::vrte::stm::cm::testing::CMockComponent;

class CFsmExampleComponentImpl_UT : public ::testing::Test
{

public:
    void SetUp() override
    {
        m_plugin = std::make_shared<cm::CFsmExampleComponent>();
    }

    std::shared_ptr<cm::CFsmExampleComponent> m_plugin;
    CMockComponent                            m_component;
};

#ifndef STM_USES_STATIC_LINKING
/// <dt>Description</dt><dd>Initialize plugin</dd>
/// <dt>Expected result</dt><dd>Plugin is initialized</dd>
TEST_F(CFsmExampleComponentImpl_UT, initPlugin)
{
    EXPECT_NE(nullptr, plugin_init());
}
#endif

class CFsmExampleComponentImpl_Parameterized_UT
    : public ::testing::WithParamInterface<std::tuple<uint64_t, const char*>>,
      public CFsmExampleComponentImpl_UT
{
};

/// <dt>Description</dt><dd>Test all possible state transitions.</dd>
/// <dt>Expected result</dt><dd>Expected states are reached.</dd>
TEST_P(CFsmExampleComponentImpl_Parameterized_UT, acceptEvent__Parameterized)
{
    m_plugin->registerComponent(&m_component);
    EXPECT_CALL(m_component, requestState(std::get<1>(GetParam()), _, _, _, _)).Times(1);
    m_plugin->acceptEvent(std::get<0>(GetParam()), "");
}

INSTANTIATE_TEST_CASE_P(Parameterized,
                        CFsmExampleComponentImpl_Parameterized_UT,
                        ::testing::Values(std::make_tuple(EV_EH_EXAMPLE_COMPONENT_REQUEST_OFF, "kOff"),
                                          std::make_tuple(EV_EH_EXAMPLE_COMPONENT_REQUEST_ON, "kOn"),
                                          std::make_tuple(EV_EH_EXAMPLE_COMPONENT_REQUEST_UPDATE, "kUpdate"),
                                          std::make_tuple(EV_EH_EXAMPLE_COMPONENT_REQUEST_MEMORY_TEST,
                                                          "kMemory_Test")));

/// <dt>Description</dt><dd>Reaction on invEV_CM_SET_COMPONENT_RESPONSE_TIMEOUT event.</dd>
/// <dt>Expected result</dt><dd>Set m_cmResponseTimeoutDuration from event data payload</dd>
TEST_F(CFsmExampleComponentImpl_UT, acceptEvent_setComponentResponseTimeoutFromConfiguration)
{
    m_plugin->registerComponent(&m_component);
    m_plugin->acceptEvent(EV_CM_SET_COMPONENT_RESPONSE_TIMEOUT, "1");
    EXPECT_EQ(m_plugin->m_cmResponseTimeoutDuration, std::chrono::milliseconds(1000));
}

/// <dt>Description</dt><dd>Reaction on invEV_CM_SET_COMPONENT_RESPONSE_TIMEOUT event.</dd>
/// <dt>Expected result</dt><dd>Get the error message when converting event data payload to uint32_t</dd>
TEST_F(CFsmExampleComponentImpl_UT, acceptEvent_setComponentResponseTimeoutFromConfigurationFailed)
{
    m_plugin->registerComponent(&m_component);

    bosch::vrte::stm::testing::CCaptureTraces traces;
    m_plugin->acceptEvent(EV_CM_SET_COMPONENT_RESPONSE_TIMEOUT, "abc");
    EXPECT_TRUE(
        traces.contains(CLogger::LogLevel::Error, "Converting cmResponseTimeoutDuration value to uint32_t failed"));
}

/// <dt>Description</dt><dd>Reaction on invalid event.</dd>
/// <dt>Expected result</dt><dd>No component state change request.</dd>
TEST_F(CFsmExampleComponentImpl_UT, acceptEvent_invalidEvent_ignored)
{
    m_plugin->registerComponent(&m_component);
    EXPECT_CALL(m_component, requestState(_, _, _, _, _)).Times(0);
    m_plugin->acceptEvent(EH_INTERNAL_INVALID, "");
}

/// <dt>Description</dt><dd>Test that reqCallback does not produce an error trace on return type OK.</dd>
/// <dt>Expected result</dt><dd>No trace generated.</dd>
TEST_F(CFsmExampleComponentImpl_UT, reqCallback_ReturnTypeOk_noMessage)
{
    m_plugin->registerComponent(&m_component);

    bosch::vrte::stm::testing::CCaptureTraces traces;
    m_plugin->requestCallback("any", EStdReturnType::OK);

    EXPECT_FALSE(traces.contains(CLogger::LogLevel::Error, ""));
}

/// <dt>Description</dt><dd>Test that reqCallback does produce an error trace on return type NOT_OK.</dd>
/// <dt>Expected result</dt><dd>Error trace generated.</dd>
TEST_F(CFsmExampleComponentImpl_UT, reqCallback_ReturnTypeNotOk_errorMessage)
{
    m_plugin->registerComponent(&m_component);

    bosch::vrte::stm::testing::CCaptureTraces traces;
    m_plugin->requestCallback("any", EStdReturnType::NOT_OK);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, ""));
}

/// <dt>Description</dt><dd>Accept prepare_shutdown event.</dd>
/// <dt>Expected result</dt><dd>Off state is reached.</dd>
TEST_F(CFsmExampleComponentImpl_UT, acceptEvent_evOsmPrepareShurdown_OffStateRequested)
{
    m_plugin->registerComponent(&m_component);
    EXPECT_CALL(m_component, requestState("kOn", _, _, _, _)).Times(1);

    m_plugin->acceptEvent(EV_EH_EXAMPLE_COMPONENT_REQUEST_ON, "");  // Change to ON State first

    EXPECT_CALL(m_component, requestState("kOff", _, _, _, _)).Times(1);

    m_plugin->acceptEvent((EV_OSM_PREPARE_SHUTDOWN_ENTERED),
                          "");  // Change to OFF State by sending osm prepare_shutdown event
}

/// <dt>Description</dt><dd>Accept prepare_shutdown event.</dd>
/// <dt>Expected result</dt><dd>Off state is reached from update state.</dd>
TEST_F(CFsmExampleComponentImpl_UT, acceptEvent_evOsmPrepareShurdown_OffStateRequested_FromUpdate)
{
    m_plugin->registerComponent(&m_component);
    EXPECT_CALL(m_component, requestState("kUpdate", ::testing::_, ::testing::_, ::testing::_, ::testing::_)).Times(1);

    m_plugin->acceptEvent(EV_EH_EXAMPLE_COMPONENT_REQUEST_UPDATE, "");  // Change to Update State first

    EXPECT_CALL(m_component, requestState("kOff", ::testing::_, ::testing::_, ::testing::_, ::testing::_)).Times(1);

    m_plugin->acceptEvent((EV_OSM_PREPARE_SHUTDOWN_ENTERED),
                          "");  // Change to OFF State by sending osm prepare_shutdown event
}

/// <dt>Description</dt><dd>Accept prepare_shutdown event.</dd>
/// <dt>Expected result</dt><dd>Off state is reached from memory test state.</dd>
TEST_F(CFsmExampleComponentImpl_UT, acceptEvent_evOsmPrepareShurdown_OffStateRequested_FromMemoryTest)
{
    m_plugin->registerComponent(&m_component);
    EXPECT_CALL(m_component, requestState("kMemory_Test", ::testing::_, ::testing::_, ::testing::_, ::testing::_))
        .Times(1);

    m_plugin->acceptEvent(EV_EH_EXAMPLE_COMPONENT_REQUEST_MEMORY_TEST, "");  // Change to Memory Test State first

    EXPECT_CALL(m_component, requestState("kOff", ::testing::_, ::testing::_, ::testing::_, ::testing::_)).Times(1);

    m_plugin->acceptEvent((EV_OSM_PREPARE_SHUTDOWN_ENTERED),
                          "");  // Change to OFF State by sending osm prepare_shutdown event
}

/// <dt>Description</dt><dd>Accept state request Off then On.</dd>
/// <dt>Expected result</dt><dd>Off state and then On state is reached.</dd>
TEST_F(CFsmExampleComponentImpl_UT, acceptEvent_switchToOnFromOff)
{
    m_plugin->registerComponent(&m_component);
    EXPECT_CALL(m_component, requestState("kOff", _, _, _, _)).Times(1);

    m_plugin->acceptEvent(EV_EH_EXAMPLE_COMPONENT_REQUEST_OFF, "");  // Change to OFF State

    EXPECT_CALL(m_component, requestState("kOn", _, _, _, _)).Times(1);

    m_plugin->acceptEvent(EV_EH_EXAMPLE_COMPONENT_REQUEST_ON, "");  // Then change to ON State first
}

}  // namespace test
}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
