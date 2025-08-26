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
 * \copyright  (c) 2010-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "dia_ServiceHandlerGenericSessionControl.h"
#include "dia_SessionController.h"
#include "dia_EngineServer.h"
#include "dia_EngineServerConfiguration.h"
#include "dia_LookupKey.h"
#include "dia_Session.h"
#include <dia_Factory.h>
#include <dia_EngineFeatureToggle.h>

namespace dia {

using namespace engine::defsUds;
namespace engine {

constexpr uint8_t SC_LENGTH                      = 2U;               // The number of bytes in the data part
constexpr uint8_t DIA_SESSION_CTRL_RESULT_LENGTH = 2U;               // The number of bytes in the result

//------------------------------------------------------------------------------

ServiceHandlerGenericSessionControl::ServiceHandlerGenericSessionControl( void )
   : ukernel::Object(),
     ukernel::Listener(),
     ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericSessionControl", DIA_C_U8_UDS_SID_SESSION_CONTROL ),
     engine::ISessionListenerImpl(),
     mSessionID( 0xFFU )
{
   DIA_TR_SCOPE(); //lint !e1788: reviewed by gib2hi
}

// ----------------------------------------------------------------------------------------------------------------- //

ServiceHandlerGenericSessionControl::ServiceHandlerGenericSessionControl( std::vector<uint8_t> f_SupportedSessions )
   : ukernel::Object(),
     ukernel::Listener(),
     ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericSessionControl", DIA_C_U8_UDS_SID_SESSION_CONTROL ),
     engine::ISessionListenerImpl(),
     mSessionID( 0xFFU )
{
   DIA_TR_SCOPE(); //lint !e1788: reviewed by gib2hi

   for( auto const& value : f_SupportedSessions )
   {
      mLookupKeys.push_back( new engine::LookupKey( 0x10, value, DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED ) );
   }
}

ServiceHandlerGenericSessionControl::ServiceHandlerGenericSessionControl( uint8_t initialSession )
   : ukernel::Object(),
     ukernel::Listener(),
     ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericSessionControl", DIA_C_U8_UDS_SID_SESSION_CONTROL ),
     engine::ISessionListenerImpl(),
     mSessionID( initialSession )
{
   DIA_TR_SCOPE(); //lint !e1788: reviewed by gib2hi
}

// ----------------------------------------------------------------------------------------------------------------- //

ServiceHandlerGenericSessionControl::~ServiceHandlerGenericSessionControl( void )
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void ServiceHandlerGenericSessionControl::vProcessRequest( const std::vector<tArgsType>& /*vecArgs*/ )
{
   DIA_TR_SCOPE();

   //  Msg contents:
   //      byte[0] = Number of bytes in message (maybe)
   //      byte[1] = Service ID
   //      byte[2] = diagnosticSessionType

   // check if we have received the right coding value length
   uint32_t const dataLength { oDiagMsgBuffer().u32GetDataLength() };

   if( dataLength != SC_LENGTH )
   {
      DIA_TR_ERR( "SessionControl rejected because of invalid request length: %d expected: %d", dataLength, SC_LENGTH );

      vSendErrorCodeAsNRC( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );

      return;
   }

   mSessionID = ( oDiagMsgBuffer().u8GetSubServiceId() & DIA_C_U8_UDS_SUBID_MASK );

   if( nullptr != mpEngine )
   {
      if( mpEngine->isSessionSupported( mSessionID ) )
      {
         if( nullptr != mpEngine->getSessionController() )
         {
            (void) mpEngine->getSessionController()->addListener( this );
         }

         std::vector<uint8_t> results;
         // get the response parameters of the session that is requested
         engine::Session* pSession { nullptr };

         if( ( DIA_SUCCESS == mpEngine->querySession( &pSession, mSessionID ) ) && ( nullptr != pSession ) )
         {
            pSession->getResponseParameters( results );
         }

         // If feature is enabled first send the positive response before Session change
         // Session will be changed after receiving the Tx conf in the Postprocessing phase
         if( engine::FeatureToggle::FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF )
         {
            vSendPositiveResponseBeforeProcessing( static_cast<uint32_t>( DIA_SESSION_CTRL_RESULT_LENGTH /* e.g. 0x50 0x60 */ + results.size() ), results );
         }
         // If feature is disabled, Set the session before sending positive response
         else
         {
            if( DIA_SUCCESS == mpEngine->setSession( mSessionID ) )
            {
               if( nullptr != mpEngine->getSessionController() )
               {
                  // we are done, because the session change was a synchronous operation
                  // For async operaton, the listener is removed in vOnSessionChanged
                  mpEngine->getSessionController()->removeListener( this );
               }
               vSendPositiveResponse( static_cast<uint32_t>( DIA_SESSION_CTRL_RESULT_LENGTH /* e.g. 0x50 0x60 */ + results.size() ), &results );
            }
            else
            {
               DIA_TR_ERR( "Unable to set session ID=0x%02x", mSessionID );
               vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
            }
         }
      }
      else
      {
         DIA_TR_WRN( "Session not supported (ID=0x%02x) !!", mSessionID );
         vSendErrorCodeAsNRC( DIA_E_SUBFUNCTION_NOT_SUPPORTED );
      }
   }
   else
   {
      DIA_TR_ERR( "Engine not initialized, cannot switch session" );
   }
}

//------------------------------------------------------------------------------

void ServiceHandlerGenericSessionControl::vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t /*oldSessionId*/ )
{
   DIA_TR_SCOPE(); //lint !e1788: reviewed by gib2hi

   if( nullptr != mpEngine )
   {
      if( nullptr != mpEngine->getSessionController() )
      {
         mpEngine->getSessionController()->removeListener( this );
      }
      else
      {
         DIA_TR_ERR( "ERROR: getSessionController is nullptr. We cannot remove the listener." );
      }

      if( f_newSessionId == mSessionID )
      {
         if( engine::FeatureToggle::FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF )
         {
            sentResReadAndQuitIfNotAlreadyDone();
         }
         else
         {
            std::vector<uint8_t> results;

            engine::Session* pSession = nullptr;

            if( ( mpEngine->querySession( &pSession, mSessionID ) == DIA_SUCCESS ) && ( nullptr != pSession ) )
            {
               DIA_TR_INF( "mSessionID: %u  pSession->getID() = %d and P2Value = %u and P2Thresh = %u",
                           mSessionID,
                           pSession->getID(),
                           pSession->getSessionTimingParameter().getP2Value(),
                           pSession->getSessionTimingParameter().getP2ThresholdValueIn_ms() );
               (void) pSession->getResponseParameters( results );
            }

            vSendPositiveResponse( static_cast<uint32_t>( DIA_SESSION_CTRL_RESULT_LENGTH /* standard response length e.g. 0x10 0x60 */ + results.size() ), &results );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "ERROR: Engine not initialized" );
   }
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

void ServiceHandlerGenericSessionControl::postProcessRequest()
{
   DIA_TR_SCOPE();
   m_resReadyAndQuitSent = false;

   if( engine::FeatureToggle::FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF )
   {
      if( nullptr != mpEngine )
      {
         if( DIA_SUCCESS == mpEngine->setSession( mSessionID ) )
         {
            if( nullptr != mpEngine->getSessionController() )
            {
               // we are done, because the session change was a synchronous operation
               mpEngine->getSessionController()->removeListener( this );
            }

            sentResReadAndQuitIfNotAlreadyDone();
         }
         else
         {
            DIA_TR_ERR( "Unable to set session DIA_E_CONDITIONS_NOT_CORRECT %d", mSessionID );
            //vi81hi:The second response behavior is not defined, hence the below line should not be deleted but should stay commented out
            // vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
         }
      }
      else
      {
         DIA_TR_WRN( "ERROR: Engine not initialized, cannot switch session" );
      }
   }  // If feature is disabled there is no post processing
   else
   {
      DIA_TR_WRN( "Behavior not defined" );
   }
}

//------------------------------------------------------------------------------

void ServiceHandlerGenericSessionControl::sentResReadAndQuitIfNotAlreadyDone()
{
   if( !m_resReadyAndQuitSent )
   {
      vResReadyAndQuit();
      m_resReadyAndQuitSent = true;
   }
}

//------------------------------------------------------------------------------

void ServiceHandlerGenericSessionControl::vOnTimeout( void )
{
   DIA_TR_SCOPE();

   if( nullptr != mpEngine )
   {
      engine::SessionController* sessionCtrl_p { mpEngine->getSessionController() };

      if( nullptr != sessionCtrl_p )
      {
         sessionCtrl_p->removeListener( this );
         sessionCtrl_p->onSetSessionTimeout();
      }
   }
   else
   {
      DIA_TR_WRN( "ERROR: Engine not initialized" );
   }

   //Default handling with NRC
   ServiceHandlerUDS::vOnTimeout();
}

//------------------------------------------------------------------------------

tDiaResult ServiceHandlerGenericSessionControl::makeLookupKeys( std::vector<engine::LookupKey*>& f_Keys )
{
   DIA_TR_SCOPE();

   DIA_DBG_TR_INF( "ServiceHandlerGenericSessionControl::makeLookupKeys (mLookupKeys.size() = %d)", mLookupKeys.size() );

   mLookupKeys.clear();

   if( nullptr != mpEngine )
   {
      const std::vector<uint8_t>& supportedSessions = mpEngine->getServerConfiguration().getSessions();

      DIA_DBG_TR_INF( "ServiceHandlerGenericSessionControl::makeLookupKeys: num of supported sessions: %d", supportedSessions.size() );

      for( std::size_t i = 0; i < supportedSessions.size(); i++ )
      {
         DIA_DBG_TR_INF( "ServiceHandlerGenericSessionControl::makeLookupKeys: create key for session 0x%02x", supportedSessions[i] );
         mLookupKeys.push_back( new engine::LookupKey( 0x10, (uint8_t) supportedSessions[i], DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED ) );
      }
   }

   f_Keys = mLookupKeys;

   return DIA_SUCCESS;
}

} // namespace engine

} // namespace dia
