/*!
 * \file
 *
 * \brief      Security Plugin Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGINSECURITY_H_
#define DIA_COREPLUGINSECURITY_H_

#include "dia_SecurityManager.h"

#include <dia_core.h>
#include <dia_Plugin.h>

namespace dia {

namespace security {

class SecurityManager;

class CorePluginSecurity
   : public ukernel::Plugin
{
public:
   CorePluginSecurity();

   ~CorePluginSecurity() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   tDiaResult factoryMethodInstall( UID f_uid ) override;
   tDiaResult factoryMethodDeinstall( UID f_uid ) override;

private:
   SecurityManager* mpSecurityMgr { nullptr };
};

} // namespace security

} // namespace dia
#endif /* DIA_COREPLUGINSECURITY_H_ */
