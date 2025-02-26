/*!
 * \file
 *
 * \brief      Manager class that manages different kinds of engines
 *
 * \details    Manager class that manages and maintains different kinds of diagnosis engines.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_DemEngineManager.h>
#include <dia_ConfigurationManager.h>
#include <dia_HashCalculator.h>
#include <dia_LockScope.h>
#include "dia_EngineDefs.h" // to get access to DIA_UID_ENGINE_CUSTOMER_UDS
#include <dia_utilities.h>

// 3rd library headers

// C++ standard library headers
#include <map>


namespace dia {

namespace dem {

DIA_IMPL_SINGLETON( DemEngineManager )

constexpr uint32_t DemEngineManager::s_eventQueueSize;

t_DemEngineManagerFP g_getInstanceOfDemEngineManagerFP     = DemEngineManager::getInstance;
t_voidFP             g_releaseInstanceOfDemEngineManagerFP = DemEngineManager::deleteInstance;

void setEngineManagerFunctionPointers
(
   t_DemEngineManagerFP getInstanceOfDemEngineManager,
   t_voidFP             releaseInstanceOfDemEngineManager
)
{
   g_getInstanceOfDemEngineManagerFP     = getInstanceOfDemEngineManager;
   g_releaseInstanceOfDemEngineManagerFP = releaseInstanceOfDemEngineManager;
}

void getEngineManagerFunctionPointers
(
   t_DemEngineManagerFP& f_getInstanceOfDemEngineManager_fp,
   t_voidFP&             f_releaseInstanceOfDemEngineManager_fp
)
{
   f_getInstanceOfDemEngineManager_fp     = g_getInstanceOfDemEngineManagerFP;
   f_releaseInstanceOfDemEngineManager_fp = g_releaseInstanceOfDemEngineManagerFP;
}

DemEngineManager* getInstanceOfDemEngineManager()
{
   return g_getInstanceOfDemEngineManagerFP();
}

void releaseInstanceOfDemEngineManager()
{
   g_releaseInstanceOfDemEngineManagerFP();
}

//-----------------------------------------------------------------------------

DemEngineManager::DemEngineManager()
   : ukernel::Object(),
     ActiveObject( "Dem.EngineMgrThread" ),
     EventHandler( "EngineManager_EventHandler" ),
     m_syncObj( "EngineManager_LK" )
{
}

//-----------------------------------------------------------------------------

DemEngineManager::~DemEngineManager()
{
}

//-----------------------------------------------------------------------------
//! \todo  here we use DCM DemEngine configuration --> maybe we need a config entry for DEM in our ConfigTree
tDiaResult DemEngineManager::setup()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   ukernel::LockScope oLock( m_syncObj );

   for( std::map<UID, DemEngine*>::iterator iter = m_demEngineRep.begin(); iter != m_demEngineRep.end(); ++iter )
   {
      DemEngine* demEngine_p { iter->second };

      if( nullptr != demEngine_p )
      {
         DIA_TR_INF( "DemEngine(name='%s',UID=0x%08X,demEngine_p=%p)", demEngine_p->getName(), iter->first, demEngine_p );

         if( DIA_SUCCESS != demEngine_p->setup() )
         {
            DIA_TR_ERR( "FAILED TO SETUP DemEngine (ADDR=%p)", demEngine_p );
            retCode = DIA_FAILED;
            break;
         }
      }
      else
      {
         DIA_TR_WRN( "Nullptr inside of our m_demEngineRep" );
      }
   }

   if( nullptr == m_eventQueue_up )
   {
      DIA_TR_INF( "CREATING MESSAGE QUEUE this=%p", this );
      m_eventQueue_up = std::make_unique<ukernel::Queue<std::shared_ptr<ukernel::Event>>>( m_eventQueueName, s_eventQueueSize );

      if( DIA_SUCCESS != m_eventQueue_up->open() )
      {
         DIA_TR_WRN( "message queue could not be created or opened. Return DIA_FAILED" );

         return DIA_FAILED;
      }
   }
   else
   {
      DIA_TR_ERR( "MESSAGE QUEUE already exist. this=0x%p", this );

      return DIA_FAILED;
   }

   // Try to overwrite default thread prio and scheduler policy by values from ConfigItem
   //  - if no values are provided we will use default values defined for all threads
   ukernel::ConfigurationManager const* const configurationManager_p { ukernel::getInstanceOfConfigurationManager() };
   // Path to ConfigItem
   //! \todo  here we use DCM DemEngine configuration --> maybe we need a config entry for DEM in our ConfigTree
   std::vector<std::string> searchPathMemoryConfig { "UDS", "Engine", "Thread" };
   // query configuration item
   auto const threadInfo_ConfigItem { configurationManager_p->queryConfigurationItem( searchPathMemoryConfig ) };
   int32_t    threadPrio { DIA_DEFAULT_THREAD_PRIORITY };   //!< Priority  which shall be used for thread creation step (can be overwritten via ConfigItem)
   int32_t    threadSched { DIA_DEFAULT_THREAD_SCHEDULER }; //!< Scheduler which shall be used for thread creation step (can be overwritten via ConfigItem)

   if( nullptr != threadInfo_ConfigItem )
   {
      threadInfo_ConfigItem->getAttributeByID( "Priority", threadPrio );
      DIA_TR_INF( "Thread Priority  == %d", threadPrio );
      threadInfo_ConfigItem->getAttributeByID( "Scheduler", threadSched );
      DIA_TR_INF( "Thread Scheduler == %d", threadSched );
   }
   startThread( threadPrio, threadSched );

   return retCode;
}

//-----------------------------------------------------------------------------
//! \todo stopControl shall be removed once stopcontrol is removed from Engine class
//   as finalize() inside stopcontrol shoud be possible to be called from shutdown()
tDiaResult DemEngineManager::stopControl()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   if( m_demEngineRep.end() != m_demEngineRep.find( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS ) )
   {
      if( nullptr == m_demEngineRep[dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS] )
      {
         DIA_TR_WRN( "m_engine_p is a nullptr." );
         retCode = DIA_E_INVALID_POINTER;
      }
      else
      {
         retCode = m_demEngineRep[dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS]->stopControl();

         if( DIA_SUCCESS != retCode )
         {
            DIA_TR_WRN( "Calling stopControl() of DemEngine failed." );
         }
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult DemEngineManager::shutdown( void )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   if( DIA_SUCCESS == initiateThreadShutdown() )
   {
      // wait until vThreadEntrypointObject() was left.
      auto waitForTerminationFuture = m_waitForTerminationPromise.get_future();
      waitForTerminationFuture.get();
   }
   else
   {
      DIA_TR_FAT( "call of initiateThreadShutdown() failed" );
      retCode = DIA_FAILED;
   }

   ukernel::LockScope oLock( m_syncObj );

   std::map<UID, DemEngine*>::iterator iter = m_demEngineRep.begin();

   for( ; iter != m_demEngineRep.end(); ++iter )
   {
      DemEngine* demEngine_p { iter->second };

      if( ( nullptr == demEngine_p ) || ( demEngine_p->shutdown() != DIA_SUCCESS ) )
      {
         DIA_TR_ERR( "FAILED TO SHUTDOWN DemEngine (NAME='%s',ADDR=%p)", ( nullptr != demEngine_p ) ? demEngine_p->getName() : "-", demEngine_p );
         retCode = DIA_FAILED;
         break;
      }
   }

   // close MessageQueue
   if( nullptr != m_eventQueue_up )
   {
      (void) m_eventQueue_up->close();
   }
   m_eventQueue_up.reset( nullptr );

   return retCode;
}

//-----------------------------------------------------------------------------

std::map<UID, DemEngine*> const& DemEngineManager::getDemEngines() const
{
   return m_demEngineRep;
}

//-----------------------------------------------------------------------------

tDiaResult DemEngineManager::addDemEngine( UID f_id, DemEngine& f_demEngine )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   ukernel::LockScope oLock( m_syncObj );

   const std::map<UID, DemEngine*>::const_iterator iter = m_demEngineRep.find( f_id );

   if( iter == m_demEngineRep.end() )
   {
      DIA_TR_INF( "### ADDING DemEngine TO REPOSITORY (NAME='%s', ID=%d, ADDR=0x%08p) ###", f_demEngine.getName(), f_id, ( &f_demEngine ) );
      m_demEngineRep[f_id] = &f_demEngine;
      retCode              = DIA_SUCCESS;
   }
   else
   {
      if( ::strcmp( f_demEngine.getName().c_str(), iter->second->getName().c_str() ) != 0 )
      {
         // same UID although the names are different
         DIA_TR_ERR( "### Detected UID collision (UID = 0x%08x, 1st DemEngine = \"%s\", 2nd DemEngine = \"%s\" ###", f_id, f_demEngine.getName(), iter->second->getName() );
         retCode = DIA_E_UID_COLLISION;
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------
tDiaResult DemEngineManager::removeDemEngine( UID f_id, DemEngine& f_demEngine )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   ukernel::LockScope oLock( m_syncObj );

   std::map<UID, DemEngine*>::const_iterator const iter = m_demEngineRep.find( f_id );

   if( iter != m_demEngineRep.end() )
   {
      DIA_TR_INF( "### REMOVING DemEngine FROM REPOSITORY (NAME='%s', ID=%d, ADDR=0x%08p) ###", f_demEngine.getName(), f_id, ( &f_demEngine ) );
      m_demEngineRep.erase( f_id );
      retCode = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_ERR( "%s not found", f_demEngine.getName() );
      retCode = DIA_E_NOT_FOUND;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult DemEngineManager::queryDemEngine( UID f_id, DemEngine** f_demEngine_pp )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   ukernel::LockScope oLock( m_syncObj );

   if( nullptr != f_demEngine_pp )
   {
      const std::map<UID, DemEngine*>::const_iterator iter = m_demEngineRep.find( f_id );

      if( iter != m_demEngineRep.end() )
      {
         *f_demEngine_pp = iter->second;
         DIA_TR_INF( "### DemEngine FOUND (ID=0x%08X, ADDR=0x%08X) ###", f_id, ( *f_demEngine_pp ) );
         retCode = DIA_SUCCESS;
      }
      else
      {
         *f_demEngine_pp = nullptr;
         DIA_TR_WRN( "### DemEngine NOT FOUND (ID WAS 0x%08X) ###", f_id );
      }
   }
   else
   {
      DIA_TR_ERR( "### INVALID POINTER ###" );
      retCode = DIA_E_INVALID_POINTER;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult DemEngineManager::queryDemEngine( const char* f_name, DemEngine** f_demEngine_pp )
{
   DIA_TR_SCOPE();

   return this->queryDemEngine( ukernel::getHashCodeFromString( f_name ), f_demEngine_pp );
}

//-----------------------------------------------------------------------------

void DemEngineManager::vThreadEntrypointObject()
{
   DIA_TR_SCOPE();
   bool isDone { false };

   do
   {
      std::shared_ptr<ukernel::Event> event_sp { nullptr };

      if( ( nullptr != m_eventQueue_up ) && ( m_eventQueue_up->getElement( event_sp ) == DIA_SUCCESS ) )
      {
         DIA_TR_INF( "pMsg = %s", event_sp ? "not null" : "null" );

         if( ( nullptr != event_sp ) && ( nullptr != m_shutdownEventName ) )
         {
            DIA_TR_INF( "current to be processed event: '%s'", event_sp->getName() );

            // catch shutdown event --> end thread if shutdown is provided
            if( event_sp->getName() == m_shutdownEventName )
            {
               DIA_TR_INF( "Shutting Down DemEngineManager Thread ..." );
               isDone = true;
            }
            else
            {
               // check if functor / callback exists will be performed inside of execute
               tDiaResult retFuncCall { event_sp->execute() };

               if( DIA_SUCCESS == retFuncCall )
               {
                  DIA_TR_INF( "Message executed successfully." );
               }
               else
               {
                  DIA_TR_WRN( "Message called leads to an error == 0x%x", retFuncCall );
               }
            }

            DIA_TR_INF( "Message Processed !!" );
         }
         else
         {
            DIA_TR_WRN( "event_sp or m_shutdownEventName is nullptr" );
            isDone = true;
         }
      }
      else
      {
         DIA_TR_WRN( "m_eventQueue_up is nullptr or m_eventQueue_up->getElement() failed" );
         isDone = true;
      }
   } while( !isDone );

   DIA_TR_MIN( "# DemEngineManager THREAD IS GETTING TERMINATED" );

   m_waitForTerminationPromise.set_value();
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngineManager::postEvent( std::shared_ptr<ukernel::Event> f_event_sp, bool f_atBegin )
{
   tDiaResult                                   retCode { DIA_E_INVALID_POINTER };
   std::vector<std::shared_ptr<ukernel::Event>> eventRepo;

   if( nullptr != f_event_sp )
   {
      eventRepo.push_back( f_event_sp );

      retCode = postEvent( eventRepo, f_atBegin );
   }
   else
   {
      DIA_TR_WRN( "Event is a nullptr." );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult DemEngineManager::postEvent( std::vector<std::shared_ptr<ukernel::Event>> f_eventRepo, bool f_atBegin )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   if( nullptr == m_eventQueue_up )
   {
      DIA_TR_WRN( "m_eventQueue_up is a nullptr." );
      retCode = DIA_E_INVALID_POINTER;
   }
   else if( f_eventRepo.empty() )
   {
      DIA_TR_WRN( "f_eventRepo is empty." );
      retCode = DIA_E_NOT_FOUND;
   }
   else
   {
      retCode = m_eventQueue_up->addVectorOfElements( f_eventRepo, f_atBegin );

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_WRN( "retCode=0x%08X m_eventQueue_up=%p", retCode, m_eventQueue_up.get() );
      }
      else
      {
         for( auto const& elem : f_eventRepo )
         {
            if( nullptr != elem )
            {
               DIA_TR_INF( "Event '%s' successfully added to EngineManagerQueue", elem->getName() );
            }
         }
      }

      uint32_t queueMaxSize { s_eventQueueSize };
      uint32_t queueCurrentSize { static_cast<uint32_t>( m_eventQueue_up->getSize() ) };
      float    queueUsage { static_cast<float>( queueCurrentSize ) / static_cast<float>( queueMaxSize ) };

      //print info if queue usage is greater than 80%.
      if( queueUsage > 0.8F )
      {
         DIA_TR_ERR( "queueMaxSize=%d CurrElemNum=%d", queueMaxSize, queueCurrentSize );
      }
   }
   DIA_ASSERT( retCode == DIA_SUCCESS );

   return retCode;
}

// ------------------------------------------------------------------------------------------------

/**
 * Post an event m_shutdownEventName to the own queue to end the main loop
 * in vThreadEntrypointObject()
 */
tDiaResult DemEngineManager::initiateThreadShutdown()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   if( nullptr != m_eventQueue_up )
   {
      auto const pMsg = std::make_shared<ukernel::Event>( m_shutdownEventName );

      // loop for the case that the queue is temporarily full. Maximum time of attempts is 10s
      uint32_t const maxAttempts { 100U };
      uint32_t       attemptCounter { 0U };

      do
      {
         retCode = postEvent( pMsg );

         if( DIA_SUCCESS != retCode )
         {
            DIA_TR_WRN( "PostMessage failed." );
            ukernel::utils::sleep_ms( 100U );
            ++attemptCounter;
         }
      } while( ( DIA_SUCCESS != retCode ) && ( attemptCounter < maxAttempts ) );

      // we have added shutdown event into our queue, we should close the queue now
      if( DIA_SUCCESS == retCode )
      {
         // close MessageQueue
         retCode = m_eventQueue_up->close();
      }
   }
   else
   {
      DIA_TR_ERR( "m_eventQueue_up is nullptr" );
      retCode = DIA_E_INVALID_POINTER;
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

} // namespace dem

} // namespace dia
