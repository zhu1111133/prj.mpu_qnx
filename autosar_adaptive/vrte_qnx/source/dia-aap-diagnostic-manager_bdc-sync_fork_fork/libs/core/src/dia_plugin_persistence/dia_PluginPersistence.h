/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_persistence
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PERSISTENCE_DIA_PLUGIN_PERSISTENCE_H_INCLUDED
#define DIA_PLUGIN_PERSISTENCE_DIA_PLUGIN_PERSISTENCE_H_INCLUDED

// project headers
#include <dia_PersistenceManager.h>
#include <dia_Plugin.h>

// 3rd library headers

// C++ standard library headers
#include <memory>


namespace dia {

namespace persistence {

class PluginPersistence
   : public ukernel::Plugin
{
public:
   PluginPersistence( std::string const f_name );

   ~PluginPersistence() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

   //! Initialize all singletons for this plugin
   tDiaResult install() override;
   
   //! Free all singletons for this plugin
   tDiaResult deinstall() override;

private:
   PersistenceManager* m_persistenceMgr_p { nullptr };
};

} // namespace persistence

} // namespace dia

#endif // DIA_PLUGIN_PERSISTENCE_DIA_PLUGIN_PERSISTENCE_H_INCLUDED
