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
/// @file      tests/VRTE_UT/triggerinternalstatesimpl_UT/triggerinternalstatesimpl_UT.cpp
/// @brief     Unit test of CTriggerInternalStates class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CTriggerInternalStates class.</ts_dd>

#include "external_interfaces/trigger_internal_states/triggerinternalstatesimpl.hpp"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"

#include <ara/core/array.h>

#include <cstdint>
#include <gtest/gtest.h>
#include <memory>
#include <tuple>

using ::testing::_;
using ::testing::Return;

namespace bosch
{
namespace vrte
{
namespace sm
{
namespace skeleton
{
// Initialization of set-handler hook
triggerinGenericSetHandler_t TriggerIn_GenericSkeletonMock::m_triggerinGenericSetHandler{nullptr};

struct TriggerIn_GenericSkeletonMock::OfferServiceReturn TriggerIn_GenericSkeletonMock::offerServiceReturn;
struct TriggerIn_GenericSkeletonMock::NotifierReturn     TriggerIn_GenericSkeletonMock::notifierReturn;
}  // namespace skeleton
}  // namespace sm
namespace stm
{
namespace eh
{
namespace test
{

/// @brief : Test Fixture class for testing CTriggerInternalStates
class CTriggerInternalStates_UT : public ::testing::Test
{
public:
    void SetUp() override {}

    void TearDown() override {}

    eh::testing::CMockEventHandler          m_eh;
    std::shared_ptr<CTriggerInternalStates> m_testObj;
};

/// @brief : Test fixture with parameterized test support for testing CTriggerInternalStates
class CTriggerInternalStates_TestStateTrigger
    : public ::testing::WithParamInterface<std::tuple<bosch::vrte::sm::GenericStateRequestType, uint64_t, uint32_t>>,
      public CTriggerInternalStates_UT
{
};

/// <dt>Description</dt><dd> Create instance and register handlers</dd>
/// <dt>Expected result</dt><dd> Instance is created and handler is installed</dd>
TEST_F(CTriggerInternalStates_UT, instanceCreated)
{
    m_testObj = std::make_shared<CTriggerInternalStates>(m_eh);
    ASSERT_NE(bosch::vrte::sm::skeleton::TriggerIn_GenericSkeletonMock::m_triggerinGenericSetHandler, nullptr);
}

/// <dt>Description</dt><dd>At construction OfferService fails</dd>
/// <dt>Expected result</dt><dd>Situation is logged</dd>
TEST_F(CTriggerInternalStates_UT, offerServiceFails_logIsPrinted)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;
    bosch::vrte::sm::skeleton::TriggerIn_GenericSkeletonMock::offerServiceReturn.setError();
    m_testObj = std::make_shared<CTriggerInternalStates>(m_eh);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "OfferService failed: "));
}

/// <dt>Description</dt><dd>Reaction on receiving invalid request</dd>
/// <dt>Expected result</dt><dd> Request is ignored</dd>
TEST_F(CTriggerInternalStates_UT, invalidRequest)
{
    m_testObj = std::make_shared<CTriggerInternalStates>(m_eh);
    ASSERT_NE(bosch::vrte::sm::skeleton::TriggerIn_GenericSkeletonMock::m_triggerinGenericSetHandler, nullptr);
    bosch::vrte::sm::GenericStateRequestType request{
        static_cast<bosch::vrte::sm::RequestedSubComponentType>(3), {"", ""}, {}};

    bosch::vrte::sm::skeleton::TriggerIn_GenericSkeletonMock::m_triggerinGenericSetHandler(request);
}

/// <dt>Description</dt><dd>Reaction on receiving request for osm/cm state change</dd>
/// <dt>Expected result</dt><dd> Configured event for the state change request is triggered</dd>
TEST_P(CTriggerInternalStates_TestStateTrigger, handleSet)
{
    EXPECT_CALL(m_eh, acceptEvent(std::get<1>(GetParam()), _)).Times(std::get<2>(GetParam()));
    m_testObj = std::make_shared<CTriggerInternalStates>(m_eh);
    ASSERT_NE(bosch::vrte::sm::skeleton::TriggerIn_GenericSkeletonMock::m_triggerinGenericSetHandler, nullptr);
    // call the registered set handler
    bosch::vrte::sm::skeleton::TriggerIn_GenericSkeletonMock::m_triggerinGenericSetHandler(std::get<0>(GetParam()));
};

INSTANTIATE_TEST_CASE_P(
    internalStateTrigger,
    CTriggerInternalStates_TestStateTrigger,
    ::testing::Values(
        std::make_tuple(bosch::vrte::sm::GenericStateRequestType{bosch::vrte::sm::RequestedSubComponentType::kOsm,
                                                                 bosch::vrte::sm::RequestedComponentStateType{"", ""},
                                                                 bosch::vrte::sm::RequestedOsmStateType::kCalibrate},
                        bosch::vrte::stm::EV_EH_OSM_REQUEST_STATE_CALIBRATE,
                        1),
        std::make_tuple(bosch::vrte::sm::GenericStateRequestType{bosch::vrte::sm::RequestedSubComponentType::kOsm,
                                                                 bosch::vrte::sm::RequestedComponentStateType{"", ""},
                                                                 bosch::vrte::sm::RequestedOsmStateType::kRun},
                        bosch::vrte::stm::EV_EH_OSM_REQUEST_STATE_RUN,
                        1),
        std::make_tuple(bosch::vrte::sm::GenericStateRequestType{bosch::vrte::sm::RequestedSubComponentType::kOsm,
                                                                 bosch::vrte::sm::RequestedComponentStateType{"", ""},
                                                                 bosch::vrte::sm::RequestedOsmStateType::kDiagnostic},
                        bosch::vrte::stm::EV_EH_OSM_REQUEST_STATE_DIAGNOSTIC,
                        1),
        std::make_tuple(bosch::vrte::sm::GenericStateRequestType{bosch::vrte::sm::RequestedSubComponentType::kOsm,
                                                                 bosch::vrte::sm::RequestedComponentStateType{"", ""},
                                                                 bosch::vrte::sm::RequestedOsmStateType::kInit},
                        0,
                        0),
        std::make_tuple(bosch::vrte::sm::GenericStateRequestType{bosch::vrte::sm::RequestedSubComponentType::kCm,
                                                                 bosch::vrte::sm::RequestedComponentStateType{
                                                                     "ExampleComponent", "Off"},
                                                                 bosch::vrte::sm::RequestedOsmStateType{}},
                        bosch::vrte::stm::EV_EH_EXAMPLE_COMPONENT_REQUEST_OFF,
                        1),
        std::make_tuple(bosch::vrte::sm::GenericStateRequestType{bosch::vrte::sm::RequestedSubComponentType::kCm,
                                                                 bosch::vrte::sm::RequestedComponentStateType{
                                                                     "ExampleComponent", "On"},
                                                                 bosch::vrte::sm::RequestedOsmStateType{}},
                        bosch::vrte::stm::EV_EH_EXAMPLE_COMPONENT_REQUEST_ON,
                        1),
        std::make_tuple(bosch::vrte::sm::GenericStateRequestType{bosch::vrte::sm::RequestedSubComponentType::kCm,
                                                                 bosch::vrte::sm::RequestedComponentStateType{
                                                                     "ExampleComponent", "Update"},
                                                                 bosch::vrte::sm::RequestedOsmStateType{}},
                        bosch::vrte::stm::EV_EH_EXAMPLE_COMPONENT_REQUEST_UPDATE,
                        1),
        std::make_tuple(bosch::vrte::sm::GenericStateRequestType{bosch::vrte::sm::RequestedSubComponentType::kCm,
                                                                 bosch::vrte::sm::RequestedComponentStateType{
                                                                     "ExampleComponent", "MemoryTest"},
                                                                 bosch::vrte::sm::RequestedOsmStateType{}},
                        bosch::vrte::stm::EV_EH_EXAMPLE_COMPONENT_REQUEST_MEMORY_TEST,
                        1),
        std::make_tuple(bosch::vrte::sm::GenericStateRequestType{bosch::vrte::sm::RequestedSubComponentType::kCm,
                                                                 bosch::vrte::sm::RequestedComponentStateType{
                                                                     "ExampleComponent", "Invalid"},
                                                                 bosch::vrte::sm::RequestedOsmStateType{}},
                        0,
                        0),
        std::make_tuple(bosch::vrte::sm::GenericStateRequestType{bosch::vrte::sm::RequestedSubComponentType::kCm,
                                                                 bosch::vrte::sm::RequestedComponentStateType{
                                                                     "Invalid", "Invalid"},
                                                                 bosch::vrte::sm::RequestedOsmStateType{}},
                        0,
                        0)));

/// <dt>Description</dt><dd>Accept Event from EH</dd>
/// <dt>Expected result</dt><dd> No action</dd>
TEST_F(CTriggerInternalStates_UT, acceptEventFromEh)
{
    m_testObj = std::make_shared<CTriggerInternalStates>(m_eh);
    ASSERT_NE(bosch::vrte::sm::skeleton::TriggerIn_GenericSkeletonMock::m_triggerinGenericSetHandler, nullptr);
    m_testObj->acceptEventFromEh(0, "");
}

/// <dt>Description</dt><dd>At construction notifier update and register set handler fails</dd>
/// <dt>Expected result</dt><dd>Error traces is logged</dd>
TEST_F(CTriggerInternalStates_UT, NotifierUpdateAndRegisterSetHandlerError)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;
    bosch::vrte::sm::skeleton::TriggerIn_GenericSkeletonMock::notifierReturn.setError();
    m_testObj = std::make_shared<CTriggerInternalStates>(m_eh);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Update failed: "));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "RegisterSetHandler failed: "));
}
}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
