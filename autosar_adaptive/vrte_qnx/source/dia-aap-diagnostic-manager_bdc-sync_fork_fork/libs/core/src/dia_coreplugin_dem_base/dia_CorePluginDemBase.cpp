/*!
 * \file
 *
 * \brief      Core Plugin: Diagnostic Event Management (DEM)
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_CorePluginDemBase.h"
#include "dia_IDemListener.h"
#include "dia_IDemOperationCycleListener.h"
#include "dia_IDemOperationCycleManager.h"
#include "dia_IDemEventStatusListener.h"
#include "dia_IDemEventMemoryListener.h"
#include <dia_InterfaceManager.h>
#include <dia_MicroCore.h>
#include "dia_Factory.h"
#include "dia_EngineDefs.h" // to get access to DIA_UID_ENGINE_CUSTOMER_UDS

// 3rd library headers

// C++ standard library headers
#include <iostream>
#include <exception>


namespace dia {

namespace dem {

//-----------------------------------------------------------------------------

CorePluginDemBase::CorePluginDemBase( std::string const f_name )
   : ukernel::Object(),
     Plugin( f_name )
{
}

//-----------------------------------------------------------------------------

CorePluginDemBase::~CorePluginDemBase()
{
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginDemBase::setup()
{
   DIA_TR_SCOPE();

   // generate factory
   m_factory_sp = std::make_shared<DemEngineFactory>();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginDemBase::install()
{
   DIA_TR_SCOPE();
   tDiaResult retVal { DIA_E_INVALID_POINTER };

   m_demEngineMgr_p = getInstanceOfDemEngineManager();

   if( nullptr == m_demEngineMgr_p )
   {
      DIA_TR_ERR( ( "creation of DemEngine manager failed" ) );
   }
   else
   {
      retVal = m_demEngineMgr_p->setup();
   }

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginDemBase::deinstall()
{
   // overall return code
   tDiaResult retCode { DIA_SUCCESS };

   // remove Singletons
   releaseInstanceOfEventMemoryManager();
   releaseInstanceOfDemOperationCycleManager();

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginDemBase::shutdown()
{
   DIA_TR_SCOPE();

   // overall return code
   tDiaResult retCode { DIA_SUCCESS };

   // remove DemEngine
   delete m_demEngine_p;
   m_demEngine_p = nullptr;

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginDemBase::factoryMethodInstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with ctxtId 0x%08X", getName(), f_ctxtId );

   if( !m_factory_sp )
   {
      DIA_TR_WRN( "m_factory_sp is nullptr." );

      return DIA_E_INVALID_POINTER;
   }

   // overall return code
   tDiaResult retCode { DIA_SUCCESS };

   if( nullptr != m_demEngineMgr_p )
   {
      // instantiate the protocol state machine
      m_demEngine_p = m_factory_sp->create( "DemEngine", m_demEngineMgr_p );

      DIA_TR_INF( "adding DemEngine at uid %u", f_ctxtId );

      if( ( nullptr == m_demEngine_p ) || ( DIA_SUCCESS != ( m_demEngineMgr_p->addDemEngine( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, *m_demEngine_p ) ) ) )
      {
         DIA_TR_WRN( "adding of DemEngine failed" );

         return DIA_FAILED;
      }
   }
   else
   {
      DIA_TR_WRN( "m_demEngineMgr_p is nullptr." );

      return DIA_E_MEMALLOC_FAILED;
   }
   // DemEngine init
   tDiaResult const retEngineSetup { m_demEngine_p->setup() };

   if( DIA_SUCCESS != retEngineSetup )
   {
      DIA_TR_WRN( "m_demEngine_p->setup () failed. (%u)", retEngineSetup );
      retCode = retEngineSetup;
   }

   // create singleton of EventMemoryManager and start loading
   getInstanceOfEventMemoryManager();

   // Operation Cycle Manager init
   m_opMgr_p = dem::getInstanceOfDemOperationCycleManager();

   if( nullptr == m_opMgr_p )
   {
      DIA_TR_WRN( "Calling getInstanceOfDemOperationCycleManager failed!" );
      retCode = DIA_E_INVALID_POINTER;
   }

   // assign Interfaces and Notifier
   tDiaResult const resultEngineListener { ukernel::assignInterfaceAndNotifier<IDem, IDemListener, IDemNotifier>( m_demEngine_p ) };

   if( DIA_SUCCESS != resultEngineListener )
   {
      DIA_TR_WRN( "assignInterfaceAndNotifier<IDem,IDemListener,IDemNotifier> (m_demEngine_p) failed. (%u)", resultEngineListener );
      retCode = resultEngineListener;
   }

   tDiaResult const resultOpMgrListener {
      ukernel::assignInterfaceAndNotifier<IDemOperationCycleManager, IDemOperationCycleListener, IDemOperationCycleNotifier>( m_opMgr_p )
   };

   if( DIA_SUCCESS != resultOpMgrListener )
   {
      DIA_TR_WRN(
         "assignInterfaceAndNotifier<IDemOperationCycleManager,IDemOperationCycleListener,IDemOperationCycleNotifier> (m_opMgr_p) failed. (%u)",
         resultOpMgrListener );
      retCode = resultOpMgrListener;
   }

   tDiaResult const resultEventStatusListener { ukernel::assignNotifier<IDemEventStatusListener, IDemEventStatusNotifier>() };

   if( DIA_SUCCESS != resultEventStatusListener )
   {
      DIA_TR_WRN( "assignNotifier<IDemEventStatusListener,IDemEventStatusNotifier> (void) failed. (%u)", resultEventStatusListener );
      retCode = resultEventStatusListener;
   }

   tDiaResult const resultDemEventMemoryListener { ukernel::assignNotifier<IDemEventMemoryListener, IDemEventMemoryNotifier>() };

   if( DIA_SUCCESS != resultDemEventMemoryListener )
   {
      DIA_TR_WRN( "assignNotifier<IDemEventMemoryListener,IDemEventMemoryNotifier> () failed. (%u)", resultDemEventMemoryListener );
      retCode = resultDemEventMemoryListener;
   }

   return retCode;
}

//-----------------------------------------------------------------------------
//!\todo fix me
// location for calling shutdown is wrong. Deinstall is context dependent, but DemEngineManager is not and it must be shutdown after all dependent Engines had been shutdown. We cannot shutdown the EngineManager from a context dependent engine, because other engines might still exist.

tDiaResult CorePluginDemBase::factoryMethodDeinstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deinstall) with ctxtId 0x%08X", getName(), f_ctxtId );

   tDiaResult retCode { DIA_FAILED };

   m_opMgr_p = nullptr;

   if( nullptr != m_demEngineMgr_p )
   {
      retCode = m_demEngineMgr_p->shutdown();
   }
   else
   {
      DIA_TR_ERR( ( "access to DemEngine manager failed" ) );
      retCode = DIA_E_INVALID_POINTER;
   }

   return retCode;
}

//-----------------------------------------------------------------------------
//! \todo factoryMethodDeactivate shall be removed once stopcontrol is removed from EngineManager
//   as finalize() inside stopcontrol shoud be possible to be called from shutdown()
tDiaResult CorePluginDemBase::factoryMethodDeactivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deactivate) with ctxtId 0x%08X", getName(), f_ctxtId );
   tDiaResult retCode { DIA_SUCCESS };

   if( nullptr == m_demEngineMgr_p )
   {
      DIA_TR_WRN( "m_demEngineMgr_p is a nullptr." );
      retCode = DIA_E_INVALID_POINTER;
   }
   else
   {
      retCode = m_demEngineMgr_p->stopControl();

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_WRN( "Calling stopControl() of DemEngineManager failed." );
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

} // namespace dem

} // namespace dia
