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

#include "dia_Engine.h"
#include "dia_EngineBody.h"

#include <dia_Timer.h>

namespace dia {

namespace engine {

EngineBody::EngineBody( void )
   : ukernel::Object(),
     ukernel::Listener(),
     ukernel::ITimerListener(),
     mpEngine( nullptr )
{
}

//-----------------------------------------------------------------------------

EngineBody::EngineBody( /*const*/ Engine& engine )
   : ukernel::Object(),
     ukernel::Listener(),
     ukernel::ITimerListener(),
     mpEngine( &engine )
{
   DIA_DBG_TR_INF( "EngineBody::EngineBody pEngine=0x%08X", &engine );
}

//-----------------------------------------------------------------------------

EngineBody::~EngineBody()
{
   (void) oTimer.deleteTimer();
   oTimer.removeTimerListener( this );
   mpEngine = nullptr;
}

//-----------------------------------------------------------------------------

tDiaResult EngineBody::setup()
{
   DIA_TR_SCOPE();

   // setup the timer used for this engine
   if( oTimer.createTimer() != DIA_SUCCESS )
   {
      DIA_TR_ERR( "returned DIA_FAILED" );

      return DIA_FAILED;
   }

   // timer creation was successful so we can register this engine as listener
   oTimer.addTimerListener( this );

   DIA_TR_INF( "returned DIA_SUCCESS" );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

void EngineBody::vOnTimerElapsed( ukernel::TimerID /*f_Id*/ )
{
   DIA_TR_SCOPE_MIN();
   //   getInstanceOfApplication()->postMessage( dia_Event(DIA_MSG_ID_TIMEOUT,&mEngine) );
//   getInstanceOfApplication()->postMessage(OSAL_NEW DiagSession::tclEventTimeout());
   DIA_TR_INF( "post message to application" );
}

//-----------------------------------------------------------------------------

//Session*
//EngineBody::getActiveSession ( void )
//{
//   Session* pSession = 0;
//   mEngine.
//}
//}

} // namespace engine

} // namespace dia
