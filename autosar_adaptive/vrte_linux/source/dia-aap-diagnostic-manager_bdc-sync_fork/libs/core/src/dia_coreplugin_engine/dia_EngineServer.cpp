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
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers

// 3rd library headers

// project headers
#include <dia_core.h>

#include "dia_EngineServer.h"
#include "dia_EngineBody.h"
#include "dia_EngineServerConfiguration.h"
#include "dia_SessionController.h"
#include "dia_Session.h"
#include "dia_ServiceHandler.h"
#include <dia_HashCalculator.h>
#include "dia_EngineUds.h"
#include "dia_EngineManager.h"


namespace dia {

namespace engine {

EngineServer::EngineServer( char const* f_Name, EngineServerConfiguration& f_Config )
   : Engine( f_Name, f_Config ),
     mServerConfig( f_Config )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

EngineServer::~EngineServer()
{
//   _BP_TRY_BEGIN
//   {
   mpDiagMsgBuffer = nullptr;

   if( nullptr != mpSessionMgr )
   {
      delete mpSessionMgr;
      mpSessionMgr = nullptr;
   }
//   }
//   _BP_CATCH_ALL
//   {
//      DIA_TR_ERR("EXCEPTION CAUGHT: EngineServer::~EngineServer !!!");
//      DIA_ASSERT_ALWAYS();
//   }
//   _BP_CATCH_END
}

//-----------------------------------------------------------------------------

tDiaResult EngineServer::setup()
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   // we setup the engine object only once
   if( mIsSetupDone )
   {
      DIA_TR_INF( "### ENGINE WAS ALREADY SET UP. RETURNING... ###" );

      return DIA_SUCCESS;
   }

   if( nullptr == mpBody )
   {
      DIA_TR_INF( "mpBody is a nullptr" );

      return retCode;
   }

   // configure the engine's body (the state machine)
   retCode = mpBody->setup();

   if( retCode != DIA_SUCCESS )
   {
      DIA_TR_INF( "### SETTING UP THE BODY HAS FAILED. RETURNING %u ###", retCode );

      return retCode;
   }

   DIA_TR_INF( "### READING ENGINE CONFIGURATION (ENGINE ADDR=0x%08X)... ###", this );

   // body was properly set up so we set up the session management now

   // read the identifiers of the supported sessions from the configuration object
   const std::vector<uint8_t>& sessions = mServerConfig.getSessions();

   DIA_TR_INF( "##### Number of supported Sessions: %d", sessions.size() );

   // we need at least one session (the default session)
   if( !sessions.empty() )
   {
      DIA_TR_INF( "##### Creating Session Manager #####" );
      mpSessionMgr = new SessionController( *this );

      if( nullptr == mpSessionMgr )
      {
         DIA_TR_INF( "### CREATION OF SESSION CONTROLLER HAS FAILED. RETURNING... ###" );

         return DIA_FAILED;
      }

      // now delegate to the session controller
      retCode = mpSessionMgr->setup();

      if( retCode == DIA_SUCCESS )
      {
         // setup is complete. protect the engine from setting it up again
         mIsSetupDone = true;
      }
   }
   else
   {
      DIA_TR_FAT( "No supported session, SessionManager cannot be created." );
      retCode = DIA_FAILED;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

//tDiaResult
//EngineServer::shutdown ( void ) const
//{
//   DIA_TR_SCOPE();
//
//   return DIA_SUCCESS;
//}

const EngineServerConfiguration& EngineServer::getServerConfiguration() const
{
   return static_cast<const EngineServerConfiguration&>( mServerConfig );
}

//-----------------------------------------------------------------------------

bool EngineServer::isSessionSupported( uint8_t sessionID ) const
{
   DIA_DBG_TR_INF( "sessionID=0x%02X  mpSessionMgr=0x%08X", sessionID, mpSessionMgr );

   return ( nullptr != mpSessionMgr ) ? mpSessionMgr->isSessionSupported( sessionID ) : false;
}

//-----------------------------------------------------------------------------

tDiaResult EngineServer::setSession( uint8_t sessionID )
{
   DIA_DBG_TR_INF( "sessionID=0x%02X  mpSessionMgr=0x%08X", sessionID, mpSessionMgr );

   return ( nullptr != mpSessionMgr ) ? mpSessionMgr->setSession( sessionID ) : DIA_FAILED;
}

//-----------------------------------------------------------------------------

tDiaResult EngineServer::querySession( Session** pSessionPtr, uint8_t sessionID )
{
   return ( nullptr != mpSessionMgr ) ? mpSessionMgr->querySession( pSessionPtr, sessionID ) : DIA_FAILED;
}

//-----------------------------------------------------------------------------

Session* EngineServer::getActiveSession()
{
   DIA_DBG_TR_INF( "mpSessionMgr=0x%08X", mpSessionMgr );

   return ( nullptr != mpSessionMgr ) ? mpSessionMgr->getActiveSession() : nullptr;
}

//-----------------------------------------------------------------------------

uint8_t EngineServer::getActiveSessionID()
{
   return ( getActiveSession() ) ? getActiveSession()->getID() : 0x00U;
}

//------------------------------------------------------------------------------

tDiaResult EngineServer::bAddServiceHandler( ServiceHandler* pHandler )
{
   DIA_TR_SCOPE();

   if( ( nullptr == pHandler ) || ( nullptr == mpSessionMgr ) )
   {
      DIA_TR_ERR( "##### FAILED TO ADD SERVICE HANDLER (ADDR=0x%08X) !!", pHandler );

      return DIA_FAILED;
   }

   DIA_DBG_TR_INF( "##### ADDING SERVICE HANDLER %s TO ENGINE %s !!", pHandler->getName(), mName );

   pHandler->setEngine( *this );

   tDiaResult retVal = mpSessionMgr->bAddServiceHandler( pHandler );

   DIA_TR_INF( "pHandler=0x%08X returned 0x%08X", pHandler, retVal );

   return retVal;
}

//------------------------------------------------------------------------------

tDiaResult EngineServer::bAddServiceHandler( ServiceHandler* pHandler, uint16_t argc, tArgsType argv[] )
{
   DIA_TR_SCOPE();

   if( ( nullptr == pHandler ) || ( nullptr == mpSessionMgr ) )
   {
      DIA_TR_INF( "##### FAILED TO ADD SERVICE HANDLER (ADDR=0x%08p) !!", pHandler );

      return DIA_FAILED;
   }

   DIA_DBG_TR_INF( "##### ADDING SERVICE HANDLER %s TO ENGINE %s !!", pHandler->getName(), mName );

   pHandler->setEngine( *this );

   std::vector<tArgsType> vecArgs;

   vecArgs.reserve( argc );

   for( uint16_t i = 0; i < argc; ++i )
   {
      vecArgs.push_back( argv[i] );
   }

   return mpSessionMgr->bAddServiceHandler( pHandler, vecArgs );
} //lint !e818 Info: pointer parameter could be declared as pointing to const

//-----------------------------------------------------------------------------

tDiaResult EngineServer::bAddServiceHandler( ServiceHandler* pHandler, uint16_t numSessions, const uint8_t sessions[] )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "#############################################################################" );
   DIA_TR_INF( "#" );
   DIA_TR_INF( "# ADDING SESSION SPECIFIC SERVICE HANDLER" );
   DIA_TR_INF( "#" );
   DIA_TR_INF( "#############################################################################" );

   if( ( nullptr == pHandler ) || ( nullptr == mpSessionMgr ) )
   {
      DIA_TR_INF( "##### FAILED TO ADD SERVICE HANDLER (ADDR=0x%08p) !!", pHandler );

      return DIA_FAILED;
   }

   DIA_DBG_TR_INF( "##### ADDING SERVICE HANDLER %s TO ENGINE %s !!", pHandler->getName(), mName );

   pHandler->setEngine( *this );

   // we are creating a null object here
   std::vector<tArgsType> vecArgs;

   // populate the session vector to be passed the session manager
   std::vector<uint8_t> vecSessions;

   vecSessions.reserve( numSessions );

   for( uint16_t j = 0; j < numSessions; ++j )
   {
      DIA_TR_INF( "#############################################################################" );
      DIA_TR_INF( "#" );
      DIA_TR_INF( "# Binding Handler %s to session 0x%02x", pHandler->getName(), sessions[j] );
      DIA_TR_INF( "#" );
      DIA_TR_INF( "#############################################################################" );
      vecSessions.push_back( sessions[j] );
   }

   return mpSessionMgr->bAddServiceHandler( pHandler, vecSessions, vecArgs );
}

//-----------------------------------------------------------------------------

tDiaResult EngineServer::bAddServiceHandler( ServiceHandler* pHandler, uint16_t numSessions, const uint8_t sessions[], uint16_t argc, tArgsType argv[] )
{
   DIA_TR_SCOPE();

   if( ( nullptr == pHandler ) || ( nullptr == mpSessionMgr ) )
   {
      DIA_TR_INF( "##### FAILED TO ADD SERVICE HANDLER (ADDR=0x%08p) !!", pHandler );

      return DIA_FAILED;
   }

   DIA_DBG_TR_INF( "##### ADDING SERVICE HANDLER %s TO ENGINE %s !!", pHandler->getName(), mName );

   pHandler->setEngine( *this );

   std::vector<tArgsType> vecArgs;

   vecArgs.reserve( argc );

   for( uint16_t i = 0; i < argc; ++i )
   {
      vecArgs.push_back( argv[i] );
   }

   std::vector<uint8_t> vecSessions;

   vecSessions.reserve( numSessions );

   for( uint16_t j = 0; j < numSessions; ++j )
   {
      vecSessions.push_back( sessions[j] );
   }

   tDiaResult retVal = mpSessionMgr->bAddServiceHandler( pHandler, vecSessions, vecArgs );

   if( DIA_SUCCESS != retVal )
   {
      DIA_TR_INF( "returning 0x%08X", retVal );
   }

   return retVal;
} //lint !e818 Info: pointer parameter could be declared as pointing to const

//-----------------------------------------------------------------------------

ServiceDispatcher* EngineServer::getDispatcher()
{
   DIA_TR_SCOPE();

   ServiceDispatcher* pDispatcher { nullptr };

   // retrieve a pointer to the active session that maintains a pointer to the required dispatcher
   Session* pSession { getActiveSession() };

   if( nullptr == pSession )
   {
      DIA_TR_INF( "pSession is nullptr" );
   }
   else
   {
      DIA_TR_INF( "##### ACTIVE SESSION (ID=0x%02X) !!", pSession->getID() );

      pDispatcher = pSession->getDispatcher();

      if( nullptr == pDispatcher )
      {
         DIA_TR_WRN( "pDispatcher is nullptr" );
      }
      DIA_TR_INF( "##### ACTIVE DISPATCHER (ID=0x%02X) !!", pDispatcher );
   }

   return pDispatcher;
}

//-----------------------------------------------------------------------------

std::vector<ServiceDispatcher*> EngineServer::getDispatchers()
{
   DIA_TR_SCOPE();

   std::vector<ServiceDispatcher*>   dispatcherVec;
   std::map<uint8_t, Session*> const sessionMap { mpSessionMgr->getSupportedSession() };

   dispatcherVec.reserve( sessionMap.size() );

   for( auto& item : sessionMap )
   {
      if( nullptr != item.second )
      {
         DIA_TR_INF( "Adding SESSION (ID=0x%02X) to vector.", item.second->getID() );
         dispatcherVec.push_back( item.second->getDispatcher() );
      }
   }

   return dispatcherVec;
}

//-----------------------------------------------------------------------------

//void
//Engine::vOnMessage ( const dia_Message& msg, void* ACT )
//{
//   if ( mpBody ) mpBody->acceptEvent(msg);
//}

//-----------------------------------------------------------------------------

//void
//Engine::setMessageBuffer ( MessageBuffer* pBuffer )
//{
//   mpDiagMsgBuffer = pBuffer;
//}
//
////-----------------------------------------------------------------------------
//
//void
//Engine::releaseMessageBuffer ()
//{
//   mpDiagMsgBuffer = nullptr;
//}
//
////-----------------------------------------------------------------------------
//
//MessageBuffer*
//Engine::getMessageBuffer () const
//{
//#ifndef __DIA_UNIT_TESTING__
//   MessageBufferUDS* pMsgBuffer = nullptr;
//   DiagSessionUds* pSession = getInstanceOfDiagSessionUDS();
//   if ( nullptr != pSession ) {
//      pMsgBuffer = &(pSession->oDiagMsgBuffer());
//   }
//
//   /*lint -save -e740 "Unusual pointer cast (incompatible indirect types)" */
//   /* This LINT warning is false, because both types MessageBuffer and MessageBufferUDS are related types. */
//   return (MessageBuffer*) pMsgBuffer;
//   /*lint -restore */
//#else
//   return nullptr;
//#endif
//}

//-----------------------------------------------------------------------------

//void
//Engine::setMessageProcessor ( enMsgProcID id )
//{
//   mpMessageProcessor = 0;
//   getInstanceOfApplication()->queryMessageProcessor(id,&mpMessageProcessor);
//}

//const EngineConfiguration&
//Engine::getConfiguration () const
//{
//   return mConfig;
//}

//-----------------------------------------------------------------------------

void EngineServer::setMessageBuffer( MessageBuffer* pBuffer )
{
   mpDiagMsgBuffer = pBuffer;
}

//-----------------------------------------------------------------------------

void EngineServer::releaseMessageBuffer()
{
   mpDiagMsgBuffer = nullptr;
}

//-----------------------------------------------------------------------------

MessageBuffer* EngineServer::getMessageBuffer() const
{
   // We could use DIA_TR_VRB but even then, we create a huge amount of log messages
   // DIA_TR_INF("EngineServer::getMessageBuffer this=0x%08X", this);

   MessageBufferUDS* pMsgBuffer = nullptr;

   auto               engineMgr_p = engine::getInstanceOfEngineManager();
   engine::EngineUds* engineUds_p { nullptr };

   if( ( nullptr != engineMgr_p ) && ( DIA_SUCCESS == engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p ) ) && ( nullptr != engineUds_p ) )
   {
      pMsgBuffer = &( engineUds_p->oDiagMsgBuffer() );
   }

   /*lint -save -e740 "Unusual pointer cast (incompatible indirect types)" */

   /* This LINT warning is false, because both types MessageBuffer and MessageBufferUDS are related types. */
   return (MessageBuffer*) pMsgBuffer;
   /*lint -restore */
}

} // namespace engine

} // namespace dia
