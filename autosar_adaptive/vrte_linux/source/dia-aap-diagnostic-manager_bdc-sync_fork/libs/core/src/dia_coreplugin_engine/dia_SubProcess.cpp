/*!
 * \file
 *
 * \brief      Subprocess running in Active Object and providing asyn updates
 *
 * \details    Class to execute system commands
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_SubProcess.h>
#include "dia_SelfMsg.h"

// 3rd library headers

// C++ standard library headers
#include <unistd.h>
#include <spawn.h>
#include <sys/wait.h>
#include <errno.h>


extern "C" {
   extern char** environ;
}
namespace dia {

namespace engine {

std::atomic<uint32_t> SubProcess::m_createCount { 0U };

SubProcess::SubProcess( IListener*                      f_listener,
                        std::string const&              f_cmd,
                        std::vector<std::string> const& f_args,
                        bool                            f_captureStdOut,
                        bool                            f_captureStdErr )
   : ukernel::ActiveObject( std::string( "SubProcess[" + std::to_string( ++m_createCount ) ) + "]:" + f_cmd ),
     ukernel::RefCountableImpl(),
     m_listener( f_listener ),
     m_cmd( f_cmd ),
     m_args( f_args ),
     m_captureStdOut( f_captureStdOut ),
     m_captureStdErr( f_captureStdErr )
{
   DIA_TR_INF( "SubProcess: f_cmd=%s, args:", f_cmd.c_str() );

   for( auto arg : f_args )
   {
      DIA_TR_INF( "    arg=%s", arg.c_str() );
   }
}

// ------------------------------------------------------------------------------------------------

SubProcess::~SubProcess()
{
   DIA_TR_SCOPE();
   doKill();
}

// ------------------------------------------------------------------------------------------------

void SubProcess::doKill()
{
   if( 0 != m_pid )
   {
      ::kill( -m_pid, SIGKILL );
   }
}

// ------------------------------------------------------------------------------------------------

void SubProcess::kill()
{
   DIA_TR_SCOPE();

   if( m_state == State::RUNNING )
   {
      m_state = State::KILLED;
      doKill();
      // process is killed, now wait for our thread to terminate.
      join();
   }
}

// ------------------------------------------------------------------------------------------------

void SubProcess::stop()
{
   DIA_TR_SCOPE();

   if( State::RUNNING == m_state )
   {
      setState( State::STOPPING );
      DIA_TR_INF( "stop: SIGTERM to %i", m_pid );
      doKill();
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult SubProcess::start()
{
   DIA_TR_SCOPE();

   return startThread();
}

// ------------------------------------------------------------------------------------------------

void SubProcess::setState( State f_newState )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "%u->%u", static_cast<uint32_t>( m_state ), static_cast<uint32_t>( f_newState ) );
   m_state = f_newState;
}

// ------------------------------------------------------------------------------------------------

void SubProcess::notifySelf()
{
   DIA_TR_SCOPE();
   createAndPostSelfMsg( this, MsgStateChanged( m_state ) );
}

// ------------------------------------------------------------------------------------------------

tDiaResult SubProcess::onMsg( MsgStateChanged f_msg )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "m_state=%u f_msg.m_newState=%u", static_cast<uint32_t>( m_state ), static_cast<uint32_t>( f_msg.m_newState ) );

   if( ( State::DONE == m_state ) || ( State::STOPPED == m_state ) )
   {
      DIA_TR_INF( "joining ..." );
      join();
      DIA_TR_INF( "... joined!" );
   }

   DIA_TR_INF( "m_listener=%p", m_listener );

   if( nullptr != m_listener )
   {
      DIA_TR_INF( "calling onSubProcessState(%u) m_listener=%p", static_cast<uint32_t>( f_msg.m_newState ), m_listener );
      m_listener->onSubProcessState( f_msg.m_newState );
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

int SubProcess::spawnChild()
{
   DIA_TR_SCOPE();

   enum class SpawnError
   {
      noError,
      errCreatePipe,
      errFileActionsInit,
      errAttrsInit,
      errFileActionsAddClose,
      errFileActionsAddDup2StdOut,
      errFileActionsAddDup2StdErr,
      errAttrsSetFlagSetPGroup,
      errAttrsSetPGroup,
      errPosixSpawn,
      errChildPid,
      errChildFd
   };

   // create pipe to read from child
   int        pipeFds[2];
   SpawnError spawnError = { ( -1 == ::pipe( pipeFds ) ) ? SpawnError::errCreatePipe : SpawnError::noError };

   posix_spawn_file_actions_t actions {};
   bool                       actionsValid { false };

   if( SpawnError::noError == spawnError )
   {
      // create a list of file actions to be carried out on spawned process
      spawnError = ( 0 != posix_spawn_file_actions_init( &actions ) ) ?  SpawnError::errFileActionsInit : SpawnError::noError;
   }

   posix_spawnattr_t attrs {};
   bool              attrsValid { false };

   if( SpawnError::noError == spawnError )
   {
      actionsValid = true;
      spawnError   = ( 0 != posix_spawnattr_init( &attrs ) ) ? SpawnError::errAttrsInit : SpawnError::noError;
   }

   if( SpawnError::noError == spawnError )
   {
      attrsValid = true;
      // tell spawned process to close unused read end of pipe
      // without this - spawned process would not receive EOF
      // when read end of the pipe is closed below,
      spawnError = ( posix_spawn_file_actions_addclose( &actions, pipeFds[0] ) != 0 ) ? SpawnError::errFileActionsAddClose : SpawnError::noError;
   }

   if( m_captureStdOut && ( SpawnError::noError == spawnError ) )
   {
      // tell spawned process to replace file descriptor 1 (stdout)
      // with write end of the pipe
      spawnError = ( posix_spawn_file_actions_adddup2( &actions, pipeFds[1], STDOUT_FILENO ) != 0 ) ? SpawnError::errFileActionsAddDup2StdOut : SpawnError::noError;
   }

   if( m_captureStdErr && ( SpawnError::noError == spawnError ) )
   {
      spawnError = ( posix_spawn_file_actions_adddup2( &actions, pipeFds[1], STDERR_FILENO ) != 0 ) ? SpawnError::errFileActionsAddDup2StdErr : SpawnError::noError;
   }

   if( SpawnError::noError == spawnError )
   {
      spawnError = ( 0 != posix_spawnattr_setflags( &attrs, POSIX_SPAWN_SETPGROUP ) ) ? SpawnError::errAttrsSetFlagSetPGroup : SpawnError::noError;
   }

   if( SpawnError::noError == spawnError )
   {
      spawnError = ( 0 != posix_spawnattr_setpgroup( &attrs, 0 ) ) ? SpawnError::errAttrsSetPGroup : SpawnError::noError;
   }

   if( SpawnError::noError == spawnError )
   {
      std::vector<const char*> cargv;
      cargv.push_back( m_cmd.c_str() );

      for( auto& arg : m_args )
      {
         cargv.push_back( arg.c_str() );
      }

      // last element in cargv  must be nullptr to indicate end of list to execv
      cargv.push_back( nullptr );
      DIA_TR_INF( "call posix_spawn" );
      spawnError = ( posix_spawn( &m_pid,
                                  m_cmd.c_str(),
                                  &actions,
                                  &attrs, const_cast<char**>( cargv.data() ),
                                  environ ) != 0 ) ? SpawnError::errPosixSpawn : SpawnError::noError;
   }

   if( SpawnError::noError == spawnError )
   {
      spawnError = ( m_pid < 0 ) ? SpawnError::errChildPid : SpawnError::noError;
      DIA_TR_INF( "start: child has pid %i", m_pid );
   }

   if( actionsValid )
   {
      posix_spawn_file_actions_destroy( &actions );
   }

   if( attrsValid )
   {
      posix_spawnattr_destroy( &attrs );
   }

   if( 0 <= pipeFds[1] )
   {
      // we will never write to the pipe, so we close its write-fd
      close( pipeFds[1] );
   }

   if( SpawnError::noError == spawnError )
   {
      spawnError = ( pipeFds[0] < 0 ) ? SpawnError::errChildFd : SpawnError::noError;
   }

   if( spawnError != SpawnError::noError )
   {
      DIA_TR_ERR( "spawnChild failed, error=%u", static_cast<uint32_t>( spawnError ) );

      return -1;
   }
   DIA_TR_INF( "spawnChild success" );

   return pipeFds[0];
}

// ------------------------------------------------------------------------------------------------

void SubProcess::vThreadEntrypointObject()
{
   // here worker is running in its own thread, we have to notify parent via event
   // about results and errors
   // thread is used to avoid handling with signal SIGCHLD.
   // instead we can simply do a blocking wait until the subprocess has ended
   DIA_TR_SCOPE();

   int childFd { spawnChild() };

   if( -1 == childFd )
   {
      DIA_TR_ERR( "spawnChild failed" );
      m_exitCode = 1;
      setState( State::RUNNING );
      notifySelf();
      setState( State::DONE );
      notifySelf();

      return;
   }

   // just read and wait until the child process is done
   int status { -1 };

   setState( State::RUNNING );
   notifySelf();
   char buf[m_readChunkSize];

   DIA_TR_INF( "reading pipe ..." );

   while( true )
   {
      ssize_t numBytes = ::read( childFd, buf, m_readChunkSize );
      DIA_TR_INF( "reading returned %zi", numBytes );

      if( -1 == numBytes )
      {
         if( errno == EINTR )
         {
            continue;
         }
         break;
      }
      else if( 0 == numBytes )
      {
         break;
      }

      for( size_t i = 0U; i < static_cast<size_t>( numBytes ); ++i )
      {
         m_output.push_back( static_cast<char>( buf[i] ) );
      }
   }
   DIA_TR_INF( "... done reading pipe" );
   DIA_TR_INF( "call wait-pid ..." );
   (void) ::waitpid( m_pid, &status, WUNTRACED | WCONTINUED );
   DIA_TR_INF( "... wait-pid returned m_state=%u waitpid-status=%i", static_cast<uint32_t>( m_state ), status );
   (void) ::close( childFd );

   if( State::RUNNING == m_state )
   {
      setState( State::DONE );
      notifySelf();
   }
   else if( State::STOPPING == m_state )
   {
      setState( State::STOPPED );
      notifySelf();
   }

   // this is the first request after exit, so data is valid
   m_exitCode = 1;
   int response { WIFEXITED( status ) };

   if( 0 != response )
   {
      // terminated normally
      m_exitCode = WEXITSTATUS( status );
      DIA_TR_INF( "subprocess terminated normally: m_exitCode=%d", m_exitCode );
   }
   else
   {
      DIA_TR_INF( "subprocess terminated abnormally: defaulting m_exitCode to 1" );
   }

   m_pid = 0;
}

// ------------------------------------------------------------------------------------------------

} // namespace engine

} // namespace dia
