/*!
 * \file
 *
 * \brief CVrtePluginRbDiagEventManagement class implementation
 *
 * \copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

// project headers
#include <dia/vrteplugin/rbdiag/eventmanagement/CVrtePluginRbDiagEventManagement.h>

// 3rd library headers
#include <dia_ConfigurationManager.h>
#include <dia_ContextManager.h>

// C++ standard library headers
namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

CVrtePluginRbDiagEventManagement::CVrtePluginRbDiagEventManagement()
   : ukernel::Object(),
     ukernel::Plugin( "dia_vrteplugin_rbdiag_eventmanagement" )
{
}

CVrtePluginRbDiagEventManagement::~CVrtePluginRbDiagEventManagement()
{
}

tDiaResult CVrtePluginRbDiagEventManagement::factoryMethodInstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with ctxtId 0x%08X", getName(), f_ctxtId );

   tDiaResult result = DIA_FAILED;

   auto configuration_manager = ukernel::getInstanceOfConfigurationManager();

   if( nullptr != configuration_manager )
   {
      m_eventConfiguration    = std::make_unique<CEventConfigurationStorage>( *configuration_manager );
      m_monitorManager        = std::make_unique<CRbDiagMonitorManager>( *m_eventConfiguration );
      m_operationCycleManager = std::make_unique<CRbDiagOperationCycleManager>( *configuration_manager );
      m_dtcInformationManager = std::make_unique<CRbDiagDTCInformationManager>( *configuration_manager );
      result                  = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_ERR( "CVrtePluginRbDiagEventManagement::install getInstanceOfConfigurationManager is null." );
   }

   return result;

   return DIA_SUCCESS;
}

tDiaResult CVrtePluginRbDiagEventManagement::factoryMethodDeinstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deinstall) with ctxtId 0x%08X", getName(), f_ctxtId );

   m_monitorManager.reset();
   m_eventConfiguration.reset();
   m_operationCycleManager.reset();
   m_dtcInformationManager.reset();

   return DIA_SUCCESS;
}

tDiaResult CVrtePluginRbDiagEventManagement::factoryMethodActivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (activate) with ctxtId 0x%08X", getName(), f_ctxtId );
   tDiaResult result { DIA_SUCCESS };

   if( DIA_SUCCESS != m_operationCycleManager->activate() )
   {
      DIA_TR_ERR( "CRbDiagOperationCycleManager::activate() failed." );
      result = DIA_FAILED;
   }

   if( DIA_SUCCESS != m_dtcInformationManager->activate() )
   {
      DIA_TR_ERR( "CRbDiagDTCInformationManager::activate() failed." );
      result = DIA_FAILED;
   }

   if( DIA_SUCCESS != m_monitorManager->activate() )
   {
      DIA_TR_ERR( "CRbDiagMonitorManager::activate() failed." );
      result = DIA_FAILED;
   }

   return result;
}

tDiaResult CVrtePluginRbDiagEventManagement::factoryMethodDeactivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deactivate) with ctxtId 0x%08X", getName(), f_ctxtId );

   tDiaResult result { DIA_SUCCESS };

   if( DIA_SUCCESS != m_monitorManager->deactivate() )
   {
      DIA_TR_ERR( "CRbDiagMonitorManager::deactivate() failed." );
      result = DIA_FAILED;
   }

   if( DIA_SUCCESS != m_dtcInformationManager->deactivate() )
   {
      DIA_TR_ERR( "CRbDiagDTCInformationManager::deactivate() failed." );
      result = DIA_FAILED;
   }

   if( DIA_SUCCESS != m_operationCycleManager->deactivate() )
   {
      DIA_TR_ERR( "CRbDiagOperationCycleManager::deactivate() failed." );
      result = DIA_FAILED;
   }

   return result;
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
