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
/// @file      tests/VRTE_CT/pluginmanager_CT/dummyplugin.hpp
/// @brief     Dummy plugin with an plugin_init() function header file
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef DUMMYPLUGIN_HPP_INCLUDED
#define DUMMYPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/pluginmanager/plugin.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

class CDummyPlugin : public pluginmanager::CPlugin
{
public:
    CDummyPlugin();
};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // DUMMYPLUGIN_HPP_INCLUDED
