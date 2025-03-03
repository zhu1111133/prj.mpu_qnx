/*!
 * \file    dia_VRTEPluginDcm.cpp
 *
 * \class   VrtePluginDcm
 *
 * \brief  VRTE DCM plugin
 *
 * \ingroup  dia_vrteplugin_dcm
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "dia_VRTEPluginDcm.h"
#include <dia_InterfaceManager.h>
#include <dia_DiagConversationAdapter.h>
#include <dia_ContextManager.h>

namespace dia {

VrtePluginDcm::VrtePluginDcm( void )
   : ukernel::Object(),
     ukernel::Plugin( "VrtePluginDcm" )
{
}

VrtePluginDcm::~VrtePluginDcm( void )
{
}

tDiaResult VrtePluginDcm::setup( void )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginDcm::shutdown( void )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginDcm::factoryMethodInstall( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with uid %u", getName(), f_uid );

   // Initialize handlers of the managers
   std::shared_ptr<dia_DiagConversationAdapter> conversationAdapter = dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter();

   DIA_TR_INF( "########################################################" );
   DIA_TR_INF( "# ADDING Diagnostic Conversation Interface " );
   DIA_TR_INF( "########################################################" );

   if( nullptr != conversationAdapter )
   {
      DIA_DBG_TR_INF( "initializeAndRegisterHandlers()" );
      conversationAdapter->initializeAndRegisterHandlers( ara::com::InstanceIdentifier( "1" ) );
      DIA_DBG_TR_INF( "setInterfaceListener()" );
      ukernel::setInterfaceListener<engine::IConversationListener>( conversationAdapter.get() );
   }
   else
   {
      DIA_TR_WRN( "conversationAdapter is a nullptr." );
   }

   DIA_TR_INF( "INITIALIZING DCM ARA:COM PROXY HANDLERS" );
   mObjTesterPresentListener.initializeAndRegisterInterface();
   return DIA_SUCCESS;
}

tDiaResult VrtePluginDcm::factoryMethodDeinstall( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deinstall) with uid %u", getName(), f_uid );

   std::shared_ptr<dia_DiagConversationAdapter> conversationAdapter = dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter();

   ukernel::unsetInterfaceListener<engine::IConversationListener>( conversationAdapter.get() );
   dia_DiagConversationAdapter::deleteInstance();
   mObjTesterPresentListener.deInitializeAndDeRegisterInterface();
   return DIA_SUCCESS;
}

} // namespace dia
