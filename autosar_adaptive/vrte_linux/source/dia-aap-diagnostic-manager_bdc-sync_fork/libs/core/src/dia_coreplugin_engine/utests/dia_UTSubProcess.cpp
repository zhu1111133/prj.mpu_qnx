/*!
 * \file
 *
 * \brief      Unittest for Subprocess class of coreplugin_engine
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_core.h>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "dia_SubProcess.h"

#include <memory>

namespace dia {

namespace engine {

class MySubProcess
   : public SubProcess
{
public:
   MySubProcess( IListener*                      f_listener,
                 std::string const&              f_cmd,
                 std::vector<std::string> const& f_args,
                 bool                            f_captureStdOut = false,
                 bool                            f_captureStdErr = false )
      : SubProcess( f_listener,
                    f_cmd,
                    f_args,
                    f_captureStdOut,
                    f_captureStdErr )
   {
      DIA_TR_SCOPE();
   }

   void notifySelf() override
   {
      DIA_TR_SCOPE();

      // skip context-switch on call onMsg directly
      DIA_TR_INF( "%u", static_cast<uint32_t>( m_state ) );
      onMsg( MsgStateChanged( m_state ) );
   }

   void callNotifySelf()
   {
      SubProcess::notifySelf();
   }

   void doKill()
   {
      DIA_TR_SCOPE();

      SubProcess::doKill();
   }

   int spawnChild()
   {
      DIA_TR_SCOPE();

      return SubProcess::spawnChild();
   }
};

class UTSubProcess
   : public ::testing::Test,
     public SubProcess::IListener
{
protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
      m_TestObj.reset();
   }

   void onSubProcessState( SubProcess::State f_newState ) override
   {
      DIA_TR_INF( "onSubProcessState:%u", static_cast<uint32_t>( f_newState ) );
      m_notifiedStates.push_back( f_newState );
   }

   std::vector<SubProcess::State> m_notifiedStates;
   std::unique_ptr<MySubProcess>  m_TestObj { nullptr };
};


// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Full life-cycle of subprocess.
///
/// Expected result:
///    Subprocess started according to parameter, correct state-changes, correct results after termination.
TEST_F( UTSubProcess, fullCycle )
{
   std::vector<std::string> haveArgs { "1" };  // sleep(1), just to call something
   std::string              haveCmd { "/bin/sleep" };

   m_TestObj = std::make_unique<MySubProcess>( this,
                                               haveCmd,
                                               haveArgs,
                                               false,
                                               false
                                               );


   EXPECT_EQ( haveCmd, m_TestObj->getCommand() );
   std::vector<std::string> gotArgs = m_TestObj->getArgs();

   EXPECT_EQ( static_cast<size_t>( 1U ), gotArgs.size() );
   EXPECT_EQ( haveArgs[0], gotArgs[0] );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->start() );
   // Since we have different timings in the various test setups, in some setups we need a high waiting time, in others a small waiting time.
   // Because UTs should not take so long, we try if the waiting time had been sufficient. Otherwise we wait a bit longer unto a maximum time.
   uint16_t maxNbofCentiSecondsToWait { 1200U };

   do
   {
      usleep( 10000 );
      --maxNbofCentiSecondsToWait;
   } while( ( static_cast<size_t>( 2U ) != m_notifiedStates.size() ) && ( maxNbofCentiSecondsToWait > 0 ) );

   EXPECT_EQ( static_cast<size_t>( 2U ), m_notifiedStates.size() );
   EXPECT_EQ( SubProcess::State::RUNNING, m_notifiedStates[0] );
   EXPECT_EQ( SubProcess::State::DONE, m_notifiedStates[1] );
   EXPECT_EQ( 0, m_TestObj->getExitCode() );

   EXPECT_EQ( std::string( "" ), m_TestObj->getOutput() );
}

/// Description:
///    Full life-cycle of subprocess with callNotifySelf.
///
/// Expected result:
///    Subprocess started according to parameter, correct state-changes, correct results after termination.
TEST_F( UTSubProcess, fullCycleWithCallNotifySelf )
{
   std::vector<std::string> haveArgs { "0" };  // sleep(0), just to call something
   std::string              haveCmd { "/bin/sleep" };

   m_TestObj = std::make_unique<MySubProcess>( this,
                                               haveCmd,
                                               haveArgs,
                                               false,
                                               false
                                               );


   EXPECT_EQ( haveCmd, m_TestObj->getCommand() );
   std::vector<std::string> gotArgs = m_TestObj->getArgs();

   EXPECT_EQ( static_cast<size_t>( 1U ), gotArgs.size() );
   EXPECT_EQ( haveArgs[0], gotArgs[0] );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->start() );
   // Since we have different timings in the various test setups, in some setups we need a high waiting time, in others a small waiting time.
   // Because UTs should not take so long, we try if the waiting time had been sufficient. Otherwise we wait a bit longer unto a maximum time.
   uint16_t maxNbofCentiSecondsToWait { 500U };

   do
   {
      usleep( 10000 );
      --maxNbofCentiSecondsToWait;
   } while( ( static_cast<size_t>( 2U ) != m_notifiedStates.size() ) && ( maxNbofCentiSecondsToWait > 0 ) );

   m_TestObj->callNotifySelf();
   EXPECT_EQ( 2U, m_notifiedStates.size() );
   EXPECT_EQ( SubProcess::State::RUNNING, m_notifiedStates[0] );
   EXPECT_EQ( SubProcess::State::DONE, m_notifiedStates[1] );
   EXPECT_EQ( 0, m_TestObj->getExitCode() );

   EXPECT_EQ( std::string( "" ), m_TestObj->getOutput() );
}

/// Description:
///    invalid system-call.
///
/// Expected result:
///    Subprocess goes to done with exit-code 1.
TEST_F( UTSubProcess, fullCycleProcessStartFails )
{
   std::vector<std::string> haveArgs { "0" };  // sleep(0), just to call something
   std::string              haveCmd { "/bin/sleepX" };

   m_TestObj = std::make_unique<MySubProcess>( this,
                                               haveCmd,
                                               haveArgs,
                                               false,
                                               false
                                               );


   EXPECT_EQ( haveCmd, m_TestObj->getCommand() );
   std::vector<std::string> gotArgs = m_TestObj->getArgs();

   EXPECT_EQ( static_cast<size_t>( 1U ), gotArgs.size() );
   EXPECT_EQ( haveArgs[0], gotArgs[0] );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->start() );
   // Since we have different timings in the various test setups, in some setups we need a high waiting time, in others a small waiting time.
   // Because UTs should not take so long, we try if the waiting time had been sufficient. Otherwise we wait a bit longer unto a maximum time.
   uint16_t maxNbofCentiSecondsToWait { 500U };

   do
   {
      usleep( 10000 );
      --maxNbofCentiSecondsToWait;
   } while( ( static_cast<size_t>( 2U ) != m_notifiedStates.size() ) && ( maxNbofCentiSecondsToWait > 0 ) );

   m_TestObj->callNotifySelf();
   EXPECT_EQ( static_cast<size_t>( 2U ), m_notifiedStates.size() );
   EXPECT_EQ( SubProcess::State::RUNNING, m_notifiedStates[0] );
   EXPECT_EQ( SubProcess::State::DONE, m_notifiedStates[1] );
   EXPECT_EQ( 1, m_TestObj->getExitCode() );

   EXPECT_EQ( std::string( "" ), m_TestObj->getOutput() );
}

/// Description:
///    stop of subprocess.
///
/// Expected result:
///    Subprocess is stopped.
TEST_F( UTSubProcess, stop )
{
   std::vector<std::string> haveArgs { "10" };
   std::string              haveCmd { "/bin/sleep" };

   m_TestObj = std::make_unique<MySubProcess>( this,
                                               haveCmd,
                                               haveArgs,
                                               false,
                                               false
                                               );

   EXPECT_EQ( haveCmd, m_TestObj->getCommand() );
   std::vector<std::string> gotArgs = m_TestObj->getArgs();

   EXPECT_EQ( static_cast<size_t>( 1U ), gotArgs.size() );
   EXPECT_EQ( haveArgs[0], gotArgs[0] );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->start() );
   DIA_TR_INF( "Start returned" );
   // Since we have different timings in the various test setups, in some setups we need a high waiting time, in others a small waiting time.
   // Because UTs should not take so long, we try if the waiting time had been sufficient. Otherwise we wait a bit longer unto a maximum time.
   uint16_t maxNbofCentiSecondsToWait { 300U };

   do
   {
      usleep( 10000 );
      --maxNbofCentiSecondsToWait;
   } while( ( static_cast<size_t>( 1U ) != m_notifiedStates.size() ) && ( maxNbofCentiSecondsToWait > 0 ) );

   EXPECT_EQ( static_cast<size_t>( 1U ), m_notifiedStates.size() );
   EXPECT_EQ( SubProcess::State::RUNNING, m_notifiedStates[0] );
   m_TestObj->stop();

   maxNbofCentiSecondsToWait = 300U;

   do
   {
      usleep( 10000 );
      --maxNbofCentiSecondsToWait;
   } while( ( static_cast<size_t>( 2U ) != m_notifiedStates.size() ) && ( maxNbofCentiSecondsToWait > 0 ) );

   EXPECT_EQ( static_cast<size_t>( 2U ), m_notifiedStates.size() );
   EXPECT_EQ( SubProcess::State::RUNNING, m_notifiedStates[0] );
   EXPECT_EQ( SubProcess::State::STOPPED, m_notifiedStates[1] );

   // wait further (max. 1.5 seconds) because sometimes it can happen that there is not enough time between
   // notification and setting of m_exitCode
   maxNbofCentiSecondsToWait = 150U;

   while( ( 0 == m_TestObj->getExitCode() ) && ( maxNbofCentiSecondsToWait > 0 ) )
   {
      usleep( 10000 );
      --maxNbofCentiSecondsToWait;
   }
   EXPECT_EQ( 1, m_TestObj->getExitCode() );

   EXPECT_EQ( std::string( "" ), m_TestObj->getOutput() );
}

/// Description:
///    stop of non-started subprocess.
///
/// Expected result:
///    Nothing is done.
TEST_F( UTSubProcess, stopNonStartedThread )
{
   std::vector<std::string> haveArgs { "100000" };
   std::string              haveCmd { "/bin/usleep" };

   m_TestObj = std::make_unique<MySubProcess>( this,
                                               haveCmd,
                                               haveArgs,
                                               false,
                                               false
                                               );

   m_TestObj->stop();
   DIA_TR_INF( "Stop returned" );
   EXPECT_EQ( static_cast<size_t>( 0U ), m_notifiedStates.size() );
}

/// Description:
///    kill non-started subprocess.
///
/// Expected result:
///    Nothing is done.
TEST_F( UTSubProcess, killNonStartedThread )
{
   std::vector<std::string> haveArgs { "100000" };
   std::string              haveCmd { "/bin/usleep" };

   m_TestObj = std::make_unique<MySubProcess>( this,
                                               haveCmd,
                                               haveArgs,
                                               false,
                                               false
                                               );

   m_TestObj->kill();
   DIA_TR_INF( "Kill returned" );
   EXPECT_EQ( static_cast<size_t>( 0U ), m_notifiedStates.size() );
}

/// Description:
///    doKill non-started subprocess.
///
/// Expected result:
///    Nothing is done.
TEST_F( UTSubProcess, doKillNonStartedThread )
{
   std::vector<std::string> haveArgs { "100000" };
   std::string              haveCmd { "/bin/usleep" };

   m_TestObj = std::make_unique<MySubProcess>( this,
                                               haveCmd,
                                               haveArgs,
                                               false,
                                               false
                                               );

   m_TestObj->doKill();
   DIA_TR_INF( "doKill returned" );
   EXPECT_EQ( static_cast<size_t>( 0U ), m_notifiedStates.size() );
}

/// Description:
///    kill of subprocess.
///
/// Expected result:
///    Subprocess is killed.
TEST_F( UTSubProcess, kill )
{
   std::vector<std::string> haveArgs { "20" };
   std::string              haveCmd { "/bin/sleep" };

   m_TestObj = std::make_unique<MySubProcess>( this,
                                               haveCmd,
                                               haveArgs,
                                               false,
                                               false
                                               );

   EXPECT_EQ( haveCmd, m_TestObj->getCommand() );
   std::vector<std::string> gotArgs = m_TestObj->getArgs();

   EXPECT_EQ( static_cast<size_t>( 1U ), gotArgs.size() );
   EXPECT_EQ( haveArgs[0], gotArgs[0] );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->start() );
   usleep( 200000U );
   m_TestObj->kill();

   EXPECT_EQ( static_cast<size_t>( 1U ), m_notifiedStates.size() );
   EXPECT_EQ( SubProcess::State::RUNNING, m_notifiedStates[0] );
   EXPECT_EQ( 1, m_TestObj->getExitCode() );

   EXPECT_EQ( std::string( "" ), m_TestObj->getOutput() );
}

/// Description:
///    onMsg with nullptr listener.
///
/// Expected result:
///    SW does not crash.
TEST_F( UTSubProcess, fullCycleWithNullptrListener )
{
   std::vector<std::string> haveArgs { "0" };  // sleep(0), just to call something
   std::string              haveCmd { "/bin/sleep" };

   m_TestObj = std::make_unique<MySubProcess>( nullptr,
                                               haveCmd,
                                               haveArgs,
                                               false,
                                               false
                                               );

   EXPECT_EQ( haveCmd, m_TestObj->getCommand() );
   std::vector<std::string> gotArgs { m_TestObj->getArgs() };

   EXPECT_EQ( static_cast<size_t>( 1U ), gotArgs.size() );
   EXPECT_EQ( haveArgs[0], gotArgs[0] );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->start() );
   // Even after waiting for 2.0 seconds, there will be no notified states if the listener is a nullptr.
   usleep( 2000U * 1000U );

   EXPECT_EQ( static_cast<size_t>( 0U ), m_notifiedStates.size() );
   EXPECT_EQ( 0, m_TestObj->getExitCode() );

   EXPECT_EQ( std::string( "" ), m_TestObj->getOutput() );
}

///
/// Expected result:
///    SW does not crash.
///
/// Expected result:
///    SW does not crash.
#if !defined( __QNX__ )
/// Description:
///    captureOutput.
///
/// Expected result:
///    output is captured correctly.
TEST_F( UTSubProcess, captureOutput )
{
   std::vector<std::string> haveArgs { "hello" };
   std::string              haveCmd { "/bin/echo" };

   m_TestObj = std::make_unique<MySubProcess>( this,
                                               haveCmd,
                                               haveArgs,
                                               true,
                                               true
                                               );

   EXPECT_EQ( haveCmd, m_TestObj->getCommand() );
   std::vector<std::string> gotArgs = m_TestObj->getArgs();

   EXPECT_EQ( static_cast<size_t>( 1U ), gotArgs.size() );
   EXPECT_EQ( haveArgs[0], gotArgs[0] );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->start() );
   // Since we have different timings in the various test setups, in some setups we need a high waiting time, in others a small waiting time.
   // Because UTs should not take so long, we try if the waiting time had been sufficient. Otherwise we wait a bit longer unto a maximum time.
   uint16_t maxNbofCentiSecondsToWait { 300U };

   do
   {
      usleep( 10000 );
      --maxNbofCentiSecondsToWait;
   } while( ( static_cast<size_t>( 2U ) != m_notifiedStates.size() ) && ( maxNbofCentiSecondsToWait > 0 ) );

   EXPECT_EQ( static_cast<size_t>( 2U ), m_notifiedStates.size() );
   EXPECT_EQ( SubProcess::State::RUNNING, m_notifiedStates[0] );
   EXPECT_EQ( SubProcess::State::DONE, m_notifiedStates[1] );
   EXPECT_EQ( 0, m_TestObj->getExitCode() );

   EXPECT_EQ( std::string( "hello\n" ), m_TestObj->getOutput() );
}
#endif

} // namespace engine

} // namespace dia
