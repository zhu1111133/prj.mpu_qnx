//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/eh/mock_eventhandlerproject.hpp
/// @brief     Mock class for CEventHandlerProject
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_EVENTHANDLERPROJECT_HPP_INCLUDED
#define MOCK_EVENTHANDLERPROJECT_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/mock_externalinterfacefactory.hpp"
#include "bosch/vrte/stm/mock_base.hpp"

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
    MOCK_METHOD0(destroyExternalInterfaces, void());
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
{
}

CEventHandlerProject::~CEventHandlerProject() = default;

void CEventHandlerProject::runExternalInterfaces()
{
    mockCEventHandlerProjectPtr->runExternalInterfaces();
}

void CEventHandlerProject::destroyExternalInterfaces()
{
    return mockCEventHandlerProjectPtr->destroyExternalInterfaces();
}

CREATE_MOCK_INSTANCE(MockCEventHandlerProject, mockCEventHandlerProjectPtr);

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_EVENTHANDLERPROJECT_HPP_INCLUDED
