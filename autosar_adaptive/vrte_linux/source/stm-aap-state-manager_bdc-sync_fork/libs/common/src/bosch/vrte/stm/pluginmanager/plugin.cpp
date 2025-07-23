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
/// @file      libs/common/src/bosch/vrte/stm/pluginmanager/plugin.cpp
/// @brief     Base implementation class of IPlugin (implementation)
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/pluginmanager/plugin.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace pluginmanager
{

CPlugin::CPlugin(uint32_t f_version, const std::string& f_name, EPluginType f_type, EServerPlugin f_server)
    : m_version(f_version)
    , m_name(f_name)
    , m_type(f_type)
    , m_server(f_server)
{
}

uint32_t CPlugin::getVersion() const
{
    return m_version;
}

const std::string& CPlugin::getName() const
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
