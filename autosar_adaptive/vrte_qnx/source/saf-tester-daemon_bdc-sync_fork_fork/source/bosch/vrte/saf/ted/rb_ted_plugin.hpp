//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_TED_PLUGIN_HPP_INCLUDED
#define RB_TED_PLUGIN_HPP_INCLUDED

#include <list>
#include <string>
#include "bosch/vrte/saf/ted/rb_ted_api.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ted
{

typedef struct
{
    // Pointer to plugin object
    CPlugin * m_plugin_p;
    // Handle to loaded shared library
    void *m_libHandle_p;
    // File name of shared library
    std::string m_libName;
    // Plugin ID
    std::string m_pluginId;
    // Pointer to create object factory function
    rb_ted_createObject * m_create_pfn;
    // Pointer to destroy object factory function
    rb_ted_destroyObject * m_destroy_pfn;
} CPluginInfo;

// Information of loaded plugins
extern std::list<CPluginInfo> plugins;

int loadPlugin(const std::string &f_libName_r, const std::string &f_pluginId_r);
int unloadPlugin(const std::string &f_pluginId_r);
CPluginInfo *getPlugin(const std::string &f_pluginId_r);

} // End of namespace ted
} // End of namespace saf
} // End of namespace vrte
} // End of namespace bosch

#endif // RB_TED_PLUGIN_HPP_INCLUDED
