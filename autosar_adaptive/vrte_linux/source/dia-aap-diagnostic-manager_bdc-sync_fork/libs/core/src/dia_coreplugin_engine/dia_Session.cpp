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
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_core.h>

#include "dia_ServiceDispatcher.h"
#include "dia_Session.h"
#include "dia_SessionController.h"
#include "dia_EngineServer.h"
#include "dia_ServiceHandler.h"

namespace dia {

namespace engine {

/*!
 * \brief Constructor
 *
 * \param[in]  sessionID
 * \param[in]  engine
 * \param[in]  p2
 *    P2_Server_max. Resolution [1 ms]
 * \param[in]  p2Ext
 *    P2*_Server_max. Resolution [1 ms] (!! NOT 10ms here !!)
 */
Session::Session( uint8_t sessionID, EngineServer& engine, const SessionTimingParameter& sessionTimingParameter )
   : mID( sessionID ),
     mIsActive( false ),
     mpEngine( &engine ),
     mSessionTimingParameter( sessionTimingParameter ),
     suppressSessionTiming( false )
{
   DIA_TR_SCOPE();
   mpDispatcher = new ServiceDispatcher();
}

/*!
 * \brief deprecated constructor with default values for P2/P2Ext
 *
 * \param[in]  sessionID
 * \param[in]  engine
 *
 * P2 and P2Ext will be set to default values
 */
Session::Session( uint8_t sessionID, EngineServer& engine )
   : mID( sessionID ),
     mIsActive( false ),
     mpEngine( &engine ),
     suppressSessionTiming( true )
{
   DIA_TR_SCOPE();
   mSessionTimingParameter.setP2Value( p2TimingDefaultValue );
   mSessionTimingParameter.setP2ExtValue( p2ExtTimingDefaultValue );
   mpDispatcher = new ServiceDispatcher();
}

/*!
 * \brief default constructor
 */
Session::Session( void )
   : mID( 0x00U ),
     mIsActive( false ),
     mpEngine( nullptr ),
     mpDispatcher( nullptr ),
     suppressSessionTiming( true )
{
   DIA_TR_SCOPE();
   mSessionTimingParameter.setP2Value( p2TimingDefaultValue );
   mSessionTimingParameter.setP2ExtValue( p2ExtTimingDefaultValue );
}

/*!
 * \brief destructor
 */
Session::~Session( void )
{
   mpEngine = nullptr;

   if( mpDispatcher )
   {
      delete mpDispatcher;
      mpDispatcher = nullptr;
   }
}

/*!
 * \brief Setter for engine pointer
 *
 * \return  DIA_SUCCESS
 */
tDiaResult Session::setEngine( EngineServer& engine )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "pEngine=0x%08X", &engine );
   mpEngine = &engine;

   return DIA_SUCCESS;
}

/*!
 * \brief Getter for dispatcher pointer.
 *
 * \return           pointer to mpDispatcher
 */
ServiceDispatcher* Session::getDispatcher()
{
   return mpDispatcher;
}

/*!
 *
 * \brief Will be called when session is entered.
 *
 * \return DIA_SUCCESS if everything is ok,
 *         DIA_FAILED in case of nullptr in mpEngine
 *
 */
tDiaResult Session::onEnterSession()
{
   DIA_TR_SCOPE();

   tDiaResult retVal = DIA_E_INVALID_POINTER;

   if( nullptr != mpEngine )
   {
      mIsActive = true;
      SessionController* pSessionMgr = mpEngine->getSessionController();

      if( nullptr != pSessionMgr )
      {
         pSessionMgr->vOnSessionUpdate( *this );
         // Once the session is updated, update the session timing value for the current session
         uint8_t const activeSessionId { mpEngine->getActiveSessionID() };

         // overwrite with values from sessionTimingParameters if available
         Session* pSession = nullptr;

         if( ( DIA_SUCCESS == pSessionMgr->querySession( &pSession, activeSessionId ) ) && ( nullptr != pSession ) )
         {
            DIA_TR_INF( "find activeSessionId %u in SessionController success", activeSessionId );
            mSessionTimingParameter = pSession->getSessionTimingParameter();
         }
         else
         {
            DIA_TR_ERR( "find activeSessionId %u in SessionController failed", activeSessionId );
         }
         DIA_TR_INF( "activeSessionID() = %u and P2Value = %u and P2Thresh = %u", activeSessionId, mSessionTimingParameter.getP2Value(), mSessionTimingParameter.getP2ThresholdValueIn_ms() );
      }

      //On entering a new session, calculate the processing time for the session based on the P2Ext timeout

      const uint32_t p2ExtValueReducedByThreshold { mSessionTimingParameter.getP2ExtValueReducedByThreshold() };
      DIA_TR_MIN( "Session = 0x%02x p2Value = %u p2ExtValueReducedByThreshold = %u", mpEngine->getActiveSessionID(), mSessionTimingParameter.getP2Value(), p2ExtValueReducedByThreshold );

      ServiceHandler::calculateAndSetProcessingTimeoutValue( p2ExtValueReducedByThreshold );

      // TODO: Or should DIA_SUCCESS only be set in case of nullptr != pSessionMgr?
      retVal = DIA_SUCCESS;
   }

   return retVal;
}

/*!
 *
 * \brief Will be called when session is left.
 *
 * \return DIA_SUCCESS if everything is ok,
 *         DIA_FAILED in case of nullptr in mpEngine
 *
 */
tDiaResult Session::onLeaveSession()
{
   DIA_TR_SCOPE();

   tDiaResult retVal = DIA_E_INVALID_POINTER;

   if( nullptr != mpEngine )
   {
      mIsActive = false;
      SessionController* const pSessionMgr = mpEngine->getSessionController();

      if( nullptr != pSessionMgr )
      {
         pSessionMgr->vOnSessionUpdate( *this );
      }
      // TODO: Or should DIA_SUCCESS only be set in case of nullptr != pSessionMgr?
      retVal = DIA_SUCCESS;
   }

   return retVal;
}

/*
 * \brief encodes mP2 and mP2Ext into responseData string as vector of uint8_t
 *
 * ISO14229 defines sessionParameterRecord as follows:
 * P2_Server_max:
 *    Default P2 Server_max timing supported by the
 *    server for the activated diagnostic session.
 *    Resolution: [1 ms], min. value: 0ms, max. value: 65535ms
 * P2*_Server_max:
 *    Enhanced (NRC 0x78) P2 Server_max supported
 *    by the server for the activated diagnostic
 *    session.
 *    Resolution: [10 ms], min. value: 0ms, max. value: 655350ms
 *
 * The content of mP2 and mP2Ext (= P2*_Server_max) is both stored in ms.
 * Therefore it is necessary to divide mP2Ext by 10 to encode mP2Ext in
 * resolution 10ms.
 */
tDiaResult Session::getResponseParameters( std::vector<uint8_t>& responseData )
{
   DIA_TR_SCOPE();

   if( !suppressSessionTiming )
   {
      responseData.push_back( static_cast<uint8_t>( mSessionTimingParameter.getP2Value() >> 8U ) );
      responseData.push_back( static_cast<uint8_t>( mSessionTimingParameter.getP2Value() ) );
      responseData.push_back( static_cast<uint8_t>( mSessionTimingParameter.getP2ExtValueIn_10ms() >> 8U ) );
      responseData.push_back( static_cast<uint8_t>( mSessionTimingParameter.getP2ExtValueIn_10ms() ) );
   }

   return DIA_SUCCESS;
}

/*!
 *
 * \brief Will be called when session will be reset.
 *
 * \return DIA_SUCCESS
 *
 */
tDiaResult Session::onResetSession()
{
   DIA_TR_SCOPE();
   mIsActive = false;

   return DIA_SUCCESS;
}

} // namespace engine

} // namespace dia
