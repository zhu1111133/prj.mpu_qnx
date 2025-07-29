/*!
 * \file       dia_ResponseOnEventManager.cpp
 *
 * \brief      ROE Manager class
 *
 * \details    ROE Manager class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_ResponseOnEventManager.h"

#include <uds_services.h>
#include <dia_EngineManager.h>
#include <dia_EngineServer.h>
#include <dia_SessionController.h>
#include <dia_ConfigurationManager.h>
#include <dia_DemPersistenceManager.h>

#include "dia_DefaultCollectionStrategyDID.h"

namespace dia {

namespace roe {

// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "analyzed with PWI #35645", true);
DIA_IMPL_SINGLETON_NEW( ResponseOnEventManager )

t_ResponseOnEventManagerFP g_getInstanceOfResponseOnEventManager_fp { ResponseOnEventManager::getInstance };
t_voidFP g_releaseInstanceOfResponseOnEventManager_fp { ResponseOnEventManager::deleteInstance };

void setResponseOnEventManagerFunctionPointers
(
   t_ResponseOnEventManagerFP f_getInstanceOfEventManager_fp,
   t_voidFP                   f_releaseInstanceOfEventManager_fp
)
{
   g_getInstanceOfResponseOnEventManager_fp     = f_getInstanceOfEventManager_fp;
   g_releaseInstanceOfResponseOnEventManager_fp = f_releaseInstanceOfEventManager_fp;
}

std::shared_ptr<ResponseOnEventManager> getInstanceOfResponseOnEventManager( void )
{
   return g_getInstanceOfResponseOnEventManager_fp();
}

void releaseInstanceOfResponseOnEventManager( void )
{
   g_releaseInstanceOfResponseOnEventManager_fp();
}

//----------------------------------------------------------------------------------------

// RULECHECKER_comment(1, 53, check_max_cyclomatic_complexity, "legacy code to be further analyzed, see PWI #38183", true);
tDiaResult ResponseOnEventManager::activate()
{
   DIA_TR_SCOPE();

   if( true == m_isSetup.load( std::memory_order_acquire ) )
   {
      DIA_TR_WRN( "Schedulers were already created!" );

      return DIA_E_ALREADY_STARTED;
   }

   if( DIA_SUCCESS != loadDIDLengths() )
   {
      DIA_TR_ERR( "Failed to load DID lengths map!" );

      return DIA_FAILED;
   }

   if( false == startListeningToSessionChanges() )
   {
      DIA_TR_ERR( "Failed to start listening for session change events!" );

      return DIA_FAILED;
   }

   tDiaResult result { m_schedulersTimer.setup( m_configuration.m_msResponseOnEventSchedulerRate, true ) };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to setup the scheduler's timer!" );

      return DIA_FAILED;
   }

   if( ( DIA_SUCCESS != setupCollectionStrategy() ) ||
       ( DIA_SUCCESS != setupSchedulers() ) )
   {
      DIA_TR_ERR( "Failed to setupCollectionStrategy/setupSchedulers!" );

      return DIA_FAILED;
   }

   if( DIA_SUCCESS != loadPersistedEvents() )
   {
      DIA_TR_ERR( "Failed to load the stored events from persistency" );

      return DIA_FAILED;
   }

   m_isSetup = true;

   return DIA_SUCCESS;
}

//----------------------------------------------------------------------------------------
// RULECHECKER_comment(1, 34, check_max_cyclomatic_complexity, "legacy code to be further analyzed, see PWI #38183", true);
tDiaResult ResponseOnEventManager::deactivate()
{
   DIA_TR_SCOPE();

   tDiaResult result { DIA_SUCCESS };

   if( false == stopListeningToSessionChanges() )
   {
      DIA_TR_ERR( "Failed to stop listening for session change events!" );
      result = DIA_FAILED;
   }

   if( DIA_SUCCESS != tearDownSchedulers() )
   {
      DIA_TR_ERR( "Failed to tearDownSchedulers!" );
      result = DIA_FAILED;
   }

   if( DIA_SUCCESS != tearDownCollectionStrategy() )
   {
      DIA_TR_ERR( "Failed to tearDownCollectionStrategy!" );
      result = DIA_FAILED;
   }

   if( DIA_SUCCESS != m_schedulersTimer.tearDown() )
   {
      DIA_TR_ERR( "Failed to teardown the schedulers timer!" );
      result = DIA_FAILED;
   }

   m_isSetup = false;

   return result;
}

//----------------------------------------------------------------------------------------

tDiaResult ResponseOnEventManager::setupCollectionStrategy()
{
   DIA_TR_SCOPE();

   // If no function was supplied we use the default one
   if( nullptr == m_createDIDReadStrategy_fn )
   {
      m_createDIDReadStrategy_fn = []() -> std::shared_ptr<DefaultCollectionStrategyDID>
                                   {
                                      return std::make_shared<DefaultCollectionStrategyDID>();
                                   };
   }

   m_roeCollectionStrategyDID_sp = m_createDIDReadStrategy_fn();

   if( nullptr == m_roeCollectionStrategyDID_sp )
   {
      DIA_TR_ERR( "Failed to create the DID collection strategy!" );

      return DIA_E_INVALID_POINTER;
   }

   if( DIA_SUCCESS != m_roeCollectionStrategyDID_sp->setup() )
   {
      DIA_TR_ERR( "Failed to setup the DID collection strategy!" );

      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

//----------------------------------------------------------------------------------------

tDiaResult ResponseOnEventManager::setupSchedulers()
{
   DIA_TR_SCOPE();

   if( nullptr == m_roeCollectionStrategyDID_sp )
   {
      DIA_TR_ERR( "ROE collection strategy is null!" );

      return DIA_E_INVALID_POINTER;
   }

   std::shared_ptr<ResponseOnEventDIDScheduler> didScheduler_sp { std::make_shared<ResponseOnEventDIDScheduler>( m_schedulersTimer, m_configuration, m_roeCollectionStrategyDID_sp.get() ) };

   if( nullptr == didScheduler_sp )
   {
      DIA_TR_ERR( "Failed to create the DID scheduler!" );

      return DIA_E_INVALID_POINTER;
   }

   if( DIA_SUCCESS != didScheduler_sp->setup() )
   {
      DIA_TR_ERR( "Failed to setup the DID scheduler!" );

      return DIA_FAILED;
   }

   m_schedulerDID_sp = std::move( didScheduler_sp );

   return DIA_SUCCESS;
}

//----------------------------------------------------------------------------------------

tDiaResult ResponseOnEventManager::tearDownCollectionStrategy() const
{
   DIA_TR_SCOPE();

   // m_roeCollectionStrategyDID_sp is not initialized -> nothing to do
   if( nullptr == m_roeCollectionStrategyDID_sp )
   {
      return DIA_SUCCESS;
   }

   if( DIA_SUCCESS != m_roeCollectionStrategyDID_sp->tearDown() )
   {
      DIA_TR_ERR( "Failed to tearDown the DID collection strategy!" );

      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

//----------------------------------------------------------------------------------------

tDiaResult ResponseOnEventManager::tearDownSchedulers() const
{
   DIA_TR_SCOPE();

   if( nullptr == m_schedulerDID_sp )
   {
      DIA_TR_ERR( "Unexpected error: m_schedulerDID_sp is null" );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult               result { DIA_SUCCESS };
   dem::PersistenceManager* persistManager_p { dem::getInstanceOfPersistenceManager() };

   if( ( nullptr == persistManager_p ) ||
       ( DIA_SUCCESS != persistManager_p->save( m_schedulerDID_sp, m_defaultRoeFileName, true ) ) )
   {
      DIA_TR_ERR( "Failed to persist the ROE events." );
      result = DIA_FAILED;
   }

   if( DIA_SUCCESS != m_schedulerDID_sp->tearDown() )
   {
      result = DIA_FAILED;
      DIA_TR_ERR( "Failed to teardown the DID scheduler!" );
   }

   return result;
}

//----------------------------------------------------------------------------------------

tDiaResult ResponseOnEventManager::processRequest( ResponseOnEventEventRequest&& f_request )
{
   DIA_TR_SCOPE();

   if( false == m_isSetup )
   {
      // the manager is not ready for use
      return DIA_E_CONDITIONS_NOT_CORRECT;
   }

   tDiaResult result { DIA_SUCCESS };

   switch( f_request.getType() )
   {
      case ResponseOnEventType::startResponseOnEvent:
      {
         result = process_startResponseOnEvent( std::move( f_request ) );
      } break;

      case ResponseOnEventType::stopResponseOnEvent:
      {
         result = process_stopResponseOnEvent( std::move( f_request ) );
      } break;

      case ResponseOnEventType::clearResponseOnEvent:
      {
         result = process_clearResponseOnEvent( std::move( f_request ) );
      } break;

      case ResponseOnEventType::onChangeOfDataIdentifier:
      {
         result = process_onChangeOfDataIdentifier( std::move( f_request ) );
      } break;

      default:
      {
         DIA_TR_ERR( "Unsupported subfunction!" );
         result = DIA_E_SUBFUNCTION_NOT_SUPPORTED;
      } break;
   }

   return result;
}

//----------------------------------------------------------------------------------------

tDiaResult ResponseOnEventManager::process_onChangeOfDataIdentifier( ResponseOnEventEventRequest&& f_request )
{
   DIA_TR_SCOPE();

   ResponseOnEventEventRequest request { std::move( f_request ) };

   DIA_ASSERT( ResponseOnEventType::onChangeOfDataIdentifier == request.getType() );
   DIA_TR_ASSERT( nullptr != m_schedulerDID_sp );

   // This condition will cover the usecase when there is a pending start with storeEvent and we do not want
   // to reset the persisted state when receiving the first onChangeOfDataIdentifier request
   if( EventWindowType::unknownWindowTime != getWindowTime() )
   {
      (void) m_isStoreRequired.exchange( false );
   }

   // save the new window time
   (void) m_windowTime.exchange( request.getEventWindowTime() );

   const uint8_t  didByte1 { request.getEventTypeParameter( 0U ) };
   const uint8_t  didByte2 { request.getEventTypeParameter( 1U ) };
   auto&          strt { request.getSTRT() };
   const uint16_t did { static_cast<uint16_t>(
                           static_cast<uint16_t>( ( static_cast<uint16_t>( didByte1 ) << 8U ) )
                           | static_cast<uint16_t>( didByte2 )
                           ) };

   ResponseOnEventDIDScheduler::OnChangeOfDataIdentifierEventParams params { did, strt.getSID(), std::move( strt.releaseParameters() ) };

   DIA_TR_INF( "DID: %hu STRT: sid:%hu paramByteCount:%llu"
               , did
               , static_cast<uint16_t>( strt.getSID() )
               , strt.getParametersCount() );

   const tDiaResult result { m_schedulerDID_sp->postOnChangeOfDataIdentifierEvent( std::move( params ) ) };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to issue the onChangeOfDataIdentifier event! DID:%hu STRT{ SID: %u ParamsBytesCount:%llu }"
                  , did
                  , static_cast<uint32_t>( strt.getSID() )
                  , strt.getParametersCount() );
   }

   return result;
}

//----------------------------------------------------------------------------------------

tDiaResult ResponseOnEventManager::process_startResponseOnEvent( ResponseOnEventEventRequest&& f_request )
{
   DIA_TR_SCOPE();

   ResponseOnEventEventRequest request { std::move( f_request ) };

   DIA_ASSERT( ResponseOnEventType::startResponseOnEvent == request.getType() );
   DIA_TR_ASSERT( nullptr != m_schedulerDID_sp );

   if( false == saveCurrentSessionID() )
   {
      DIA_TR_ERR( "Failed to get the current session id!" );

      return DIA_E_GENERAL_REJECT;
   }

   // save the storage state of the incoming startROE request
   (void) m_isStoreRequired.exchange( request.getStorageState() );

   // save the source address and priority of the tester that issued the start event
   ( void ) m_startedByTesterSA.exchange( request.getRequesterTesterSA() );
   ( void ) m_startedByTesterPriority.exchange( request.getRequesterPriority() );

   const tDiaResult result { startAllSchedulers() };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to issue the start all schedulers!" );
   }

   DIA_TR_INF( "Start issued by tester %x with priority %hu in session %hu"
               , static_cast<uint32_t>( m_startedByTesterSA.load( std::memory_order_relaxed ) )
               , static_cast<uint16_t>( m_startedByTesterPriority.load( std::memory_order_relaxed ) )
               , static_cast<uint16_t>( m_startedInSessionID.load( std::memory_order_relaxed ) ) );

   return DIA_SUCCESS == result ? result : DIA_E_GENERAL_REJECT;
}

//----------------------------------------------------------------------------------------

tDiaResult ResponseOnEventManager::process_stopResponseOnEvent( ResponseOnEventEventRequest&& f_request )
{
   DIA_TR_SCOPE();

   ResponseOnEventEventRequest request { std::move( f_request ) };

   DIA_ASSERT( ResponseOnEventType::stopResponseOnEvent == request.getType() );
   DIA_TR_ASSERT( nullptr != m_schedulerDID_sp );

   // reset the persisted state when receiving a stopROE request
   (void) m_isStoreRequired.exchange( false );

   const tDiaResult result { stopAllSchedulers() };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to issue the stop all schedulers!" );
   }

   // do not attempt to start the schedulers when entering the default session anymore
   ( void ) m_startedInSessionID.exchange( -1 );

   return DIA_SUCCESS == result ? result : DIA_E_GENERAL_REJECT;
}

//----------------------------------------------------------------------------------------

tDiaResult ResponseOnEventManager::process_clearResponseOnEvent( ResponseOnEventEventRequest&& f_request )
{
   DIA_TR_SCOPE();

   ResponseOnEventEventRequest request { std::move( f_request ) };

   DIA_ASSERT( ResponseOnEventType::clearResponseOnEvent == request.getType() );
   DIA_TR_ASSERT( nullptr != m_schedulerDID_sp );

   // reset the persisted state when receiving a clearROE request
   (void) m_isStoreRequired.exchange( false );

   const tDiaResult result { m_schedulerDID_sp->postClearEvent() };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to issue the clearResponseOnEvent event!" );
   }

   return DIA_SUCCESS == result ? result : DIA_E_GENERAL_REJECT;
}

//----------------------------------------------------------------------------------------

// RULECHECKER_comment(1, 32, check_member_function_missing_const, "false positive - see PWI #39230", false);
bool ResponseOnEventManager::startListeningToSessionChanges()
{
   DIA_TR_SCOPE();

   dia::engine::EngineServer*  engineServer_p { nullptr };
   dia::engine::EngineManager* engineManager_p { dia::engine::getInstanceOfEngineManager() };

   if( nullptr == engineManager_p )
   {
      DIA_TR_ERR( "engineManager_p is nullptr." );

      return false;
   }

   if( ( DIA_SUCCESS != engineManager_p->queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineServer_p ) ) ||
       ( nullptr == engineServer_p ) )
   {
      DIA_TR_ERR( "Could not get the engine UDS server" );

      return false;
   }

   if( ( nullptr == engineServer_p->getSessionController() ) ||
       ( DIA_SUCCESS != engineServer_p->getSessionController()->addListener( this ) ) )
   {
      DIA_TR_ERR( "Failed to add the listener for session changes" );

      return false;
   }

   return true;
}

//----------------------------------------------------------------------------------------

// RULECHECKER_comment(1, 32, check_member_function_missing_const, "false positive - see PWI #39230", false);
bool ResponseOnEventManager::stopListeningToSessionChanges()
{
   DIA_TR_SCOPE();

   dia::engine::EngineServer*  engineServer_p { nullptr };
   dia::engine::EngineManager* engineManager_p { dia::engine::getInstanceOfEngineManager() };

   if( nullptr == engineManager_p )
   {
      DIA_TR_ERR( "engineManager_p is nullptr." );

      return false;
   }

   if( ( DIA_SUCCESS != engineManager_p->queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineServer_p ) ) ||
       ( nullptr == engineServer_p ) )
   {
      DIA_TR_ERR( "Could not get the engine UDS server" );

      return false;
   }

   if( ( nullptr == engineServer_p->getSessionController() ) ||
       ( DIA_SUCCESS != engineServer_p->getSessionController()->removeListener( this ) ) )
   {
      DIA_TR_ERR( "Failed to remove the listener for session changes" );

      return false;
   }

   return true;
}

//----------------------------------------------------------------------------------------

void ResponseOnEventManager::vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t f_oldSessionId )
{
   DIA_TR_SCOPE();

   /* ISO 14229-1:2020(E) page[117] - e)
       A DiagnosticSessionControl request moving to any non-default session shall stop the
       ResponseOnEvent service regardless whether a different non-default session than the current
       session or the same non-default session is activated. On returning to DefaultSession all
       ResponseOnEvent services which had previously been active in DefaultSession shall be reactivated.
    */

   if( -1 == getLastStartedInSessionID() )
   {
      // never started
      return;
   }

   DIA_TR_INF( "newSessionId:%hu / oldSessionId:%hu", static_cast<uint16_t>( f_newSessionId ),
               static_cast<uint16_t>( f_oldSessionId ) );

   if( ( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT == f_newSessionId ) && ( f_newSessionId != f_oldSessionId ) )
   {
      // entered default session
      handleDefaultSessionActive();
   }
   else if( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT != f_newSessionId )
   {
      // default session is no more the active one
      handleDefaultSessionInactive();
   }
   else
   {
      // nothing to do
      DIA_DBG_TR_INF( "Nothing to do, default -> default" );
   }
}

//----------------------------------------------------------------------------------------

void ResponseOnEventManager::handleDefaultSessionActive() const
{
   DIA_TR_SCOPE();

   if( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT != static_cast<uint8_t>( getLastStartedInSessionID() ) )
   {
      DIA_TR_INF( "Nothing to do, ROE not previously started in the default session" );

      return;
   }

   DIA_TR_INF( "Starting all ROE schedulers..." );

   // start all schedulers
   const tDiaResult result { startAllSchedulers() };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to start all schedulers!" );
   }
}

//----------------------------------------------------------------------------------------

void ResponseOnEventManager::handleDefaultSessionInactive() const
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Stopping all ROE schedulers..." );

   // stop all schedulers
   const tDiaResult result { stopAllSchedulers() };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to stop all schedulers!" );
   }
}

//----------------------------------------------------------------------------------------

tDiaResult ResponseOnEventManager::startAllSchedulers() const
{
   DIA_TR_SCOPE();

   // start the DID scheduler
   const tDiaResult result { m_schedulerDID_sp->postStartEvent() };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to issue the startResponseOnEvent event for the DID scheduler!" );
   }

   //! TODO-FUTURE: start the DTC scheduler here

   return DIA_SUCCESS;
}

//----------------------------------------------------------------------------------------

tDiaResult ResponseOnEventManager::stopAllSchedulers() const
{
   DIA_TR_SCOPE();

   // stop the DID scheduler
   const tDiaResult result { m_schedulerDID_sp->postStopEvent() };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to issue the stopResponseOnEvent event for the DID scheduler!" );
   }

   //! TODO-FUTURE: stop the DTC scheduler here

   return DIA_SUCCESS;
}

//----------------------------------------------------------------------------------------

bool ResponseOnEventManager::saveCurrentSessionID()
{
   DIA_TR_SCOPE();

   dia::engine::EngineServer*  engineServer_p { nullptr };
   dia::engine::EngineManager* engineManager_p { dia::engine::getInstanceOfEngineManager() };

   if( nullptr == engineManager_p )
   {
      DIA_TR_ERR( "engineManager_p is nullptr." );

      return false;
   }

   if( ( DIA_SUCCESS == engineManager_p->queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineServer_p ) ) &&
       ( nullptr != engineServer_p ) )
   {
      const uint8_t currentSessionID { engineServer_p->getActiveSessionID() };
      ( void ) m_startedInSessionID.exchange( static_cast<int16_t>( currentSessionID ) );

      return true;
   }
   else
   {
      DIA_TR_ERR( "Could not query the engine UDS server" );

      return false;
   }
}

//----------------------------------------------------------------------------------------

// RULECHECKER_comment(2, 55, check_max_cyclomatic_complexity, "legacy code to be further analyzed, see PWI #38183", true);
// RULECHECKER_comment(1, 55, check_max_control_nesting_depth, "legacy code to be further analyzed, see PWI #38183", true);
tDiaResult ResponseOnEventManager::loadDIDLengths()
{
   DIA_TR_SCOPE();

   dia::ukernel::ConfigurationManager* configManager_p { ukernel::getInstanceOfConfigurationManager() };

   if( nullptr == configManager_p )
   {
      DIA_TR_ERR( "ConfigurationManager is null!" );

      return DIA_E_INVALID_POINTER;
   }

   // Extract the parameters from configuration
   std::vector<std::string> allDIDsPath { std::string( "DCM" ), std::string( "AllDIDs" ) };

   std::shared_ptr<dia::ukernel::ConfigurationItem const> didLengthsConfigItem_sp { configManager_p->queryConfigurationItem( allDIDsPath ) };

   if( nullptr == didLengthsConfigItem_sp )
   {
      DIA_TR_ERR( "No configuration item found at DCM.AllDIDs" );

      return DIA_E_INVALID_POINTER;
   }

   const std::size_t childCount { didLengthsConfigItem_sp->getNumberOfChildren() };

   if( 0U < childCount )
   {
      for( std::size_t i = 0U; i < childCount; ++i )
      {
         std::shared_ptr<dia::ukernel::ConfigurationItem const> child_sp { didLengthsConfigItem_sp->getChildren( i ) };

         if( nullptr == child_sp )
         {
            continue;
         }

         uint16_t did { 0U };
         uint32_t didMinimumLength { 0U };
         uint32_t didMaximumLength { 0U };

         if( ( DIA_SUCCESS != child_sp->getAttributeByID( std::string( "id" ), did ) ) ||
             ( DIA_SUCCESS != child_sp->getAttributeByID( std::string( "minimumLength" ), didMinimumLength ) ) ||
             ( DIA_SUCCESS != child_sp->getAttributeByID( std::string( "maximumLength" ), didMaximumLength ) ) )
         {
            DIA_TR_ERR( "Failed to read the DID properties from configuration!" );

            return DIA_FAILED;
         }

         // insert the did lengths into the ROE internal cache
         ( void ) m_didLength.insert( { did, { didMinimumLength, didMaximumLength } } );
      }

      return DIA_SUCCESS;
   }

   return DIA_FAILED;
}

//----------------------------------------------------------------------------------------

tDiaResult ResponseOnEventManager::loadPersistedEvents()
{
   DIA_TR_SCOPE();

   DIA_TR_ASSERT( nullptr != m_schedulerDID_sp );

   dem::PersistenceManager* persistManager_p { dem::getInstanceOfPersistenceManager() };

   if( nullptr == persistManager_p )
   {
      DIA_TR_ERR( "Failed to getInstanceOfPersistenceManager()." );

      return DIA_E_INVALID_POINTER;
   }

   // load the persisted events
   tDiaResult result { persistManager_p->load( m_schedulerDID_sp, m_defaultRoeFileName ) };

   if( DIA_E_FILE_DOES_NOT_EXIST == result )
   {
      // return success since the ROE persistency file does not exist yet (i.e. first startup)
      return DIA_SUCCESS;
   }

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to load persisted data - errorCode(%u).", result );

      return DIA_FAILED;
   }

   // successfully read the ROE events from persistency, now resume the processing
   return resumeProcessingAtStartup();
}

//----------------------------------------------------------------------------------------

tDiaResult ResponseOnEventManager::resumeProcessingAtStartup()
{
   DIA_TR_SCOPE();

   DIA_TR_ASSERT( nullptr != m_schedulerDID_sp );

   // resume the ROE processing only if the persistency file contains non zero data
   if( 0U == getLastStartedByTesterSA() )
   {
      // nothing to do, just return success
      return DIA_SUCCESS;
   }

   // there is data in the peristency file: start resuming the ROE processing
   // save the persisted state into ResponseOnEventManager
   (void) m_isStoreRequired.exchange( true );
   (void) m_windowTime.exchange( EventWindowType::infiniteTimeToResponse );

   // The Default session is the active session at startup time according to ISO 14229-1:2020, Section 10.2.1
   if( false == saveCurrentSessionID() )
   {
      DIA_TR_ERR( "Failed to save the current session id!" );

      return DIA_FAILED;
   }

   tDiaResult result { startAllSchedulers() };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to start the ROE schedulers" );

      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

//----------------------------------------------------------------------------------------

} //roe

} //dia
