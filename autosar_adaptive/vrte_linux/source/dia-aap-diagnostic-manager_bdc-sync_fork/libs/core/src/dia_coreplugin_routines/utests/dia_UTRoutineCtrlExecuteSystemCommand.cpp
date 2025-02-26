/*!
 * \file
 *
 * \brief     UT for RoutineCtrlExecuteSystemCommand
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "dia_UTRoutineCtrlExecute.h"

#include <dia_RoutineCtrlExecuteSystemCommand.h>
#include <dia_routines.h>
#include <dia_MockSubProcess.h>
#include <dia_UTHelpers.h>
#include <string>
#include <vector>
using namespace ::testing;

namespace dia {

namespace routines {

class TestRoutineCtrlExecuteSystemCommand
   : public RoutineCtrlExecuteSystemCommand
{
public:
   TestRoutineCtrlExecuteSystemCommand( const std::string&              f_cmdName   = "/bin/echo",
                                        ConfigBits                      f_cfgMask   = ConfigBits::CFG_PARAMS_SUPPORTED,
                                        std::vector<std::string> const& f_fixedArgs =
                                        std::vector<std::string>( ) )
      : RoutineCtrlExecuteSystemCommand( "TestRoutineCtrlExecuteSystemCommand", m_udsID, f_cmdName, f_cfgMask, f_fixedArgs )
   {
      DIA_TR_SCOPE();
   }

   virtual ~TestRoutineCtrlExecuteSystemCommand()
   {
      // delete m_mockSubProcess;
      m_mockSubProcess = nullptr;
   }

   tDiaResult callSetup()
   {
      return setup();
   }

   tDiaResult callEvaluateStartParameters( std::vector<uint8_t> const& f_Params, std::vector<std::string>& f_Args )
   {
      return evaluateStartParameters( f_Params, f_Args );
   }

   // hooks for unit-testing
   void createSubProcess( std::string const& f_cmdName, std::vector<std::string> const& f_args, bool f_captureStdOut, bool f_captureStdErr ) override
   {
      if( m_failCreateSubProcess )
      {
         DIA_TR_INF( "m_failCreateSubProcess=true" );

         return;
      }
      m_createSubProcessWasCalled = true;
      m_captureStdOut             = f_captureStdOut;
      m_captureStdErr             = f_captureStdErr;

      if( m_cfgFailCreateSubProcess )
      {
         delete m_subProcess;
         m_subProcess = nullptr;
      }
      else
      {
         m_mockSubProcess = new engine::MockSubProcess( f_cmdName, f_args );
         m_subProcess     = m_mockSubProcess;
      }
   }

   void createAndDeleteSubProcess()
   {
      RoutineCtrlExecuteSystemCommand::createSubProcess( "/bin/echo",
                                                         std::vector<std::string>{ "hi" },
                                                         true,
                                                         true );
      delete m_subProcess;
      m_subProcess = nullptr;
   }

   void deleteSubProcess() override
   {
      m_deleteSubProcessWasCalled = true;
      delete m_subProcess;
      m_subProcess = nullptr;
   }

   tDiaResult tearDown() override
   {
      delete m_subProcess;
      m_subProcess = nullptr;

      return RoutineCtrlExecuteSystemCommand::tearDown();
   }

   void notifyManager() override
   {
      m_notifyManagerWasCalled = true;
   }

   void callSetState( State f_state )
   {
      m_state = f_state;
   }

   void callOnSubProcessRunning()
   {
      onSubProcessRunning();
   }

   void callStringTail( std::string& f_str, size_t f_maxLen )
   {
      stringTail( f_str, f_maxLen );
   }

   void callOnSubProcessStopped()
   {
      onSubProcessStopped();
   }

   RoutineStatus callEvaluateCommandResponse( std::vector<uint8_t>& results )
   {
      return evaluateCommandResponse( results );
   }

   std::vector<uint8_t>& accessMResults()
   {
      return mResults;
   }

   uint16_t const          m_udsID { 0x1234 };
   engine::MockSubProcess* m_mockSubProcess { nullptr };
   bool                    m_cfgFailCreateSubProcess { false };
   bool                    m_notifyManagerWasCalled { false };
   bool                    m_createSubProcessWasCalled { false };
   bool                    m_deleteSubProcessWasCalled { false };
   bool                    m_captureStdOut { false };
   bool                    m_captureStdErr { false };
   bool                    m_failCreateSubProcess { false };
};

class UTRoutineCtrlExecuteSystemCommand
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      DIA_TR_SCOPE();
   }

   void TearDown() override
   {
      DIA_TR_SCOPE();

      if( nullptr != m_TestObj )
      {
         m_TestObj->tearDown();
      }

      m_TestObj.reset();
   }

   void addStrToUds( std::vector<uint8_t>& u8Params, std::string const& strArg )
   {
      for( auto chr : strArg )
      {
         u8Params.push_back( static_cast<uint8_t>( chr ) );
      }
   }

protected:
   std::unique_ptr<TestRoutineCtrlExecuteSystemCommand> m_TestObj { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    coverage increased
TEST_F( UTRoutineCtrlExecuteSystemCommand, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   std::vector<std::string> fixedArgs { "hello" };

   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>();
   ASSERT_NE( nullptr, m_TestObj );

   m_TestObj->createAndDeleteSubProcess();
   m_TestObj->vOnServiceTimeout();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    legacyConstructor
///
/// Expected result:
///    object is constructed correctly according to parameters
TEST_F( UTRoutineCtrlExecuteSystemCommand, legacyConstructor )
{
   RoutineCtrlExecuteSystemCommand routineShort( "short",
                                                 13,
                                                 "/bin/echo",
                                                 routines::RoutineType::SHORT_TERM );

   EXPECT_EQ( routines::RoutineType::SHORT_TERM, routineShort.getType() );

   RoutineCtrlExecuteSystemCommand routineLong( "long",
                                                13,
                                                "/bin/echo",
                                                routines::RoutineType::LONG_TERM );

   EXPECT_EQ( routines::RoutineType::LONG_TERM, routineLong.getType() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Short-term routine
///
/// Expected result:
///    complete short-term routine is executed correctly
TEST_F( UTRoutineCtrlExecuteSystemCommand, Type1_OK )
{
   std::vector<std::string> fixedArgs { "hello" };

   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>( "/bin/echo",
                                                                      ConfigBits::CFG_PARAMS_SUPPORTED,
                                                                      fixedArgs );

   std::vector<uint8_t> udsArgs;

   addStrToUds( udsArgs, "world 2" );
   // unexpected state of subprocess will be ignored
   m_TestObj->onSubProcessState( engine::SubProcess::State::RUNNING );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::NOTRUN, m_TestObj->getState() );


   EXPECT_EQ( DIA_SUCCESS, m_TestObj->start( udsArgs ) );

   EXPECT_TRUE( m_TestObj->m_createSubProcessWasCalled );
   EXPECT_EQ( std::string( "/bin/echo" ), m_TestObj->m_mockSubProcess->getCommand() );
   EXPECT_EQ( 3u, m_TestObj->m_mockSubProcess->getArgs().size() );
   EXPECT_EQ( std::string( "hello" ), m_TestObj->m_mockSubProcess->getArgs()[0] );
   EXPECT_EQ( std::string( "world" ), m_TestObj->m_mockSubProcess->getArgs()[1] );
   EXPECT_EQ( std::string( "2" ), m_TestObj->m_mockSubProcess->getArgs()[2] );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::STARTING, m_TestObj->getState() );
   EXPECT_FALSE( m_TestObj->m_captureStdOut );
   EXPECT_FALSE( m_TestObj->m_captureStdErr );
   EXPECT_FALSE( m_TestObj->getConfig( ConfigBits::CFG_REQUEST_RESULT_SUPPORTED ) );
   EXPECT_FALSE( m_TestObj->getConfig( ConfigBits::CFG_STOP_SUPPORTED ) );

   for( auto a : m_TestObj->m_mockSubProcess->getArgs() )
   {
      DIA_TR_INF( "ut: have arg:'%s'", a.c_str() );
   }

   // unexpected state of subprocess will be ignored
   m_TestObj->onSubProcessState( engine::SubProcess::State::DONE );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::STARTING, m_TestObj->getState() );
   m_TestObj->onSubProcessState( engine::SubProcess::State::INITIAL );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::STARTING, m_TestObj->getState() );

   m_TestObj->m_notifyManagerWasCalled = false;
   m_TestObj->onSubProcessState( engine::SubProcess::State::RUNNING );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::RUNNING, m_TestObj->getState() );
   EXPECT_FALSE( m_TestObj->m_notifyManagerWasCalled );
   EXPECT_FALSE( m_TestObj->isResultReady() );

   // check that request result is ignored
   std::vector<uint8_t> gotUdsData;

   EXPECT_EQ( DIA_FAILED, m_TestObj->requestResult( gotUdsData ) );

   m_TestObj->m_notifyManagerWasCalled = false;
   EXPECT_CALL( *( m_TestObj->m_mockSubProcess ), getExitCode() )
   .Times( 1 )
   .WillOnce( Return( 0 ) );

   m_TestObj->onSubProcessState( engine::SubProcess::State::DONE );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::DONE, m_TestObj->getState() );
   EXPECT_TRUE( m_TestObj->m_notifyManagerWasCalled );
   EXPECT_TRUE( m_TestObj->isResultReady() );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->requestResult( gotUdsData ) );

   std::vector<uint8_t> wantUdsData;

   wantUdsData.push_back( UDS_COMPLETED_AND_OK );
   wantUdsData.push_back( 0U ); // exit code

   EXPECT_TRUE( ukernel::ut::checkVectors( wantUdsData, gotUdsData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Long-term routine
///
/// Expected result:
///    complete long-term routine is executed correctly
TEST_F( UTRoutineCtrlExecuteSystemCommand, Type2_OK )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>( "/bin/echo",
                                                                      ConfigBits::CFG_PARAMS_SUPPORTED
                                                                      | ConfigBits::CFG_REQUEST_RESULT_SUPPORTED
                                                                      | ConfigBits::CFG_STOP_SUPPORTED
                                                                      | ConfigBits::CFG_CAPTURE_STDOUT
                                                                      | ConfigBits::CFG_CAPTURE_STDERR );

   std::vector<uint8_t> udsArgs;

   addStrToUds( udsArgs, "hello" );
   udsArgs.push_back( 0U );
   addStrToUds( udsArgs, "2" );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->start( udsArgs ) );

   EXPECT_TRUE( m_TestObj->m_createSubProcessWasCalled );
   EXPECT_EQ( std::string( "/bin/echo" ), m_TestObj->m_mockSubProcess->getCommand() );
   EXPECT_EQ( std::string( "hello" ), m_TestObj->m_mockSubProcess->getArgs()[0] );
   EXPECT_EQ( std::string( "2" ), m_TestObj->m_mockSubProcess->getArgs()[1] );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::STARTING, m_TestObj->getState() );
   EXPECT_TRUE( m_TestObj->m_captureStdOut );
   EXPECT_TRUE( m_TestObj->m_captureStdErr );
   EXPECT_TRUE( m_TestObj->getConfig( ConfigBits::CFG_REQUEST_RESULT_SUPPORTED ) );
   EXPECT_TRUE( m_TestObj->getConfig( ConfigBits::CFG_STOP_SUPPORTED ) );
   m_TestObj->m_notifyManagerWasCalled = false;
   m_TestObj->onSubProcessState( engine::SubProcess::State::RUNNING );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::STARTED, m_TestObj->getState() );
   EXPECT_TRUE( m_TestObj->m_notifyManagerWasCalled );

   EXPECT_TRUE( m_TestObj->isResultReady() );

   std::vector<uint8_t> gotUdsData;

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->requestResult( gotUdsData ) );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::RUNNING, m_TestObj->getState() );

   std::vector<uint8_t> wantUdsData;

   wantUdsData.push_back( UDS_IN_PROGRESS );
   EXPECT_TRUE( ukernel::ut::checkVectors( wantUdsData, gotUdsData ) );

   // request result again, now in state running
   gotUdsData.clear();
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->requestResult( gotUdsData ) );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::RUNNING, m_TestObj->getState() );

   wantUdsData.clear();
   wantUdsData.push_back( UDS_IN_PROGRESS );
   wantUdsData.push_back( 0U );
   EXPECT_TRUE( ukernel::ut::checkVectors( wantUdsData, gotUdsData ) );


   m_TestObj->m_notifyManagerWasCalled = false;
   EXPECT_CALL( *( m_TestObj->m_mockSubProcess ), getExitCode() )
   .Times( 1 )
   .WillOnce( Return( 0 ) );

   m_TestObj->m_mockSubProcess->mock_setOutput( "mocked_output" );
   m_TestObj->onSubProcessState( engine::SubProcess::State::DONE );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::DONE, m_TestObj->getState() );
   EXPECT_FALSE( m_TestObj->m_notifyManagerWasCalled );
   EXPECT_TRUE( m_TestObj->isResultReady() );

   gotUdsData.clear();
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->requestResult( gotUdsData ) );

   wantUdsData.clear();
   wantUdsData.push_back( UDS_COMPLETED_AND_OK );
   wantUdsData.push_back( 0U ); // exit code
   addStrToUds( wantUdsData, "mocked_output" );

   EXPECT_TRUE( ukernel::ut::checkVectors( wantUdsData, gotUdsData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Long-term routine
///
/// Expected result:
///    complete long-term routine is executed correctly
TEST_F( UTRoutineCtrlExecuteSystemCommand, Type2_OK_Stopped )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>( "/bin/echo",
                                                                      ConfigBits::CFG_PARAMS_SUPPORTED
                                                                      | ConfigBits::CFG_STOP_SUPPORTED
                                                                      | ConfigBits::CFG_CAPTURE_STDOUT
                                                                      | ConfigBits::CFG_CAPTURE_STDERR );

   std::vector<uint8_t> udsArgs;

   addStrToUds( udsArgs, "hello" );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->start( udsArgs ) );

   EXPECT_TRUE( m_TestObj->m_createSubProcessWasCalled );
   EXPECT_EQ( std::string( "/bin/echo" ), m_TestObj->m_mockSubProcess->getCommand() );
   EXPECT_EQ( std::string( "hello" ), m_TestObj->m_mockSubProcess->getArgs()[0] );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::STARTING, m_TestObj->getState() );
   EXPECT_FALSE( m_TestObj->getConfig( ConfigBits::CFG_REQUEST_RESULT_SUPPORTED ) );
   EXPECT_TRUE( m_TestObj->getConfig( ConfigBits::CFG_STOP_SUPPORTED ) );
   m_TestObj->m_notifyManagerWasCalled = false;
   m_TestObj->onSubProcessState( engine::SubProcess::State::RUNNING );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::STARTED, m_TestObj->getState() );
   EXPECT_TRUE( m_TestObj->m_notifyManagerWasCalled );

   EXPECT_TRUE( m_TestObj->isResultReady() );

   std::vector<uint8_t> gotUdsData;

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->requestResult( gotUdsData ) );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::RUNNING, m_TestObj->getState() );

   std::vector<uint8_t> wantUdsData;

   wantUdsData.push_back( UDS_IN_PROGRESS );
   EXPECT_TRUE( ukernel::ut::checkVectors( wantUdsData, gotUdsData ) );

   std::vector<uint8_t> stopParams;

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->stop( stopParams ) );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::STOPPING, m_TestObj->getState() );

   m_TestObj->m_notifyManagerWasCalled = false;
   EXPECT_CALL( *( m_TestObj->m_mockSubProcess ), getExitCode() )
   .Times( 1 )
   .WillOnce( Return( 0 ) );

   m_TestObj->m_mockSubProcess->mock_setOutput( "mocked_output" );
   m_TestObj->onSubProcessState( engine::SubProcess::State::STOPPED );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::STOPPED_PRE, m_TestObj->getState() );
   EXPECT_TRUE( m_TestObj->m_notifyManagerWasCalled );
   EXPECT_TRUE( m_TestObj->isResultReady() );

   gotUdsData.clear();
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->requestResult( gotUdsData ) );

   wantUdsData.clear();
   wantUdsData.push_back( 4U ); // stopped
   wantUdsData.push_back( 0U ); // exit code
   addStrToUds( wantUdsData, "mocked_output" );

   EXPECT_TRUE( ukernel::ut::checkVectors( wantUdsData, gotUdsData ) );
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::STOPPED, m_TestObj->getState() );

   // request result second time, should still be stopped.
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->requestResult( gotUdsData ) );

   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::STOPPED, m_TestObj->getState() );
   EXPECT_TRUE( ukernel::ut::checkVectors( wantUdsData, gotUdsData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    evaluateCommandResponse_Running
///
/// Expected result:
///    return COMPLETED_AND_OK
TEST_F( UTRoutineCtrlExecuteSystemCommand, evaluateCommandResponse_Running )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>();

   std::vector<uint8_t> results;

   m_TestObj->callSetState( RoutineCtrlExecuteSystemCommand::State::RUNNING );
   EXPECT_EQ( RoutineStatus::COMPLETED_AND_OK, m_TestObj->callEvaluateCommandResponse( results ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    evaluateCommandResponse_skipExitCode
///
/// Expected result:
///    return OK, exit-code missing in results
TEST_F( UTRoutineCtrlExecuteSystemCommand, evaluateCommandResponse_skipExitCode )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>( "/bin/true",
                                                                      ConfigBits::CFG_HIDE_EXIT_CODE );
   ASSERT_NE( nullptr, m_TestObj );

   std::vector<std::string> args;

   m_TestObj->createSubProcess( "/bin/echo", args, false, false );
   std::vector<uint8_t> gotUdsData;

   m_TestObj->callSetState( RoutineCtrlExecuteSystemCommand::State::DONE );

   EXPECT_CALL( *( m_TestObj->m_mockSubProcess ), getExitCode() )
   .Times( 1 )
   .WillOnce( Return( 0 ) );

   EXPECT_EQ( RoutineStatus::COMPLETED_AND_OK, m_TestObj->callEvaluateCommandResponse( gotUdsData ) );

   std::vector<uint8_t> wantUdsData;

   EXPECT_TRUE( ukernel::ut::checkVectors( wantUdsData, gotUdsData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    evaluateCommandResponse_cfgExitCodeToNok
///
/// Expected result:
///    return NOK
TEST_F( UTRoutineCtrlExecuteSystemCommand, evaluateCommandResponse_cfgExitCodeToNok )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>( "/bin/false",
                                                                      ConfigBits::CFG_EXIT_CODE_TO_STATUS_NOK );
   ASSERT_NE( nullptr, m_TestObj );

   std::vector<std::string> args;

   m_TestObj->createSubProcess( "/bin/echo", args, false, false );
   std::vector<uint8_t> gotUdsData;

   m_TestObj->callSetState( RoutineCtrlExecuteSystemCommand::State::DONE );
   int exitCode { 3 };

   EXPECT_CALL( *( m_TestObj->m_mockSubProcess ), getExitCode() )
   .Times( 1 )
   .WillOnce( Return( exitCode ) );

   EXPECT_EQ( RoutineStatus::COMPLETED_AND_NOK, m_TestObj->callEvaluateCommandResponse( gotUdsData ) );

   std::vector<uint8_t> wantUdsData;

   wantUdsData.push_back( static_cast<uint8_t>( exitCode ) );
   EXPECT_TRUE( ukernel::ut::checkVectors( wantUdsData, gotUdsData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    evaluateStartParameters_paramsNotSupported
///
/// Expected result:
///    return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT
TEST_F( UTRoutineCtrlExecuteSystemCommand, evaluateStartParameters_paramsNotSupported )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>( "/bin/echo",
                                                                      ConfigBits::CFG_DEFAULT );
   ASSERT_NE( nullptr, m_TestObj );

   std::vector<uint8_t>     params { 4U, 3U, 2U, 1U, 0U };
   std::vector<std::string> args;

   m_TestObj->callSetState( RoutineCtrlExecuteSystemCommand::State::RUNNING );
   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_TestObj->callEvaluateStartParameters( params, args ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    start_err_subProcess_is_nullptr
///
/// Expected result:
///    return DIA_FAILED
TEST_F( UTRoutineCtrlExecuteSystemCommand, start_err_subProcess_exists )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>();
   ASSERT_NE( nullptr, m_TestObj );

   std::vector<std::string> args;

   m_TestObj->createSubProcess( "/bin/echo", args, true, true );

   std::vector<uint8_t> params;

   EXPECT_EQ( DIA_FAILED, m_TestObj->start( params ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    start_err_createSubProcess
///
/// Expected result:
///    return DIA_FAILED
TEST_F( UTRoutineCtrlExecuteSystemCommand, start_err_createSubProcess )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>();
   ASSERT_NE( nullptr, m_TestObj );

   m_TestObj->m_failCreateSubProcess = true;

   std::vector<uint8_t> params;

   EXPECT_EQ( DIA_FAILED, m_TestObj->start( params ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    stringTail
///
/// Expected result:
///    string is trimmed to len by removing from front
TEST_F( UTRoutineCtrlExecuteSystemCommand, onSubProcessRunning_stringTail )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>();
   ASSERT_NE( nullptr, m_TestObj );

   std::string ioVal   = "Hello World";
   std::string wantVal = "World";

   m_TestObj->callStringTail( ioVal, wantVal.size() );
   EXPECT_EQ( wantVal, ioVal );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    OnSubProcessStopped_err_wrongState
///
/// Expected result:
///    trigger is ignored
TEST_F( UTRoutineCtrlExecuteSystemCommand, onSubProcessStopped )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>();
   ASSERT_NE( nullptr, m_TestObj );

   std::vector<uint8_t> wantVal { 0U, 8U, 15U };

   m_TestObj->accessMResults() = wantVal;
   m_TestObj->setStatus( RoutineStatus::IN_PROGRESS );
   m_TestObj->callSetState( RoutineCtrlExecuteSystemCommand::State::RUNNING );
   m_TestObj->callOnSubProcessStopped();
   EXPECT_EQ( RoutineCtrlExecuteSystemCommand::State::RUNNING, m_TestObj->getState() );

   EXPECT_EQ( m_TestObj->accessMResults(), wantVal );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    requestResult_err_resultNotReady
///
/// Expected result:
///    trigger is ignored
TEST_F( UTRoutineCtrlExecuteSystemCommand, requestResult_err_resultNotReady )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>();
   ASSERT_NE( nullptr, m_TestObj );

   std::vector<uint8_t> wantUdsData {};
   std::vector<uint8_t> gotUdsData { 1U, 2U, 3U };

   m_TestObj->accessMResults() = gotUdsData;
   m_TestObj->setResultReady( false );
   m_TestObj->callSetState( RoutineCtrlExecuteSystemCommand::State::DONE );
   EXPECT_EQ( DIA_FAILED, m_TestObj->requestResult( gotUdsData ) );
   EXPECT_TRUE( ukernel::ut::checkVectors( wantUdsData, gotUdsData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    requestResult_err_wrongState
///
/// Expected result:
///    trigger is ignored
TEST_F( UTRoutineCtrlExecuteSystemCommand, requestResult_err_wrongState )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>();
   ASSERT_NE( nullptr, m_TestObj );

   std::vector<uint8_t> wantUdsData {};
   std::vector<uint8_t> gotUdsData { 1U, 2U, 3U };

   m_TestObj->accessMResults() = gotUdsData;
   m_TestObj->setResultReady( true );
   m_TestObj->callSetState( RoutineCtrlExecuteSystemCommand::State::STARTING );
   EXPECT_EQ( DIA_FAILED, m_TestObj->requestResult( gotUdsData ) );
   EXPECT_TRUE( ukernel::ut::checkVectors( wantUdsData, gotUdsData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    stop_err_notRunning
///
/// Expected result:
///    trigger is ignored
TEST_F( UTRoutineCtrlExecuteSystemCommand, stop_err_notRunning )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>( "/bin/echo",
                                                                      ConfigBits::CFG_STOP_SUPPORTED );
   ASSERT_NE( nullptr, m_TestObj );

   m_TestObj->createSubProcess( "/bin/echo", std::vector<std::string>{}, true, true );
   std::vector<uint8_t> udsData {};

   m_TestObj->setResultReady( true );
   m_TestObj->callSetState( RoutineCtrlExecuteSystemCommand::State::STARTING );
   EXPECT_EQ( DIA_FAILED, m_TestObj->stop( udsData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    stop_err_paramsnotempty
///
/// Expected result:
///    trigger is ignored
TEST_F( UTRoutineCtrlExecuteSystemCommand, stop_err_paramsnotempty )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>( "/bin/echo",
                                                                      ConfigBits::CFG_STOP_SUPPORTED );
   ASSERT_NE( nullptr, m_TestObj );

   m_TestObj->createSubProcess( "/bin/echo", std::vector<std::string>{}, true, true );
   std::vector<uint8_t> udsData { 1U };

   m_TestObj->setResultReady( true );
   m_TestObj->callSetState( RoutineCtrlExecuteSystemCommand::State::RUNNING );
   EXPECT_EQ( DIA_FAILED, m_TestObj->stop( udsData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    stop_err_notSupported
///
/// Expected result:
///    trigger is ignored
TEST_F( UTRoutineCtrlExecuteSystemCommand, stop_err_notSupported )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>();
   ASSERT_NE( nullptr, m_TestObj );

   m_TestObj->createSubProcess( "/bin/echo", std::vector<std::string>{}, true, true );
   std::vector<uint8_t> udsData {};

   m_TestObj->setResultReady( true );
   m_TestObj->callSetState( RoutineCtrlExecuteSystemCommand::State::RUNNING );
   EXPECT_EQ( DIA_FAILED, m_TestObj->stop( udsData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    stop_err_noSubProcess
///
/// Expected result:
///    trigger is ignored
TEST_F( UTRoutineCtrlExecuteSystemCommand, stop_err_noSubProcess )
{
   m_TestObj = std::make_unique<TestRoutineCtrlExecuteSystemCommand>();
   ASSERT_NE( nullptr, m_TestObj );

   std::vector<uint8_t> udsData {};

   m_TestObj->setResultReady( true );
   m_TestObj->callSetState( RoutineCtrlExecuteSystemCommand::State::RUNNING );
   EXPECT_EQ( DIA_FAILED, m_TestObj->stop( udsData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} //namespace routines

} //namespace dia
