/*!
 * \file
 *
 * \brief      Manager class that manages different kinds of engines
 *
 * \details    Manager class that manages and maintains different kinds of diagnosis engines,
 *             e.g. the UDS engine, Run-In engine, etc.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// C++ standard library headers
#include <map>
#include <string.h>

// 3rd library headers

// project headers
#include "dia_EngineServer.h"
#include "dia_EngineClient.h"
#include "dia_EngineManager.h"

#include <dia_ConfigurationManager.h>
#include <dia_HashCalculator.h>
#include <dia_LockScope.h>
#include <dia_utilities.h>

namespace dia {

namespace engine {

DIA_IMPL_SINGLETON( EngineManager )

std::string EngineManager::mQueueName { "DIA_EngineManager_Queue" };
constexpr uint32_t EngineManager::mQUEUE_SIZE;

t_EngineManagerFP g_getInstanceOfEngineManagerFP     = EngineManager::getInstance;
t_voidFP          g_releaseInstanceOfEngineManagerFP = EngineManager::deleteInstance;

void setEngineManagerFunctionPointers
(
   t_EngineManagerFP getInstanceOfEngineManager,
   t_voidFP          releaseInstanceOfEngineManager
)
{
   g_getInstanceOfEngineManagerFP     = getInstanceOfEngineManager;
   g_releaseInstanceOfEngineManagerFP = releaseInstanceOfEngineManager;
}

EngineManager* getInstanceOfEngineManager()
{
   return g_getInstanceOfEngineManagerFP();
}

void releaseInstanceOfEngineManager()
{
   g_releaseInstanceOfEngineManagerFP();
}

//-----------------------------------------------------------------------------

EngineManager::EngineManager()
   : ukernel::Object(),
     ActiveObject( "EngineManager_Thread" ),
     EventHandler( "EngineManager_EventHandler" ),
     mSyncObj( "EngineManager_LK" )
{
}

//-----------------------------------------------------------------------------

EngineManager::~EngineManager()
{
}

//-----------------------------------------------------------------------------

tDiaResult EngineManager::setup()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   ukernel::LockScope oLock( mSyncObj );

   for( std::map<UID, Engine*>::iterator iter = mEngineRep.begin(); iter != mEngineRep.end(); ++iter )
   {
      Engine* pEngine = iter->second;

      if( nullptr != pEngine )
      {
         DIA_TR_INF( "Engine(name='%s',UID=0x%08X,pEngine=%p)", pEngine->getName(), iter->first, pEngine );

         if( DIA_SUCCESS != pEngine->setup() )
         {
            DIA_TR_ERR( "FAILED TO SETUP ENGINE (ADDR=%p)", pEngine );
            retCode = DIA_FAILED;
            break;
         }
      }
      else
      {
         DIA_TR_WRN( "Nullptr inside of our mEngineRep" );
      }
   }

   if( nullptr == m_msgQueue_up )
   {
      DIA_TR_INF( "CREATING MESSAGE QUEUE this=%p", this );
      m_msgQueue_up = std::make_unique<ukernel::Queue<std::pair<uint16_t, std::shared_ptr<ukernel::Event>>>>( mQueueName, mQUEUE_SIZE );

      if( DIA_SUCCESS != m_msgQueue_up->open() )
      {
         DIA_TR_WRN( "message queue could not be opened. Return DIA_FAILED" );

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
   ukernel::ConfigurationManager const* const pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };

   // Path to ConfigItem
   std::vector<std::string> searchPathMemoryConfig { "UDS", "Engine", "Thread" };

   // query configuration item
   auto const threadInfo_ConfigItem { pConfigurationManager->queryConfigurationItem( searchPathMemoryConfig ) };

   int32_t threadPrio { DIA_DEFAULT_THREAD_PRIORITY };    //!< Priority  which shall be used for thread creation step (can be overwritten via ConfigItem)
   int32_t threadSched { DIA_DEFAULT_THREAD_SCHEDULER };  //!< Scheduler which shall be used for thread creation step (can be overwritten via ConfigItem)

   if( nullptr != threadInfo_ConfigItem )
   {
      threadInfo_ConfigItem->getAttributeByID( "Priority", threadPrio );
      DIA_TR_INF( "Thread Priority  == %d", threadPrio );
      threadInfo_ConfigItem->getAttributeByID( "Scheduler", threadSched );
      DIA_TR_INF( "Thread Scheduler == %d", threadSched );
   }

   //! \todo check if VARIANT_S_FTR_DIAG_DELAYED_START_DIA_UDS is still needed
   #ifndef VARIANT_S_FTR_DIAG_DELAYED_START_DIA_UDS
   // if VARIANT_S_FTR_DIAG_DELAYED_START_DIA_UDS is enabled thread is started once Runlevel 1 is reached
   startThread( threadPrio, threadSched );
   #endif /* VARIANT_S_FTR_DIAG_DELAYED_START_DIA_UDS */

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult EngineManager::shutdown( void )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   if( DIA_SUCCESS == initiateThreadShutdown() )
   {
      // wait until vThreadEntrypointObject() was left.
      auto waitForTerminationFuture = mWaitForTerminationPromise.get_future();
      waitForTerminationFuture.get();
   }
   else
   {
      DIA_TR_FAT( "call of initiateThreadShutdown() failed" );
      retCode = DIA_FAILED;
   }

   ukernel::LockScope oLock( mSyncObj );

   std::map<UID, Engine*>::iterator iter = mEngineRep.begin();

   for( ; iter != mEngineRep.end(); ++iter )
   {
      Engine* pEngine = iter->second;

      if( nullptr == pEngine )
      {
         DIA_TR_ERR( "FAILED TO SHUTDOWN ENGINE (NAME=-,ADDR=nullptr)" );
         retCode = DIA_FAILED;
         break;
      }
      else if( pEngine->shutdown() != DIA_SUCCESS )
      {
         DIA_TR_ERR( "FAILED TO SHUTDOWN ENGINE (NAME='%s',ADDR=%p)", pEngine->getName(), pEngine );
         retCode = DIA_FAILED;
         break;
      }
   }

   // close MessageQueue
   if( nullptr != m_msgQueue_up )
   {
      (void) m_msgQueue_up->close();
   }
   m_msgQueue_up.reset( nullptr );

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult EngineManager::addEngine( Engine& engine )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   // we use a hash code of the engine name as unique identifier
   const UID id = ukernel::getHashCodeFromString( engine.getName() );

   ukernel::LockScope oLock( mSyncObj );

   const std::map<UID, Engine*>::const_iterator iter = mEngineRep.find( id );

   if( iter == mEngineRep.end() )
   {
      DIA_TR_INF( "### ADDING ENGINE TO REPOSITORY (NAME='%s', ID=0x%08X, ADDR=0x%08p) ###", engine.getName(), id, ( &engine ) );
      mEngineRep[id] = &engine;
      retCode        = DIA_SUCCESS;
   }
   else
   {
      if( ::strcmp( engine.getName(), iter->second->getName() ) != 0 )
      {
         // same UID although the names are equal
         DIA_TR_ERR( "### Detected UID collision (UID = 0x%08x, 1st engine = \"%s\", 2nd engine = \"%s\" ###", id, engine.getName(), iter->second->getName() );
         retCode = DIA_E_UID_COLLISION;
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------
tDiaResult EngineManager::removeEngine( Engine& engine )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   // we use a hash code of the engine name as unique identifier
   UID const id = ukernel::getHashCodeFromString( engine.getName() );

   ukernel::LockScope oLock( mSyncObj );

   std::map<UID, Engine*>::const_iterator const iter = mEngineRep.find( id );

   if( iter != mEngineRep.end() )
   {
      DIA_TR_INF( "### REMOVING ENGINE FROM REPOSITORY (NAME='%s', ID=%d, ADDR=0x%08p) ###", engine.getName(), id, ( &engine ) );
      mEngineRep.erase( id );
      retCode = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_ERR( "%s not found", engine.getName() );
      retCode = DIA_E_NOT_FOUND;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult EngineManager::queryEngine( UID id, Engine** engine_pp )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   ukernel::LockScope oLock( mSyncObj );

   if( nullptr != engine_pp )
   {
      const std::map<UID, Engine*>::const_iterator iter = mEngineRep.find( id );

      if( iter != mEngineRep.end() )
      {
         *engine_pp = iter->second;
         DIA_TR_INF( "### ENGINE FOUND (ID=0x%08X, ADDR=0x%08X) ###", id, ( *engine_pp ) );
         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_WRN( "### ENGINE NOT FOUND (ID WAS 0x%08X) ###", id );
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

tDiaResult EngineManager::queryEngine( const char* name, Engine** engine_pp )
{
   DIA_TR_SCOPE();

   return this->queryEngine( ukernel::getHashCodeFromString( name ), engine_pp );
}

//-----------------------------------------------------------------------------

tDiaResult EngineManager::queryEngineServer( UID id, EngineServer** engineServer_pp )
{
   DIA_TR_SCOPE();

   Engine*          engine_p { nullptr };
   tDiaResult       retVal { DIA_FAILED };
   const tDiaResult retCode { this->queryEngine( id, &engine_p ) };

   if( ( retCode == DIA_SUCCESS ) && ( nullptr != engine_p ) && engine_p->isServer() && ( nullptr != engineServer_pp ) )
   {
      *engineServer_pp = static_cast<EngineServer*>( engine_p );
      DIA_TR_INF( "EngineServer is available." );
      retVal = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_ERR( "retCode=0x%08X", retCode );

      if( nullptr != engine_p )
      {
         DIA_TR_ERR( "engine_p->isServer() returned %s", ( engine_p->isServer() ? "true" : "false" ) );
      }
      else
      {
         DIA_TR_ERR( "engine_p is nullptr" );
      }
   }

   DIA_TR_INF( "returning 0x%08X", retVal );

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult EngineManager::queryEngineUdsServer( UID id, EngineUds** engineUds_pp )
{
   DIA_TR_SCOPE();

   Engine*               engine_p { nullptr };
   tDiaResult            retVal { DIA_FAILED };
   engine::EngineServer* engineServer_p { nullptr };
   const tDiaResult      retCode { this->queryEngine( id, &engine_p ) };

   if( ( retCode == DIA_SUCCESS ) && ( nullptr != engine_p ) && engine_p->isServer() && ( nullptr != engineUds_pp ) )
   {
      engineServer_p = static_cast<EngineServer*>( engine_p );
      *engineUds_pp  = static_cast<EngineUds*>( engineServer_p );
      DIA_TR_INF( "EngineUds is available." );
      retVal = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_ERR( "retCode=0x%08X", retCode );

      if( nullptr != engine_p )
      {
         DIA_TR_ERR( "engine_p->isServer() returned %s", ( engine_p->isServer() ? "true" : "false" ) );
      }
      else
      {
         DIA_TR_ERR( "engine_p is nullptr" );
      }
   }

   DIA_TR_INF( "returning 0x%08X", retVal );

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult EngineManager::queryEngineClient( UID id, EngineClient** engineController_pp )
{
   DIA_TR_SCOPE();

   Engine*    pEngine = nullptr;
   tDiaResult retCode = this->queryEngine( id, &pEngine );

   if( ( retCode == DIA_SUCCESS ) && ( nullptr != pEngine ) && pEngine->isClient() && ( nullptr != engineController_pp ) )
   {
      *engineController_pp = static_cast<EngineClient*>( pEngine );

      return DIA_SUCCESS;
   }

   return DIA_FAILED;
}

//-----------------------------------------------------------------------------

void EngineManager::vThreadEntrypointObject()
{
   DIA_TR_SCOPE();
   bool isDone { false };

   do
   {
      std::shared_ptr<ukernel::Event> nullEvent_sp { nullptr };
      auto                            element = std::make_pair( static_cast<uint16_t>( 0U ), nullEvent_sp );

      if( ( nullptr != m_msgQueue_up ) && ( m_msgQueue_up->getElement( element ) == DIA_SUCCESS ) )
      {
         std::shared_ptr<ukernel::Event> event_sp { element.second };
         DIA_TR_INF( "pMsg = %s", event_sp ? "not null" : "null" );

         if( ( nullptr != event_sp ) && ( nullptr != mShutdownEventName ) )
         {
            DIA_TR_INF( "current to be processed event: '%s'", event_sp->getName() );

            // catch shutdown event --> end thread if shutdown is provided
            if( event_sp->getName() == mShutdownEventName )
            {
               DIA_TR_INF( "Shutting Down EngineManager Thread ..." );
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
            DIA_TR_WRN( "event_sp or mShutdownEventName is nullptr" );
            isDone = true;
         }
      }
      else
      {
         DIA_TR_WRN( "m_msgQueue_up is nullptr or m_msgQueue_up->getElement() failed" );
         isDone = true;
      }
   } while( !isDone );

   DIA_TR_MIN( "# EngineManager THREAD IS GETTING TERMINATED" );

   mWaitForTerminationPromise.set_value();
}

//-----------------------------------------------------------------------------

tDiaResult EngineManager::postEvent( std::shared_ptr<ukernel::Event> f_event_sp )
{
   return postEvent( 0U, f_event_sp );
}

//-----------------------------------------------------------------------------

tDiaResult EngineManager::postEvent( uint16_t f_testerAddress, std::shared_ptr<ukernel::Event> f_event_sp )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   if( ( nullptr == f_event_sp ) || ( nullptr == m_msgQueue_up ) )
   {
      DIA_TR_WRN( "f_event_sp (%p) or m_msgQueue_up (%p) is a nullptr.", f_event_sp.get(), m_msgQueue_up.get() );
      retCode = DIA_E_INVALID_POINTER;
   }
   else
   {
      // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
      auto e = std::make_pair( f_testerAddress, f_event_sp );
      retCode = m_msgQueue_up->addElement( e );

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_WRN( "retCode=0x%08X m_msgQueue_up=%p", retCode, m_msgQueue_up.get() );
      }
      else
      {
         DIA_TR_INF( "Event '%s' successfully added to EngineManagerQueue", f_event_sp->getName() );
      }

      uint32_t queueMaxSize { mQUEUE_SIZE };
      uint32_t queueCurrentSize { static_cast<uint32_t>( m_msgQueue_up->getSize() ) };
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

tDiaResult EngineManager::removeAllEventsFromQueue( uint16_t const f_testerAddress )
{
   if( nullptr == m_msgQueue_up )
   {
      return DIA_SUCCESS; // no queue -> nothing to remove
   }

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto findByTesterAddress = [f_testerAddress] (std::pair<uint16_t, std::shared_ptr<ukernel::Event>> const& f_element) -> bool
                              {
                                 return( f_testerAddress == f_element.first );
                              };

   return( m_msgQueue_up->removeElements( findByTesterAddress ) );
}

//-----------------------------------------------------------------------------

/**
 * Post an event mShutdownEventName to the own queue to end the main loop
 * in vThreadEntrypointObject()
 */
tDiaResult EngineManager::initiateThreadShutdown()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   if( nullptr != m_msgQueue_up )
   {
      auto const pMsg = std::make_shared<ukernel::Event>( mShutdownEventName );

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
   }
   else
   {
      DIA_TR_ERR( "m_msgQueue_up is nullptr" );
      retCode = DIA_E_INVALID_POINTER;
   }

   return retCode;
}

} // namespace engine

} // namespace dia
