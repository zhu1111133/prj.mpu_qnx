/*!
 * \brief   VRTE plugin that forwards UDS requests to applications using the
 *          rb-diag library
 *
 * \details
 *
 * \copyright  (c) 2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_PLUGIN_H_
#define DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_PLUGIN_H_

#include <dia_Plugin.h>
#include <dia/vrteplugin/rbdiag/udsservices/ServiceCreator.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class VrtePluginRbDiagUdsServices
   : public ukernel::Plugin
{
public:
   VrtePluginRbDiagUdsServices();

   ~VrtePluginRbDiagUdsServices() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   tDiaResult factoryMethodInstall( UID f_uid ) override;
   tDiaResult factoryMethodActivate( UID f_uid ) override;
   tDiaResult factoryMethodDeactivate( UID f_uid ) override;

private:
   ServiceCreator serviceCreator;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
