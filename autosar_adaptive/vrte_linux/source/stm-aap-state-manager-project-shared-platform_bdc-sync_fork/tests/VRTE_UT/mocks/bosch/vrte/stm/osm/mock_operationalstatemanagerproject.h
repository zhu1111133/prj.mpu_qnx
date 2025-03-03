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

#ifndef MOCK_OPERATIONALSTATEMANAGERPROJECT_H_INCLUDED
#define MOCK_OPERATIONALSTATEMANAGERPROJECT_H_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/osm/operationalstatemanagerproject.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace osm
{

COperationalStateManagerProject::COperationalStateManagerProject(eh::CIEventHandler&             f_eh,
                                                                 pluginmanager::CIPluginManager& f_pluginManager,
                                                                 const ecucfg::CIConfigManager&  f_ecucfg,
                                                                 const std::string&              f_subsystemName)
    : COperationalStateManager(f_eh, f_pluginManager, f_ecucfg, f_subsystemName)
{
}

COperationalStateManagerProject::~COperationalStateManagerProject() = default;

void COperationalStateManagerProject::handleEvent(uint64_t f_event, const std::string& f_data)
{
    (void)f_event;
    (void)f_data;
}

}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_OPERATIONALSTATEMANAGERPROJECT_H_INCLUDED
