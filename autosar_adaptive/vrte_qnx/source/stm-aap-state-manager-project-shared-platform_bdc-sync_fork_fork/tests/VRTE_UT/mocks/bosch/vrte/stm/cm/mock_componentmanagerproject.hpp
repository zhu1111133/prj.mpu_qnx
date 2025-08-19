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
//=============================================================================

#ifndef MOCK_COMPONENTMANAGERPROJECT_HPP_INCLUDED
#define MOCK_COMPONENTMANAGERPROJECT_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "bosch/vrte/stm/cm/componentmanagerproject.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{

/// @brief: Mock implementation of cm::CComponentManagerProject
class MockCComponentManagerProject
{
public:
    MOCK_METHOD1(onComponentRegistered, void(std::shared_ptr<CIComponent>));
    MOCK_METHOD1(onComponentChangedState, void(std::shared_ptr<CIComponent>));
    MOCK_METHOD2(handleEvent, void(uint64_t f_event, const bosch::vrte::stm::String&));
};

MockCComponentManagerProject* mockCComponentManagerProjectPtr = nullptr;

CComponentManagerProject::CComponentManagerProject(eh::CIEventHandler&             f_eh,
                                                   pluginmanager::CIPluginManager& f_plugins,
                                                   const ecucfg::CIConfigManager&  f_ecucfg,
                                                   const bosch::vrte::stm::String& f_subsystemName)
    : CComponentManager(f_eh, f_plugins, f_subsystemName)
{
    (void)f_ecucfg;
}

void CComponentManagerProject::onComponentRegistered(std::shared_ptr<CIComponent> f_component)
{
    mockCComponentManagerProjectPtr->onComponentRegistered(f_component);
}

void CComponentManagerProject::onComponentChangedState(std::shared_ptr<CIComponent> f_component)
{
    mockCComponentManagerProjectPtr->onComponentChangedState(f_component);
}

void CComponentManagerProject::handleEvent(uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    mockCComponentManagerProjectPtr->handleEvent(f_event, f_data);
}

CComponentManagerProject::~CComponentManagerProject() = default;

CREATE_MOCK_INSTANCE(MockCComponentManagerProject, mockCComponentManagerProjectPtr);

}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_COMPONENTMANAGERPROJECT_HPP_INCLUDED
