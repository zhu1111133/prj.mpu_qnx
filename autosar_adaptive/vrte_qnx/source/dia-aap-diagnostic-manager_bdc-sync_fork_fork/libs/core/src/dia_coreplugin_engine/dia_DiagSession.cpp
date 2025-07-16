/*!
 * \file
 *
 * \brief      Virtual base class for the diagnostic session
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2005-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_core.h>
#include <dia_EngineManager.h>
#include <dia_Engine.h>
#include <dia_EngineConfiguration.h>
#include <dia_EngineServer.h>
#include <dia_EngineServerConfiguration.h>
#include <dia_HashCalculator.h>
#include <dia_MessageBuffer.h>
#include <dia_ServiceDispatcher.h>
#include "dia_DiagSession.h"
#include <dia_Event.h>
#include <string>
#include <dia_utilities.h>

namespace dia {

namespace engine {

//-----------------------------------------------------------------------------

DiagSession::DiagSession()
   : ukernel::ITimerListener(),
     m_diagMsgBuffer_p( nullptr ),
     m_engineId( DIA_UID_ENGINE_UNKNOWN )
{
   setupTimer();
}

//-----------------------------------------------------------------------------

DiagSession::DiagSession( UID const f_InstanceId )
   : ukernel::ITimerListener(),
     m_diagMsgBuffer_p( nullptr ),
     m_engineId( DIA_UID_ENGINE_UNKNOWN ),
     m_instanceId( f_InstanceId )
{
   setupTimer();
}

//-----------------------------------------------------------------------------

DiagSession::~DiagSession()
{
   m_diagMsgBuffer_p = nullptr;

   const tDiaResult result { m_timer.deleteTimer() };

   DIA_ASSERT( result == DIA_SUCCESS );

   (void) m_timer.removeTimerListener( this );
}

//-----------------------------------------------------------------------------

void DiagSession::setupTimer()
{
   if( m_timer.createTimer() == DIA_SUCCESS )
   {
      (void) m_timer.addTimerListener( this );
   }
   else
   {
      DIA_TR_ERR( "ERR: UNABLE TO SETUP TIMER !!" );
   }
}

//-----------------------------------------------------------------------------

tDiaResult DiagSession::restartTimer( uint32_t const f_value )
{
   // setup the timer object
   if( DIA_SUCCESS == stopTimer() )
   {
      return m_timer.setTime( f_value, 0U );
   }
   else
   {
      DIA_TR_ERR( "stop timer failed" );
   }

   return DIA_FAILED;
}

//-----------------------------------------------------------------------------

tDiaResult DiagSession::setDiagnosisMessageBuffer( /*const*/ EventReqRx& f_oEv )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   if( nullptr == f_oEv.poMsgBuffer() )
   {
      DIA_TR_ERR( "FAILED. INVALID MESSAGE BUFFER !" );

      return DIA_E_INVALID_POINTER;
   }

   auto payloadLen { f_oEv.poMsgBuffer()->u32GetDataLength() };
   auto payloadStr { ukernel::utils::bin2hexstr( f_oEv.poMsgBuffer()->u8GetBuffer(), (size_t) payloadLen, true, 5U ) };

   DIA_TR_INF( "setting message buffer: %s ...", payloadStr.c_str() );

   if( nullptr != m_diagMsgBuffer_p )
   {
      auto payloadLen2 { m_diagMsgBuffer_p->u32GetDataLength() };
      auto payloadStr2 { ukernel::utils::bin2hexstr( m_diagMsgBuffer_p->u8GetBuffer(), (size_t) payloadLen2, true, 5U ) };
      DIA_TR_INF( "active message buffer: %s ...", payloadStr2.c_str() );

      DIA_TR_ERR( "UNABLE TO SET BUFFER, BECAUSE BUFFER IS IN USE !" );

      return DIA_FAILED;
   }

   m_diagMsgBuffer_p = f_oEv.poMsgBuffer();

   m_engineId = DIA_UID_ENGINE_UNKNOWN;
   const EngineManager* pEngineMgr { getInstanceOfEngineManager() };

   if( nullptr == pEngineMgr )
   {
      DIA_TR_ERR( "FAILED. NO ENGINE MANAGER !" );

      return DIA_E_INVALID_POINTER;
   }

   const std::map<UID, Engine*>&          engines { pEngineMgr->getEngines() };
   std::map<UID, Engine*>::const_iterator cIter { engines.begin() };

   for( ; cIter != engines.end(); cIter++ )
   {
      if( ( nullptr != cIter->second ) && cIter->second->isServer() )
      {
         const EngineServer* pEngine { static_cast<EngineServer*>( cIter->second ) };

         if( ( nullptr != pEngine ) && pEngine->getServerConfiguration().validateProtocol( *m_diagMsgBuffer_p ) == DIA_SUCCESS )
         {
            m_engineId = ukernel::getHashCodeFromString( cIter->second->getName() );
            break;
         }
      }
   }

   if( m_engineId != DIA_UID_ENGINE_UNKNOWN )
   {
      DIA_TR_INF( "returned DIA_SUCCESS" );
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

void DiagSession::deleteDiagnosisMessageBuffer()
{
   DIA_TR_SCOPE();

   if( nullptr != m_diagMsgBuffer_p )
   {
      DIA_TR_INF( "delete poDiagMsgBuffer" );
      delete m_diagMsgBuffer_p;
      m_diagMsgBuffer_p = nullptr;
   }
   else
   {
      DIA_TR_INF( "no poDiagMsgBuffer to delete" );
   }
}

//-----------------------------------------------------------------------------

void DiagSession::vOnTimerElapsed( ukernel::TimerID /*f_Id*/ )
{
   DIA_TR_SCOPE_MIN();
   vEmit( new ukernel::EventTimeout() );
}

//-----------------------------------------------------------------------------

bool DiagSession::bIsServiceActive() const
{
   DIA_TR_SCOPE();

   bool retCode { false };

   EngineManager* pEngineMgr { getInstanceOfEngineManager() };

   if( nullptr != pEngineMgr )
   {
      EngineServer* pEngine { nullptr };

      if( ( pEngineMgr->queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, &pEngine ) == DIA_SUCCESS ) && ( nullptr != pEngine ) )
      {
         const auto pDispatcher { pEngine->getDispatcher() };

         if( nullptr != pDispatcher )
         {
            retCode = pDispatcher->bIsServiceActive();
         }
         else
         {
            DIA_TR_ERR( "pDispatcher points to nullptr" );
         }
      }
   }

   DIA_TR_INF( "bIsServiceActive returned retCode=0x%08X", retCode );

   return retCode;
}

} // namespace engine

} // namespace dia
