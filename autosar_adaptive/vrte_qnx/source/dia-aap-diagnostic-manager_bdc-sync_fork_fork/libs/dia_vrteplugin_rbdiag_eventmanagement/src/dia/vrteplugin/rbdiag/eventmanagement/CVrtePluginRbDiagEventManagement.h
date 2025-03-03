/*!
 * \file
 *
 * \brief CVrtePluginRbDiagEventManagement class header
 *
 * \copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CVRTEPLUGINRBDIAGEVENTMANAGEMENT_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CVRTEPLUGINRBDIAGEVENTMANAGEMENT_H_

#include <dia_core.h>
#include <dia_Plugin.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CEventConfigurationStorage.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagMonitorManager.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagOperationCycleManager.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagDTCInformationManager.h>
#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

//! CVrtePluginRbDiagEventManagement takes care of the lifecycle of the plugin.
class CVrtePluginRbDiagEventManagement
   : public ukernel::Plugin
{
public:
   //! ctor
   CVrtePluginRbDiagEventManagement();

   //! dtor
   ~CVrtePluginRbDiagEventManagement() override;

protected:
   tDiaResult factoryMethodInstall( UID f_ctxtId ) override;
   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override;
   tDiaResult factoryMethodActivate( UID f_ctxtId ) override;
   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override;

private:
   std::unique_ptr<CEventConfigurationStorage>   m_eventConfiguration;
   std::unique_ptr<CRbDiagMonitorManager>        m_monitorManager;
   std::unique_ptr<CRbDiagOperationCycleManager> m_operationCycleManager;
   std::unique_ptr<CRbDiagDTCInformationManager> m_dtcInformationManager;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
