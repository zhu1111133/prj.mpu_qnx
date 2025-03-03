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
#ifndef DIA_COREPLUGIN_SECURITY_DIA_COREPLUGIN_SECURITY_H_INCLUDED
#define DIA_COREPLUGIN_SECURITY_DIA_COREPLUGIN_SECURITY_H_INCLUDED
// project headers
#include "dia_SecurityManager.h"

#include <dia_core.h>
#include <dia_Plugin.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace security {

class SecurityManager;

class CorePluginSecurity
   : public ukernel::Plugin
{
public:
   CorePluginSecurity( std::string const f_name );

   ~CorePluginSecurity() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   tDiaResult factoryMethodInstall( UID f_ctxtId ) override;
   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override;

private:
   SecurityManager* mpSecurityMgr { nullptr };
};

} // namespace security

} // namespace dia

#endif // DIA_COREPLUGIN_SECURITY_DIA_COREPLUGIN_SECURITY_H_INCLUDED
