/*!
 * \file
 *
 * \brief      Routine Control Class for Executing System Commands
 *
 * \details    Routine to execute system commands
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_RoutineCtrlExecuteSystemCommand.h"
#include <algorithm>
#include <dia_utilities.h>
#include <dia_RoutineCtrlManager.h>

namespace dia {

namespace routines {

// ----------------------------------------------------------------------------------------------------------------- //

RoutineCtrlExecuteSystemCommand::RoutineCtrlExecuteSystemCommand( const std::string&              f_Name,
                                                                  uint16_t                        f_UdsID,
                                                                  const std::string&              f_CmdName,
                                                                  ConfigBits                      f_CfgMask,
                                                                  std::vector<std::string> const& f_FixedArgs )
   : ukernel::Object(),
     Routine( f_Name, f_UdsID, getRoutineType( f_CfgMask ) ),
     engine::SubProcess::IListener(),
     m_commandName( f_CmdName ),
     m_cfgMask( f_CfgMask ),
     m_fixedArgs( f_FixedArgs ),
     m_state( State::NOTRUN )
{
   DIA_TR_SCOPE();

   (void) RoutineCtrlExecuteSystemCommand::setup();
}

// ----------------------------------------------------------------------------------------------------------------- //

RoutineCtrlExecuteSystemCommand::RoutineCtrlExecuteSystemCommand( std::string const& f_Name,
                                                                  uint16_t const     f_UdsID,
                                                                  const std::string& f_CmdName,
                                                                  RoutineType        f_RoutineType )
   : RoutineCtrlExecuteSystemCommand( f_Name,
                                      f_UdsID,
                                      f_CmdName,
                                      RoutineType::SHORT_TERM == f_RoutineType ? (ConfigBits::CFG_PARAMS_SUPPORTED) : ( ConfigBits::CFG_PARAMS_SUPPORTED | ConfigBits::CFG_REQUEST_RESULT_SUPPORTED | ConfigBits::CFG_STOP_SUPPORTED )
                                      )
{
}

// ----------------------------------------------------------------------------------------------------------------- //

RoutineCtrlExecuteSystemCommand::~RoutineCtrlExecuteSystemCommand()
{
   (void) RoutineCtrlExecuteSystemCommand::tearDown();
}

// ----------------------------------------------------------------------------------------------------------------- //

char const* RoutineCtrlExecuteSystemCommand::stateToString( RoutineCtrlExecuteSystemCommand::State f_state )
{
   switch( f_state )
   {
      case State::STARTING: return "STARTING";

      case State::STARTED: return "STARTED";

      case State::RUNNING: return "RUNNING";

      case State::STOPPING: return "STOPPING";

      case State::STOPPED_PRE: return "STOPPED_PRE";

      case State::STOPPED: return "STOPPED";

      case State::DONE: return "DONE";

      case State::NOTRUN: return "NOTRUN";

      default: break;
   }

   return "INVALID";
}

// ----------------------------------------------------------------------------------------------------------------- //

void RoutineCtrlExecuteSystemCommand::setState( RoutineCtrlExecuteSystemCommand::State f_newState )
{
   DIA_TR_INF( "setState: %s --> %s", stateToString( m_state ), stateToString( f_newState ) );
   m_state = f_newState;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult RoutineCtrlExecuteSystemCommand::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult RoutineCtrlExecuteSystemCommand::tearDown()
{
   // kill child process if it exists
   deleteSubProcess();
   m_state = State::NOTRUN;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

void RoutineCtrlExecuteSystemCommand::vInitialize()
{
   DIA_TR_SCOPE();

   Routine::vInitialize();
   deleteSubProcess();
}

// ----------------------------------------------------------------------------------------------------------------- //

int RoutineCtrlExecuteSystemCommand::getExitCode()
{
   int res = ( nullptr != m_subProcess ) ? m_subProcess->getExitCode() : 0;

   DIA_TR_INF( "m_subProcess=%p res=%i", m_subProcess, res );

   return res;
}

// ----------------------------------------------------------------------------------------------------------------- //

void RoutineCtrlExecuteSystemCommand::getDefaultResult( std::vector<uint8_t>& f_Results )
{
   DIA_TR_SCOPE();
   f_Results.clear();

   if( !getConfig( ConfigBits::CFG_HIDE_EXIT_CODE ) )
   {
      f_Results.push_back( 0U );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

RoutineStatus RoutineCtrlExecuteSystemCommand::evaluateCommandResponse( std::vector<uint8_t>& f_results )
{
   DIA_TR_SCOPE();
   f_results.clear();
   uint8_t exitCode { static_cast<uint8_t>( getExitCode() ) };

   if( !getConfig( ConfigBits::CFG_HIDE_EXIT_CODE ) )
   {
      f_results.push_back( exitCode );
   }

   if( nullptr != m_subProcess )
   {
      std::string output = m_subProcess->getOutput();
      stringTail( output, m_MaxOutputLen );

      for( auto c : output )
      {
         f_results.push_back( static_cast<uint8_t>( c ) );
      }
   }

   RoutineStatus routineStatus { RoutineStatus::COMPLETED_AND_OK };

   if( ( 0 != exitCode ) && getConfig( ConfigBits::CFG_EXIT_CODE_TO_STATUS_NOK ) )
   {
      routineStatus = RoutineStatus::COMPLETED_AND_NOK;
   }

   return routineStatus;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult RoutineCtrlExecuteSystemCommand::evaluateStartParameters( std::vector<uint8_t> const& f_params, std::vector<std::string>& f_args )
{
   f_args.clear();
   f_args = m_fixedArgs;

   if( !getConfig( ConfigBits::CFG_PARAMS_SUPPORTED ) && !f_params.empty() )
   {
      return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
   }

   std::string arg;
   uint8_t     delim = static_cast<uint8_t>( ' ' );

   for( auto const u8 : f_params )
   {
      if( 0U == u8 )
      {
         delim = 0U;
         break;
      }
   }

   for( auto const u8 :f_params )
   {
      if( u8 == delim )
      {
         f_args.push_back( arg );
         arg.clear();
      }
      else
      {
         arg.push_back( static_cast<char>( u8 ) );
      }
   }

   if( !arg.empty() )
   {
      f_args.push_back( arg );
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

void RoutineCtrlExecuteSystemCommand::createSubProcess( std::string const& f_CommandName, std::vector<std::string> const& f_Args, bool f_CaptureStdOut, bool f_CaptureStdErr )
{
   m_subProcess = new engine::SubProcess( this,
                                          f_CommandName,
                                          f_Args,
                                          f_CaptureStdOut,
                                          f_CaptureStdErr
                                          );
}

// ----------------------------------------------------------------------------------------------------------------- //

void RoutineCtrlExecuteSystemCommand::deleteSubProcess()
{
   delete m_subProcess;
   m_subProcess = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult RoutineCtrlExecuteSystemCommand::start( std::vector<uint8_t>& f_Params, uint8_t /*f_timerValue*/ )
{
   DIA_TR_SCOPE();
   tDiaResult diaResult { DIA_FAILED };

   if( nullptr != m_subProcess )
   {
      DIA_TR_ERR( "allready active" );

      return diaResult;
   }

   // prepare processing of the routine
   vInitialize();
   std::vector<std::string> args;

   diaResult = evaluateStartParameters( f_Params, args );

   if( DIA_SUCCESS == diaResult )
   {
      createSubProcess( m_commandName,
                        args,
                        getConfig( ConfigBits::CFG_CAPTURE_STDOUT ),
                        getConfig( ConfigBits::CFG_CAPTURE_STDERR ) );

      if( ( nullptr != m_subProcess ) && ( DIA_SUCCESS == m_subProcess->start() ) )
      {
         setState( State::STARTING );
      }
      else
      {
         DIA_TR_ERR( "could not start subprocess" );
         diaResult = DIA_FAILED;
      }
   }
   else
   {
      DIA_TR_ERR( "INVALID PARAMETERS (ERR = 0x%08x)", diaResult );
   }

   if( DIA_SUCCESS != diaResult )
   {
      vInitialize();
   }

   return diaResult;
}

// ----------------------------------------------------------------------------------------------------------------- //

void RoutineCtrlExecuteSystemCommand::notifyManager()
{
   routines::RoutineCtrlManager::getInstance()->vOnRoutineUpdate( *this );
}

// ----------------------------------------------------------------------------------------------------------------- //

void RoutineCtrlExecuteSystemCommand::onSubProcessRunning()
{
   DIA_TR_SCOPE();

   if( State::STARTING != m_state )
   {
      return;
   }

   if( routines::RoutineType::LONG_TERM == getType() )
   {
      setState( State::STARTED );
      setStatus( RoutineStatus::IN_PROGRESS );
      // type2 routine needs answer on start
      mIsResultReady = true; // positive reponse means the routine is started successfully in case of long-term
      notifyManager();
   }
   else
   {
      setState( State::RUNNING );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void RoutineCtrlExecuteSystemCommand::onSubProcessDone()
{
   DIA_TR_SCOPE();

   if( State::RUNNING != m_state )
   {
      DIA_TR_ERR( "wrong state: %u", static_cast<uint32_t>( m_state ) );

      return;
   }
   setState( State::DONE );
   mIsResultReady = true;

   setStatus( evaluateCommandResponse( mResults ) );

   deleteSubProcess();
   DIA_TR_INF( "RoutineType=%s", routines::RoutineType::SHORT_TERM == getType() ? "SHORT" : "LONG" );

   if( routines::RoutineType::SHORT_TERM == getType() )
   {
      // type1 needs syncronous answer, notify manager
      notifyManager();
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void RoutineCtrlExecuteSystemCommand::stringTail( std::string& f_str, size_t f_maxLen )
{
   if( f_maxLen < f_str.size() )
   {
      f_str = f_str.substr( f_str.size() - f_maxLen, std::string::npos );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void RoutineCtrlExecuteSystemCommand::onSubProcessStopped()
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "m_state=%u m_subProcess=%p", static_cast<uint32_t>( m_state ), m_subProcess );

   if( ( nullptr == m_subProcess ) || ( State::STOPPING != m_state ) )
   {
      DIA_TR_ERR( "Wrong state" );

      return;
   }

   setState( State::STOPPED_PRE );
   mIsResultReady = true;
   evaluateCommandResponse( mResults );
   setStatus( RoutineStatus::ABORTED );
   deleteSubProcess();

   notifyManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

void RoutineCtrlExecuteSystemCommand::onSubProcessState( engine::SubProcess::State f_subProcessState )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "myState=%u SubProcessState=%u",
               static_cast<uint32_t>( m_state ),
               static_cast<uint32_t>( f_subProcessState ) );

   if( nullptr == m_subProcess )
   {
      DIA_TR_ERR( "m_subProcess==nullptr" );

      return;
   }
   switch( f_subProcessState )
   {
      case engine::SubProcess::State::RUNNING:
         onSubProcessRunning();
         break;

      case engine::SubProcess::State::DONE:
         onSubProcessDone();
         break;

      case engine::SubProcess::State::STOPPED:
         onSubProcessStopped();
         break;

      default:
         break;
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult RoutineCtrlExecuteSystemCommand::stopSystemCommand( std::vector<uint8_t>& f_params )
{
   DIA_TR_SCOPE();

   if( nullptr == m_subProcess )
   {
      DIA_TR_ERR( "no subprocess" );

      return DIA_FAILED;
   }

   if( !f_params.empty() )
   {
      DIA_TR_ERR( "params not empty" );

      return DIA_FAILED;
   }

   m_subProcess->stop();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult RoutineCtrlExecuteSystemCommand::stop( std::vector<uint8_t>& f_params )
{
   DIA_TR_SCOPE();
   tDiaResult diaResult = DIA_FAILED;

   if( State::RUNNING != m_state )
   {
      DIA_TR_ERR( "routine not running" );
   }
   else if( !getConfig( ConfigBits::CFG_STOP_SUPPORTED ) )
   {
      DIA_TR_ERR( "stop not supported" );
   }
   else if( DIA_SUCCESS != stopSystemCommand( f_params ) )
   {
      DIA_TR_ERR( "stopSystemCommand FAILED" );
   }
   else
   {
      diaResult      = DIA_SUCCESS;
      mIsResultReady = false;
      setState( State::STOPPING );
   }

   return diaResult;
}

// ----------------------------------------------------------------------------------------------------------------- //
// we will alway be asked for result with this function, without information
// if request was "start" "requestResult" or "stop"
// usecases typ 2:
//    start:
//       we will be called with start() -> State::STARTING, request-type=REQUEST_TYPE_START
//       on MsgStateChanged(->RUNNING) we set mIsResultReady an notify manager
//       next call of request result should be for START
//       request-type=REQUEST_TYPE_REQUEST_RESULT
//    request result (if supported):
//       request-type must be REQUEST_TYPE_REQUEST_RESULT
//       if state==running send State::RUNNING with default payload
//       else if state==done: send COMPLETED (N)OK
//    stop (if supported):
//       mIsResultReady=false
//       stop subprocess
//       on MsgStateChanged(->STOPPED) we set mIsResultReady an notify manager
//       next call of request result should be for STOP
//       send COMPLETED (N)OK, no further bytes in answer
//
// usecases typ 1:
//    start:
//       we will be called with start() -> State::STATE_STARTING, request-type=REQUEST_TYPE_START
//       on MsgStateChanged(->DONE) we set mIsResultReady an notify manager
//       next call of request result should be for START
//       request-type=REQUEST_TYPE_REQUEST_RESULT
//       send COMPLETED (N)OK, no further bytes in answer
//    request result:
//       not supported
//    stop (if supported):
//       not supported
tDiaResult RoutineCtrlExecuteSystemCommand::requestResult( std::vector<uint8_t>& f_results )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "myState=%u mIsResultReady=%u",
               static_cast<uint32_t>( m_state ),
               mIsResultReady );

   f_results.clear();
   tDiaResult diaResult { DIA_FAILED };

   if( !mIsResultReady )
   {
      return diaResult;
   }
   switch( m_state )
   {
      case State::STARTED:
      {
         if( RoutineType::LONG_TERM == getType() )
         {
            f_results.push_back( mapStatus2UDSResult( RoutineStatus::IN_PROGRESS ) );
            diaResult = DIA_SUCCESS;
            setState( State::RUNNING );
         }
         break;
      }

      case State::DONE:
      {
         f_results.push_back( mapStatus2UDSResult( getStatus() ) );
         ukernel::utils::appendContainer( f_results, mResults );
         diaResult = DIA_SUCCESS;
         break;
      }

      case State::RUNNING:
      {
         if( ( nullptr == m_subProcess ) || !getConfig( ConfigBits::CFG_REQUEST_RESULT_SUPPORTED ) )
         {
            break;
         }
         f_results.push_back( mapStatus2UDSResult( getStatus() ) );
         std::vector<uint8_t> data;
         getDefaultResult( data );
         ukernel::utils::appendContainer( f_results, data );
         diaResult = DIA_SUCCESS;
         break;
      }

      case State::STOPPED_PRE:
      {
         if( !getConfig( ConfigBits::CFG_STOP_SUPPORTED ) )
         {
            break;
         }
         f_results.push_back( 4 ); // uds: stopped
         ukernel::utils::appendContainer( f_results, mResults );
         diaResult = DIA_SUCCESS;
         setState( State::STOPPED );
         break;
      }

      case State::STOPPED:
      {
         if( !getConfig( ConfigBits::CFG_STOP_SUPPORTED ) )
         {
            break;
         }
         f_results.push_back( 4 ); // uds: stopped
         ukernel::utils::appendContainer( f_results, mResults );
         diaResult = DIA_SUCCESS;
         break;
      }

      case State::NOTRUN:
      {
         if( RoutineType::LONG_TERM == getType() )
         {
            break;
         }
         f_results.push_back( 0xFF ); // uds: not run
         std::vector<uint8_t> data;
         getDefaultResult( data );
         ukernel::utils::appendContainer( f_results, data );
         diaResult = DIA_SUCCESS;
         break;
      }

      default:
      {
         DIA_TR_ERR( "requestResult in wrong m_state:%u", static_cast<uint32_t>( m_state ) );
         break;
      }
   }

   return diaResult;
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace routines

} // namespace dia
