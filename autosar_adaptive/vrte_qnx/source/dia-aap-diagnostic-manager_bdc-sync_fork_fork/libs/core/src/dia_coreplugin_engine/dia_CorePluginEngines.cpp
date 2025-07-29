/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_CorePluginEngines.h"
#include "dia_EngineFeatureToggle.h"
#include "dia_EngineManager.h"
#include "dia_IPermissionCheckManufacturerListener.h"
#include "dia_IPermissionCheckSupplierListener.h"
#include <dia_InterfaceManager.h>
#include <dia_EcuResetHandler.h>
#include <dia_MultipleReadDataByIDHandler.h>
#include <dia_EngineUds.h>
#include <udd_DriverFacade.h>
#include <udd_CommChannel.h>
#include <dia_ContextManager.h>
#include <dia_MicroCore.h>
#include "dia_Factory.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

//-----------------------------------------------------------------------------

CorePluginEngines::CorePluginEngines( std::string const f_name )
   : ukernel::Object(),
     ukernel::Plugin( f_name )
{
}

//-----------------------------------------------------------------------------

CorePluginEngines::~CorePluginEngines()
{
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginEngines::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginEngines::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

void CorePluginEngines::initializeEngineUds()
{
   if( nullptr != m_engineUds_p )
   {
      return;
   }

   auto engineMgr_p = engine::getInstanceOfEngineManager();

   if( nullptr != engineMgr_p )
   {
      engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &m_engineUds_p );
   }
   else
   {
      DIA_TR_WRN( "engineMgr_p is nullptr." );
   }
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginEngines::factoryMethodInstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with ctxtId 0x%08X", getName(), f_ctxtId );

   auto const microCore_p = ukernel::getInstanceOfMicroCore();

   if( nullptr != microCore_p )
   {
      auto& factory = microCore_p->getFactoryRef();

      auto factoryMethod = factory.getFactoryMethod( "makeEngines" );

      if( nullptr != factoryMethod )
      {
         std::vector<std::string> emptyVec;
         factoryMethod( emptyVec );
      }
      else
      {
         DIA_TR_INF( "factoryMethod for MakeEngines is nullptr. This is allowed for certain projects." );
      }

      return initHandlersAndListeners();
   }
   else
   {
      DIA_TR_WRN( "microCore is nullptr" );

      return DIA_E_INVALID_POINTER;
   }
}

tDiaResult CorePluginEngines::initHandlersAndListeners()
{
   // Install notifier for ManufacturerListener
   tDiaResult retVal { ukernel::assignNotifier<IPermissionCheckManufacturerListener, IPermissionCheckManufacturerNotifier>() };

   if( DIA_SUCCESS != retVal )
   {
      DIA_TR_WRN( "assignNotifier<IPermissionCheckManufacturerListener,IPermissionCheckManufacturerNotifier> (void) failed. (%u)", retVal );

      return retVal;
   }

   // Install notifier for SupplierListener
   retVal = ukernel::assignNotifier<IPermissionCheckSupplierListener, IPermissionCheckSupplierNotifier>();

   if( DIA_SUCCESS != retVal )
   {
      DIA_TR_WRN( "assignNotifier<IPermissionCheckSupplierListener,IPermissionCheckSupplierNotifier> (void) failed. (%u)", retVal );

      return retVal;
   }

   // initialize ecuResetHandler
   m_ecuResetHandler_sp = std::make_shared<EcuResetHandler>();

   // initialize multiDidHandler
   if( FeatureToggle::FEATURE_READ_MULTIPLE_DID )
   {
      m_multiDidHandler_sp = std::make_shared<MultipleReadDataByIDHandler>();
   }

   initializeEngineUds();

   if( nullptr == m_engineUds_p )
   {
      DIA_TR_ERR( "Failed to retrieve pointer to UDS engine!!" );
      retVal = DIA_E_INVALID_POINTER;

      return retVal;
   }

   // install ecuResethandler in engineUds
   //! must be the first handler in the chain of responsibilities
   m_engineUds_p->addHandlerBack( m_ecuResetHandler_sp );

   // install multiDidHandler in engineUds
   if( FeatureToggle::FEATURE_READ_MULTIPLE_DID )
   {
      m_engineUds_p->addHandlerBack( m_multiDidHandler_sp );
   }

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginEngines::install()
{
   DIA_TR_SCOPE();
   tDiaResult retVal { DIA_E_INVALID_POINTER };

   m_engineMgr_p = getInstanceOfEngineManager();

   if( nullptr == m_engineMgr_p )
   {
      DIA_TR_ERR( ( "creation of engine manager failed" ) );
   }
   else
   {
      retVal = m_engineMgr_p->setup();
   }

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginEngines::factoryMethodDeinstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deinstall) with ctxtId 0x%08X", getName(), f_ctxtId );

   tDiaResult retVal { DIA_FAILED };

   if( FeatureToggle::FEATURE_READ_MULTIPLE_DID )
   {
      m_multiDidHandler_sp.reset();
   }

   m_ecuResetHandler_sp.reset();

   m_engineMgr_p = getInstanceOfEngineManager();

   if( nullptr == m_engineMgr_p )
   {
      DIA_TR_ERR( ( "access to engine manager failed" ) );
   }
   else
   {
      retVal = m_engineMgr_p->shutdown();
   }

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginEngines::factoryMethodActivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (activate) with ctxtId 0x%08X", getName(), f_ctxtId );

   if( nullptr == m_engineUds_p )
   {
      DIA_TR_ERR( "Failed to retrieve pointer to UDS engine!!" );

      return DIA_FAILED;
   }

   tDiaResult retVal { DIA_E_INVALID_POINTER };

   auto commChannelMgr_p = udd::getInstanceOfFacadeUDD();

   if( nullptr != commChannelMgr_p )
   {
      // TODO: retrieve the UID for a concrete engine instance from the engine configuration
      // TODO: in case of multiple engines we would need to loop over all instances here
      auto channelUid = ukernel::getHashCodeFromString( "COMMCHANNEL_UDS_ENGINE" );

      udd::CommChannel* commChannel_p { nullptr };

      retVal = commChannelMgr_p->queryCommChannel( channelUid, &commChannel_p );

      if( ( DIA_SUCCESS == retVal ) && ( nullptr != commChannel_p ) )
      {
         // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
         auto cbFuncStartOfReception = [this]( std::shared_ptr<ukernel::Message> f_msgRx_sp, size_t /*f_length*/ ) -> tDiaResult
                                       {
                                          DIA_TR_LAMBDA_INF( "Call onDiagnosticRequestStartOfReception" );

                                          return this->m_engineUds_p->onDiagnosticRequestStartOfReception( f_msgRx_sp );
                                       };
         // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
         auto cbFuncRequest = [this](std::shared_ptr<ukernel::Message> f_msgRx_sp) -> tDiaResult
                              {
                                 DIA_TR_LAMBDA_INF( "Call onDiagnosticRequest" );

                                 return this->m_engineUds_p->onDiagnosticRequest( f_msgRx_sp );
                              };
         // RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
         auto cbFuncNotification = [this](udd::udd_IDriver::eNotification f_info, uint16_t f_testerAddress,
                                          std::shared_ptr<ukernel::Message> f_msg_sp) -> tDiaResult
                                   {
                                      DIA_TR_LAMBDA_INF( "Call onCommChannelNotification" );

                                      return this->m_engineUds_p->onCommChannelNotification( f_info, f_testerAddress, f_msg_sp );
                                   };
         m_engineUds_p->setCommunicationChannel( commChannel_p );
         retVal = commChannel_p->connect( channelUid, cbFuncStartOfReception, cbFuncRequest, cbFuncNotification );
      }
      else
      {
         DIA_TR_WRN( "queryCommChannel failed with code == 0x%x", retVal );
      }
   }

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginEngines::factoryMethodDeactivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deactivate) with ctxtId 0x%08X", getName(), f_ctxtId );

   // use DIA_E_INVALID_POINTER as default return value, because then it does not need to be set explicitly in several branches
   tDiaResult retCode { DIA_E_INVALID_POINTER };

   initializeEngineUds();

   if( nullptr == m_engineUds_p )
   {
      DIA_TR_ERR( "Failed to retrieve pointer to UDS engine!!" );
   }
   else
   {
      auto commChannelMgr_p = udd::getInstanceOfFacadeUDD();

      if( nullptr != commChannelMgr_p )
      {
         // TODO: retrieve the UID for a concrete engine instance from the engine configuration
         // TODO: in case of multiple engines we would need to loop over all instances here
         auto channelUid = ukernel::getHashCodeFromString( "COMMCHANNEL_UDS_ENGINE" );

         udd::CommChannel* commChannel_p { nullptr };
         retCode = commChannelMgr_p->queryCommChannel( channelUid, &commChannel_p );

         if( ( DIA_SUCCESS == retCode ) && ( nullptr != commChannel_p ) )
         {
            retCode = commChannel_p->disconnect( channelUid );
         }
         else
         {
            DIA_TR_INF( "retCode == %d and commChannel_p == %p", retCode, commChannel_p );
         }
      }
      else
      {
         DIA_TR_INF( "udd::getInstanceOfFacadeUDD returned nullptr" );
      }
      (void) m_engineUds_p->tearDown();
   }

   return retCode;
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
