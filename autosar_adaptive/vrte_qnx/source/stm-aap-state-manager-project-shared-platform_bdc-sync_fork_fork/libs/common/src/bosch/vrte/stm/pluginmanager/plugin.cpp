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
/// @file      libs/common/src/bosch/vrte/stm/pluginmanager/plugin.cpp
/// @brief     Base implementation class of IPlugin (implementation)
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include <cstring>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace pluginmanager
{
/* RULECHECKER_comment(3,1, check_max_parameters,
"Constructor initialization. Context is passed as separate parameters. Analysed in #48045",
true_no_defect);*/
CPlugin::CPlugin(uint32_t f_version, const char* f_name, EPluginType f_type, EServerPlugin f_server)
    : CIPlugin()
    , m_version(f_version)
    , m_name()
    , m_type(f_type)
    , m_server(f_server)
{
    strncpy(m_name, f_name, MAX_NAME_LENGTH - 1U);
    m_name[MAX_NAME_LENGTH - 1U] = 0;
}

uint32_t CPlugin::getVersion() const
{
    return m_version;
}

const char* CPlugin::getName() const
{
    return m_name;
}

EPluginType CPlugin::getType() const
{
    return m_type;
}

EServerPlugin CPlugin::getServer() const
{
    return m_server;
}

}  // namespace pluginmanager
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
