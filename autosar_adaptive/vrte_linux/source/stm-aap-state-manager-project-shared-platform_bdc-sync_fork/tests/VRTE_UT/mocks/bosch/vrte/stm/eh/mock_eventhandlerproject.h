//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
//=============================================================================

#ifndef MOCK_EVENTHANDLERPROJECT_H_INCLUDED
#define MOCK_EVENTHANDLERPROJECT_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/mock_externalinterfacefactory.h"

#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// @brief: Mock implementation of eh::CEventHandlerProject
class MockCEventHandlerProject
{
public:
    MOCK_METHOD0(runExternalInterfaces, void());
    MOCK_METHOD1(createConfigInterfaces, bool(const std::vector<std::string>&));
    MOCK_METHOD0(destroyExternalInterfaces, void());
    MOCK_METHOD2(handleEvent, void(uint64_t, const std::string&));
    MOCK_METHOD2(handleEventExtIf, void(const uint64_t, const std::string&));
    MOCK_METHOD1(destroyFGInterfaces, bool(const std::vector<std::string>&));
    MOCK_METHOD0(run, bool());
};

MockCEventHandlerProject* mockCEventHandlerProjectPtr = nullptr;

CEventHandlerProject::CEventHandlerProject(pluginmanager::CIPluginManager&    f_pluginManager,
                                           ecucfg::CIConfigManager&           f_configManger,
                                           CIEventNames&                      f_eventNames,
                                           persistency::CIPersistencyHandler& f_persistency)
    : CEventHandler(f_eventNames)
    , m_interfaceFactory(nullptr)
    , m_pluginManager(f_pluginManager)
    , m_configManager(f_configManger)
    , m_persistency(f_persistency)
    , m_eventsExtIf(
          std::bind(&CEventHandlerProject::handleEventExtIf, this, std::placeholders::_1, std::placeholders::_2),
          CLogger::Context::EH,
          "EHexternalif",
          f_configManger.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))
{
}

CEventHandlerProject::~CEventHandlerProject() = default;

void CEventHandlerProject::runExternalInterfaces()
{
    mockCEventHandlerProjectPtr->runExternalInterfaces();
}

bool CEventHandlerProject::createConfigInterfaces(const std::vector<std::string>& f_fgs)
{
    return mockCEventHandlerProjectPtr->createConfigInterfaces(f_fgs);
}

void CEventHandlerProject::destroyExternalInterfaces()
{
    return mockCEventHandlerProjectPtr->destroyExternalInterfaces();
}

void CEventHandlerProject::handleEvent(uint64_t f_event, const std::string& f_data)
{
    return mockCEventHandlerProjectPtr->handleEvent(f_event, f_data);
}

void CEventHandlerProject::handleEventExtIf(const uint64_t f_event, const std::string& f_data)
{
    return mockCEventHandlerProjectPtr->handleEventExtIf(f_event, f_data);
}

bool CEventHandlerProject::destroyFGInterfaces(const std::vector<std::string>& f_fgs)
{
    return mockCEventHandlerProjectPtr->destroyFGInterfaces(f_fgs);
}

CREATE_MOCK_INSTANCE(MockCEventHandlerProject, mockCEventHandlerProjectPtr);

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_EVENTHANDLERPROJECT_H_INCLUDED
