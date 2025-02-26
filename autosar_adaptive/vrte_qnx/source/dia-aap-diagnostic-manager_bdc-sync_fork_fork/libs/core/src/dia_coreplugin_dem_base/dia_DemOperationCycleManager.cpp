/*!
 * \file
 *
 * \brief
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
#include "dia_DemOperationCycleManager.h"
#include "dia_DemOperationCycle.h"
#include "dia_IDemOperationCycleListener.h"
#include <dia_InterfaceManager.h>
#include <dia_IDem.h>

// 3rd library headers

// C++ standard library headers
#include <algorithm>


namespace dia {

namespace dem {

//! Provide getInstance and releaseInstance
//!

t_DemOperationCycleManagerFP getInstanceOfDemOperationCycleManagerFP = DemOperationCycleManager::getInstance;
t_voidFP releaseInstanceOfDemOperationCycleManagerFP = DemOperationCycleManager::deleteInstance;

// ------------------------------------------------------------------------------------------------

void setDemOperationCycleManagerFunctionPointers( t_DemOperationCycleManagerFP f_getInstanceOfDemOperationCycleManager, t_voidFP f_releaseInstanceOfDemOperationCycleManager )
{
   getInstanceOfDemOperationCycleManagerFP     = f_getInstanceOfDemOperationCycleManager;
   releaseInstanceOfDemOperationCycleManagerFP = f_releaseInstanceOfDemOperationCycleManager;
}

// ------------------------------------------------------------------------------------------------

DemOperationCycleManager* getInstanceOfDemOperationCycleManager()
{
   return getInstanceOfDemOperationCycleManagerFP();
}

// ------------------------------------------------------------------------------------------------

void releaseInstanceOfDemOperationCycleManager()
{
   releaseInstanceOfDemOperationCycleManagerFP();
}

// ----------------------------------------------------------------------------

//! Constructor
//!
DemOperationCycleManager::DemOperationCycleManager()
   : ukernel::Object(),
     Manager<dem::DemOperationCycle, UID>( "dia::DemOperationCycleManager" ),
     IDemOperationCycleManager()
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

//! Destructor
//!
DemOperationCycleManager::~DemOperationCycleManager()
{
}

//-----------------------------------------------------------------------------

//! Will shutdown the Operation Cycle Manager
//!  - Stop all Operation Cycles which has autoend enabled
//!
tDiaResult DemOperationCycleManager::tearDownSingleton()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   // get plugin repo
   auto pluginRepo = this->getPlugins();

   DIA_TR_INF( "#REPO %u", pluginRepo.size() );

   // Walking through all Operation Cycles and check if we have to stop them (autoended)
   for( auto plugin : pluginRepo )
   {
      tDiaResult retCodeLoop { DIA_SUCCESS };

      // nullptr check
      if( nullptr != plugin.second )
      {
         // has this operation cycle autoended enabled
         if( plugin.second->isAutoEnded() )
         {
            // end operation cycle and inform listener
            retCodeLoop = this->operationCycleEnd( plugin.first );

            // check stop operation cycle ret value
            if( ( DIA_SUCCESS != retCodeLoop ) )
            {
               DIA_TR_WRN( "Calling operationCycleEnd for %u failed with %u", plugin.first, retCodeLoop );
               retCode = retCodeLoop;
            }
         }
      }
      else
      {
         DIA_TR_WRN( "Plugin is nullptr" );
         retCode = DIA_E_INVALID_POINTER;
      }
   }

   // shutdown all plugins
   tDiaResult retCodeShut { this->shutdown() };

   if( ( DIA_SUCCESS != retCodeShut ) || ( DIA_SUCCESS != retCode ) )
   {
      DIA_TR_WRN( "Failed: retCode is %u, retCode of shutdown is %u", retCode, retCodeShut );
      retCode = DIA_FAILED;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

//!
//!
tDiaResult DemOperationCycleManager::addOperationCycle( std::shared_ptr<dem::DemOperationCycle> f_spOperationCycle )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   // add to Manager
   // \NOTE current version of manager will return fail if we add the same plugin twice.
   if( nullptr != f_spOperationCycle )
   {
      DIA_TR_INF( "Adding new Operation Cycle with ID: %d (%s)", f_spOperationCycle->getUID(), f_spOperationCycle->getName().c_str() );
      retCode = this->addPlugin( f_spOperationCycle );

      // calling Manager setup function (TODO: this should be done by the Manager if we add a new plugin)
      this->setup();

      // TODO Multiple autostart operation cycles
      //     how are we supposed to deal with it when several operation cycles have autostart enabled?
      if( f_spOperationCycle->isAutoStarted() )
      {
         DIA_TR_INF( "Operation Cycle has autostart function enabled. Will be started now." );
         // start operation cycle  and inform listener
         this->operationCycleStart( f_spOperationCycle->getUID() );
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

//! TODO should we end and autoend enabled operation cycle before we remove them?
//!
tDiaResult DemOperationCycleManager::removeOperationCycle( const UID f_uid )
{
   DIA_TR_SCOPE();

   // query the operation cycle
   std::shared_ptr<DemOperationCycle> tmpOperationCycle_sp;
   tDiaResult                         retCode { queryPluginByKey( f_uid, tmpOperationCycle_sp ) };

   if( ( nullptr != tmpOperationCycle_sp ) && ( DIA_SUCCESS == retCode ) )
   {
      DIA_TR_INF( "Removing Operation Cycle with ID: %d (%s) from Manager!", tmpOperationCycle_sp->getUID(), tmpOperationCycle_sp->getName().c_str() );
      retCode = removePlugin( tmpOperationCycle_sp->getUID() );
   }
   else
   {
      DIA_TR_WRN( "Error occurred during removing of Operation Cycle with uid = %u with errCode = %u.", f_uid, retCode );
   }

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult DemOperationCycleManager::operationCycleStart( const UID f_uid, Notify const f_notifyMe )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   dia::IDem* interface_p { nullptr };

   if( ( ukernel::queryInterface<dia::IDem>( &interface_p ) == DIA_SUCCESS ) && ( nullptr != interface_p ) )
   {
      auto tmpObj_p { getInstanceOfDemOperationCycleManager() };

      DIA_TR_INF( "Pushing to Queue." );
      auto event_sp = std::make_shared<ukernel::Event>(
         std::string( "EV_DEM_OPERATION_CYCLE_START" ),
         [tmpObj_p, f_uid, f_notifyMe]
            {
               if( nullptr != tmpObj_p )
               {
                  tmpObj_p->handleOperationCycleStart( f_uid, f_notifyMe );
               }
            }
         );

      retCode = interface_p->postEvent( event_sp );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

//! Start Operation Cycle (check if already started --> restart) and inform listener
//!
void DemOperationCycleManager::handleOperationCycleStart( const UID f_uid, Notify const f_notifyMe )
{
   DIA_TR_SCOPE();

   // query the operation cycle
   std::shared_ptr<DemOperationCycle> operationCycle_sp { nullptr };
   tDiaResult                         retCode { queryPluginByKey( f_uid, operationCycle_sp ) };

   if( ( nullptr != operationCycle_sp ) && ( DIA_SUCCESS == retCode ) )
   {
      DIA_TR_INF( "Starting Operation Cycle with ID: %u (%s) from Manager!", operationCycle_sp->getUID(), operationCycle_sp->getName().c_str() );

      // get listener for operation cycles
      IDemOperationCycleListener* listener_p { nullptr };
      tDiaResult                  retCodeListener { DIA_FAILED };

      if( Notify::None != f_notifyMe )
      {
         retCodeListener = ukernel::queryListener<IDemOperationCycleListener>( &listener_p );

         if( ( DIA_SUCCESS != retCodeListener ) || ( nullptr == listener_p ) )
         {
            DIA_TR_INF( "No Listener available %u", retCodeListener );
         }
      }

      // check if operation cycle is active --> if true we have to stop them first
      if( operationCycle_sp->operationCycleIsActive() )
      {
         retCode = operationCycle_sp->operationCycleEnd();

         // check if we could stop the operation cycle
         if( DIA_SUCCESS != retCode )
         {
            DIA_TR_ERR( "Stopping active operation cycle failed" );
         }

         // Notification handling
         if( ( Notify::StartEnd == f_notifyMe ) || ( Notify::End == f_notifyMe ) )
         {
            // stop operation cycle
            if( ( DIA_SUCCESS == retCode ) && ( DIA_SUCCESS == retCodeListener ) && ( nullptr != listener_p ) )
            {
               // inform listener that we stopped the operation cycle
               listener_p->onOperationCycleEnd( f_uid );
               listener_p->onOperationStateChange( f_uid, m_endOperationCycleID );
            }
         }
      }

      // start operation cycle
      retCode = operationCycle_sp->operationCycleStart();

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_ERR( "Starting active operation cycle failed" );
      }

      // Notification handling
      if( ( Notify::StartEnd == f_notifyMe ) || ( Notify::Start == f_notifyMe ) )
      {
         // inform all listeners
         if( ( DIA_SUCCESS == retCode ) && ( DIA_SUCCESS == retCodeListener ) && ( nullptr != listener_p ) )
         {
            // inform listener that we start the operation cycle
            listener_p->onOperationCycleStart( f_uid );
            listener_p->onOperationStateChange( f_uid, m_startOperationCycleID );
         }
         else
         {
            if( ( DIA_SUCCESS != retCodeListener ) || ( nullptr == listener_p ) )
            {
               DIA_TR_INF( "No Listener available" );
            }

            if( ( DIA_SUCCESS != retCode ) )
            {
               DIA_TR_WRN( "Something went wrong, please check last logs" );
            }
         }
      }
   }
}

// ----------------------------------------------------------------------------

tDiaResult DemOperationCycleManager::operationCycleEnd( const UID f_uid, Notify const f_notifyMe )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   dia::IDem* interface_p { nullptr };

   if( ( ukernel::queryInterface<dia::IDem>( &interface_p ) == DIA_SUCCESS ) && ( nullptr != interface_p ) )
   {
      auto tmpObj_p { getInstanceOfDemOperationCycleManager() };

      DIA_TR_INF( "Pushing to Queue." );
      auto event_sp = std::make_shared<ukernel::Event>(
         std::string( "EV_DEM_OPERATION_CYCLE_END" ),
         [tmpObj_p, f_uid, f_notifyMe]
            {
               if( nullptr != tmpObj_p )
               {
                  tmpObj_p->handleOperationCycleEnd( f_uid, f_notifyMe );
               }
            }
         );

      retCode = interface_p->postEvent( event_sp );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

//! End Operation Cycle and inform listener
//!
void DemOperationCycleManager::handleOperationCycleEnd( const UID f_uid, Notify const f_notifyMe )
{
   DIA_TR_SCOPE();

   // query the operation cycle
   std::shared_ptr<DemOperationCycle> tmpOperationCycle_sp;
   tDiaResult                         retCode { queryPluginByKey( f_uid, tmpOperationCycle_sp ) };

   if( ( nullptr != tmpOperationCycle_sp ) && ( DIA_SUCCESS == retCode ) )
   {
      DIA_TR_INF( "End Operation Cycle with ID: %u (%s) from Manager!", tmpOperationCycle_sp->getUID(), tmpOperationCycle_sp->getName().c_str() );

      // stop active operation cycle
      if( tmpOperationCycle_sp->operationCycleIsActive() )
      {
         retCode = tmpOperationCycle_sp->operationCycleEnd();

         if( DIA_SUCCESS != retCode )
         {
            DIA_TR_ERR( "Stopping active operation cycle failed" );
         }
         else
         {
            if( ( Notify::End == f_notifyMe ) || ( Notify::StartEnd == f_notifyMe ) )
            {
               DIA_TR_INF( "inform listener of ending operation cycle." );
               IDemOperationCycleListener* listener_p { nullptr };

               // inform all listeners
               if( ( DIA_SUCCESS == ukernel::queryListener<IDemOperationCycleListener>( &listener_p ) ) && ( nullptr != listener_p ) )
               {
                  listener_p->onOperationCycleEnd( f_uid );
                  listener_p->onOperationStateChange( f_uid, m_endOperationCycleID );
               }
               else
               {
                  DIA_TR_INF( "No Listener available" );
               }
            }
         }
      }
      else // operation cycle is not active so stopping is easy
      {
         DIA_TR_INF( "End on a non active operation cycle called." );
      }
   }
}

//-----------------------------------------------------------------------------

void DemOperationCycleManager::operationCycleStart( Notify const /*f_notifyMe*/ )
{
   DIA_TR_SCOPE();

   // \TODO: call last added operation cycle?
   //
   //
   //     std::shared_ptr<DemOperationCycle> tmpOperationCycle_sp = nullptr;
   //
   //     tDiaResult retCode = queryPluginByKey ( 237528342, tmpOperationCycle_sp );
   //
   //     if ( DIA_SUCCESS == retCode )
   //     {
   //         tmpOperationCycle_sp->operationCycleStart();
   //     }
   //     else
   //     {
   //         // \TODO Error handling
   //
   //     }
   //
}

//
//
//
// //! Process the event that a new operation cycle has been ended.
// void DemOperationCycleManager::operationCycleEnd ( void )
// {
//         DIA_TR_SCOPE();
//
// };

//-----------------------------------------------------------------------------

// tDiaResult DemOperationCycleManager::addListener ( const std::shared_ptr<IDemOperationCycleListener>& pListener )
// TODO currently Interface class does not support shared_ptr ... should be changed!
tDiaResult DemOperationCycleManager::addListener( IDemOperationCycleListener* f_listener_p )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   if( nullptr != f_listener_p )
   {
      retCode = ukernel::setInterfaceListener<IDemOperationCycleListener>( f_listener_p );

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_ERR( "setInterfaceListener<IDemOperationCycleListener> ( f_listener_p ) failed with %u. (f_listener_p=0x%08X)", retCode,
                     f_listener_p );
      }
   }
   else
   {
      DIA_TR_WRN( "f_listener_p is not initialized!" );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

// tDiaResult DemOperationCycleManager::removeListener ( const std::shared_ptr<IDemOperationCycleListener>& pListener )
// TODO currently Interface class does not support shared_ptr ... should be changed!
tDiaResult DemOperationCycleManager::removeListener( IDemOperationCycleListener* f_listener_p )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   if( nullptr != f_listener_p )
   {
      retCode = ukernel::unsetInterfaceListener<IDemOperationCycleListener>( f_listener_p );

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_ERR( "unsetInterfaceListener<IDemOperationCycleListener> ( f_listener_p ) failed with %u. (f_listener_p=0x%08X)", retCode,
                     f_listener_p );
      }
   }
   else
   {
      DIA_TR_WRN( "f_listener_p is not initialized!" );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

bool DemOperationCycleManager::isSetupDoneForOperationCycle( const UID f_uid )
{
   DIA_TR_SCOPE();
   bool retCode { false };

   std::shared_ptr<DemOperationCycle> tmpOperationCycle_sp;

   // query the operation cycle
   tDiaResult errCode { queryPluginByKey( f_uid, tmpOperationCycle_sp ) };

   if( ( nullptr != tmpOperationCycle_sp ) && ( DIA_SUCCESS == errCode ) )
   {
      retCode = tmpOperationCycle_sp->isSetupDone();
   }

   return retCode;
}

//-----------------------------------------------------------------------------

//!
bool DemOperationCycleManager::isOperationCycleActive( const UID f_uid )
{
   DIA_TR_SCOPE();
   bool retCode { false };

   std::shared_ptr<DemOperationCycle> tmpOperationCycle_sp;

   // query the operation cycle
   tDiaResult errCode { queryPluginByKey( f_uid, tmpOperationCycle_sp ) };

   if( ( nullptr != tmpOperationCycle_sp ) && ( DIA_SUCCESS == errCode ) )
   {
      retCode = tmpOperationCycle_sp->operationCycleIsActive();
   }

   return retCode;
}

// ----------------------------------------------------------------------------

void DemOperationCycleManager::setOperationCycleActive( const UID f_uid )
{
   DIA_TR_SCOPE();

   // query the operation cycle
   std::shared_ptr<DemOperationCycle> operationCycle_sp { nullptr };
   tDiaResult                         retCode { queryPluginByKey( f_uid, operationCycle_sp ) };

   if( ( nullptr != operationCycle_sp ) && ( DIA_SUCCESS == retCode ) )
   {
      // set operation cycle active
      operationCycle_sp->setOperationCycleActive();
   }
   else
   {
      DIA_TR_ERR( "Setting operation cycle active failed" );
   }
}

//-----------------------------------------------------------------------------

size_t DemOperationCycleManager::getNumberOfOperationCycles() const
{
   return( getNumberOfPlugins() );
}

//-----------------------------------------------------------------------------

} // namespace dem

} // namespace dia
