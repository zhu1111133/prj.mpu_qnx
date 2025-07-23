/*!
 * \file
 *
 * \brief      ECU Reset Base Class
 *
 * \details    ECU Reset Base Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ECURESET_DIA_COREPLUGIN_ECU_RESET_H_INCLUDED
#define DIA_PLUGIN_ECURESET_DIA_COREPLUGIN_ECU_RESET_H_INCLUDED
// project headers
#include "dia_EcuResetManager.h"
#include <dia_core.h>
#include <dia_Plugin.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ecureset {

class CorePluginEcuReset
   : public ukernel::Plugin
{
public:
   CorePluginEcuReset( std::string const f_name );

   ~CorePluginEcuReset() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   tDiaResult factoryMethodInstall( UID f_ctxtId ) override;
   tDiaResult factoryMethodActivate( UID f_ctxtId ) override;
   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override;

private:
   EcuResetManager* mpResetMgr { nullptr };
};

} // namespace ecureset

} // namespace dia
#endif // DIA_PLUGIN_ECURESET_DIA_COREPLUGIN_ECU_RESET_H_INCLUDED
