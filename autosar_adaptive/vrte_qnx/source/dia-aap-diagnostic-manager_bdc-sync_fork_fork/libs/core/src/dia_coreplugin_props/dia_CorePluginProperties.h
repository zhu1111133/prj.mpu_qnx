/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props
 *
 * \copyright  (c) 2018 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PROPS_PLUGIN_PROPERTIES_H_INCLUDED
#define DIA_PLUGIN_PROPS_PLUGIN_PROPERTIES_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Plugin.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace props {

class PropertyManager;
class PropertyBagRAM;

class CorePluginProperties
   : public ukernel::Plugin
{
public:
   CorePluginProperties( std::string const f_name );

   ~CorePluginProperties() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   tDiaResult factoryMethodInstall( UID f_ctxtId ) override;
   tDiaResult factoryMethodActivate( UID f_ctxtId ) override;

private:
   PropertyManager* m_propMgr_p { nullptr };
   PropertyBagRAM*  m_propBagRam_p { nullptr };
};

} // namespace props

} // namespace dia

#endif // DIA_PLUGIN_PROPS_PLUGIN_PROPERTIES_H_INCLUDED
