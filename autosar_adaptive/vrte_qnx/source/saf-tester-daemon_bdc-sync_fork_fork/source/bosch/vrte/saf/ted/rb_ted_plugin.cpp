//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <dlfcn.h>
#include <iostream>
#include <list>
#include <string>
#include "bosch/vrte/saf/ted/rb_ted_api.hpp"
#include "bosch/vrte/saf/ted/rb_ted_global.hpp"
#include "bosch/vrte/saf/ted/rb_ted_plugin.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ted
{

// Information of loaded plugins
std::list<CPluginInfo> plugins;

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
CPlugin::CPlugin()
{
    m_verboseLevel_pu8 = nullptr;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
CPlugin::~CPlugin()
{
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
const char * CPlugin::getVersionInfo(void)
{
    return nullptr;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
void CPlugin::setVerboseLevel(const uint8_t *f_verboseLevel_pu8)
{
    m_verboseLevel_pu8 = f_verboseLevel_pu8;
}

// *************************************************************************************************
// \brief Load the shared plugin library with the file name f_libName_r and assign the plugin ID
// f_pluginId_r to it.
// \param[in] f_libName_r Reference to plugin library file name.
// \param[in] f_pluginId_r Reference to plugin ID.
// *************************************************************************************************
int loadPlugin(const std::string &f_libName_r, const std::string &f_pluginId_r)
{
    CPluginInfo plugin;
    int retCode_i = RET_CODE_OK;

    for (std::list<CPluginInfo>::iterator itr = plugins.begin(); itr != plugins.end(); itr++)
    {
        if (itr->m_libName == f_libName_r)
        {
            // *** Plugin already loaded

            retCode_i = RET_CODE_PLUGIN_ALREADY_LOADED;
            break;
        }
        else if (itr->m_pluginId == f_pluginId_r)
        {
            // *** Plugin ID already in use

            retCode_i = RET_CODE_PLUGIN_ID_IN_USE;
            break;
        }
    }
    if (RET_CODE_OK == retCode_i)
    {
        if (plugins.size() < INT8_MAX)
        {
            if (params.m_verboseLevel_u8 > 8U)
            {
                std::cout << "Loading the plugin library " << f_libName_r << " ...\n";
            }
            // Load the plugin library
            plugin.m_libHandle_p = dlopen(f_libName_r.c_str(), RTLD_NOW);
            if (nullptr != plugin.m_libHandle_p)
            {
                // *** Plugin library successfully loaded

                // Store plugin library file name
                plugin.m_libName = f_libName_r;
                // Clear pending error messages from dlopen call
                (void)dlerror();

                if (params.m_verboseLevel_u8 > 8U)
                {
                    std::cout << "Loading the symbols from library " << f_libName_r << " ...\n";
                }

                // Load the symbol from the plugin library
                plugin.m_create_pfn = (rb_ted_createObject *)dlsym(plugin.m_libHandle_p, "rb_ted_createObject");
                if (dlerror() != nullptr)
                {
                    // *** Symbol not loaded to memory

                    retCode_i = RET_CODE_PLUGIN_SYMBOL_MISSING;
                }
                // Load the symbol from the plugin library
                plugin.m_destroy_pfn = (rb_ted_destroyObject *)dlsym(plugin.m_libHandle_p, "rb_ted_destroyObject");
                if (dlerror() != nullptr)
                {
                    // *** Symbol not loaded to memory

                    retCode_i = RET_CODE_PLUGIN_SYMBOL_MISSING;
                }

                if (RET_CODE_OK == retCode_i)
                {
                    // Create object/instance from plugin class
                    plugin.m_plugin_p = plugin.m_create_pfn();
                    // Set verbose level in plugin
                    plugin.m_plugin_p->setVerboseLevel(&params.m_verboseLevel_u8);
                    if (params.m_verboseLevel_u8 > 8U)
                    {
                        std::cout << "Assign ID " << f_pluginId_r << " to plugin ...\n";
                    }
                    // Store plugin ID
                    plugin.m_pluginId = f_pluginId_r;
                    plugins.push_back(plugin);
                }
            }
            else
            {
                // *** Plugin library not found or other error during loading

                if (params.m_verboseLevel_u8 > 8U)
                {
                    // Output and clear pending error messages from dlopen call
                    std::cout << "dlerror = " << dlerror() << "\n";
                }
                else
                {
                    // Clear pending error messages from dlopen call
                    (void)dlerror();
                }
                retCode_i = RET_CODE_PLUGIN_UNKNOWN;
            }
        }
        else
        {
            retCode_i = RET_CODE_PLUGIN_LIMIT_REACHED;
        }
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief Unload plugin library assigned to plugin ID f_pluginId_r.
// \param[in] f_pluginId_r Reference to string where the plugin ID is stored.
// \return Return code of function. RET_CODE_OK if plugin library can be unloaded successfully,
// RET_CODE_PLUGIN_NOT_LOADED if given plugin library is not loaded and RET_CODE_PLUGIN_UNLOAD_FAIL
// if dlclose()-call is failing.
// *************************************************************************************************
int unloadPlugin(const std::string &f_pluginId_r)
{
    int retCode_i = RET_CODE_OK;
    int result_i = 0;
    bool loaded_b = false;

    for (std::list<CPluginInfo>::iterator itr = plugins.begin(); itr != plugins.end(); itr++)
    {
        if (itr->m_pluginId == f_pluginId_r)
        {
            // *** Plugin with ID loaded

            loaded_b = true;
            // Destroy the plugin object/instance
            itr->m_destroy_pfn(itr->m_plugin_p);
            if (params.m_verboseLevel_u8 > 8U)
            {
                std::cout << "Unloading the plugin library " << itr->m_libName << " ...\n";
            }
            // TODO: dlclose needs tobe uncommented once core dump issue in the dlt_housekeeper thread is fixed. 
            //       Issue: dlt_housekeeper thread is not killed in the respective plugin due 
            //              to which there is core dump
            // Unload the plugin library
            // result_i = dlclose(itr->m_libHandle_p);
            if (result_i != 0)
            {
                retCode_i = RET_CODE_PLUGIN_UNLOAD_FAIL;
            }
            plugins.erase(itr);
            break;
        }
    }
    if (false == loaded_b)
    {
        // *** Plugin not loaded

        retCode_i = RET_CODE_PLUGIN_NOT_LOADED;
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief Get a pointer to the plugin with the assigned plugin ID f_pluginId_r.
// \param[in] f_pluginId_r Reference to string where the plugin ID is stored.
// \return Pointer to the plugin object if the plugin is found. If not found nullptr is returned.
// *************************************************************************************************
CPluginInfo *getPlugin(const std::string &f_pluginId_r)
{
    CPluginInfo *plugin_p = nullptr;

    for (std::list<CPluginInfo>::iterator itr = plugins.begin(); itr != plugins.end(); itr++)
    {
        if (itr->m_pluginId == f_pluginId_r)
        {

            plugin_p = &(*itr);
            break;
        }
    }

    return plugin_p;
}

} // End of namespace ted
} // End of namespace saf
} // End of namespace vrte
} // End of namespace bosch
