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
#ifndef __INCLUDED_DIA_COREPLUGINECURESET_H_
#define __INCLUDED_DIA_COREPLUGINECURESET_H_

#include "dia_EcuResetManager.h"
#include <dia_core.h>
#include <dia_Plugin.h>

namespace dia {

namespace ecureset {

class CorePluginEcuReset
   : public ukernel::Plugin
{
public:
   CorePluginEcuReset();

   ~CorePluginEcuReset() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   tDiaResult factoryMethodInstall( UID f_uid ) override;
   tDiaResult factoryMethodActivate( UID f_uid ) override;
   tDiaResult factoryMethodDeinstall( UID f_uid ) override;

private:
   EcuResetManager* mpResetMgr { nullptr };
};

} // namespace ecureset

} // namespace dia
#endif // __INCLUDED_DIA_COREPLUGINECURESET_H_
