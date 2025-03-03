/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <limits.h>
#include "gtest/gtest.h"

#include <dia_MockHashCalculator.h>
#include <matchers/ByteStreamDataEq.h>

#include <dia_core.h>
#include <dia_Routine.h>
#include <dia_routines.h>
#include "dia_RoutineLong.h"

#include <vector>

namespace dia {

namespace routines {

constexpr char routineName[] = "MyTestRoutineControl";
//-----------------------------------------------------------------------------

class dia_MyTestRoutine
   : public Routine
{
public:
   dia_MyTestRoutine(
      const std::string&    name,
      uint16_t              udsID,
      RoutineType           routineType = RoutineType::SHORT_TERM,
      RoutineMonitoringMode monitoring  = RoutineMonitoringMode::NOT_SUPPORTED
      )
      : Routine( name, udsID, routineType, monitoring ),
        mResultStart( DIA_SUCCESS ),
        mResultRequestResult( DIA_SUCCESS ),
        mRoutineTimeOut( false )
   {
   }

   virtual ~dia_MyTestRoutine()
   {
   }

   virtual tDiaResult start( std::vector<uint8_t>& /*params*/, uint8_t /*timerValue*/, const std::shared_ptr<ukernel::Message>& f_message_sp )
   {
      // store shared ptr to message for stop and timeout of routine (this is mandatory for all derivations of method "start")
      m_message_sp = f_message_sp;

      return mResultStart;
   }

   virtual tDiaResult requestResult( std::vector<uint8_t>& /*results*/ )
   {
      return mResultRequestResult;
   }

   virtual tDiaResult mock_requestResult( std::vector<uint8_t>& routineControlArg )
   {
      return Routine::requestResultWithOptionRecord( routineControlArg );
   }

   virtual void vOnRoutineTimeout( void )
   {
      mRoutineTimeOut = true;
   }

   //mock methods
   virtual void mock_setStatus( RoutineStatus f_Status )
   {
      Routine::setStatus( f_Status );
   }

   virtual uint8_t mock_mapStatus2UDSResult() const
   {
      return mapStatus2UDSResult();
   }

   virtual void mock_OnRoutineTimeout()
   {
      return Routine::vOnRoutineTimeout();
   }

public:
   tDiaResult mResultStart;
   tDiaResult mResultRequestResult;
   bool       mRoutineTimeOut;
};


class MyRoutineLong
   : public RoutineLong
{
public:
   MyRoutineLong();

   MyRoutineLong( const std::string&    name,
                  uint16_t              udsRoutineID, // uds subfunction
                  RoutineMonitoringMode monitoring = RoutineMonitoringMode::NOT_SUPPORTED )
      : RoutineLong( name, udsRoutineID, monitoring )
   {
   }

   virtual ~MyRoutineLong()
   {
   }

   tDiaResult requestResult( std::vector<uint8_t>& ) override
   {
      return DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED;
   }

   tDiaResult start( std::vector<uint8_t>&, uint8_t, const std::shared_ptr<ukernel::Message>& f_message_sp ) override
   {
      // store shared ptr to message for stop and timeout of routine (this is mandatory for all derivations of method "start")
      m_message_sp = f_message_sp;

      return DIA_SUCCESS;
   }

   //mock_methods
   virtual tDiaResult mock_requestResult( std::vector<uint8_t>& routineControlArg )
   {
      return RoutineLong::requestResultWithOptionRecord( routineControlArg );
   }

   tDiaResult getErrorCode() const override
   {
      return DIA_SUCCESS;
   }
};
class dia_UTRoutine
   : public ::testing::Test
{
public:
   dia_UTRoutine( void )
   {
   }

   virtual ~dia_UTRoutine()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;
};

//-----------------------------------------------------------------------------

void dia_UTRoutine::SetUp( void )
{
}

//-----------------------------------------------------------------------------

void dia_UTRoutine::TearDown( void )
{
}

//-----------------------------------------------------------------------------

/// Description:
///    Constructor
///
/// Expected result:
///    Should initialize constructor successfully
TEST_F( dia_UTRoutine, Constructor )
{
   dia_MyTestRoutine rt
   (
      "dia_UTRoutine",
      0x0001,
      RoutineType::SHORT_TERM,
      RoutineMonitoringMode::NOT_SUPPORTED
   );

   ASSERT_STREQ( "dia_UTRoutine", rt.getName().c_str() );
   ASSERT_EQ( (uint16_t) 0x0001, rt.getRoutineID() );
   ASSERT_EQ( (uint32_t) 1887367201, rt.getUID() );
   ASSERT_EQ( RoutineType::SHORT_TERM, rt.getType() );
   ASSERT_EQ( RoutineStatus::UNKNOWN, rt.getStatus() );
   ASSERT_EQ( RoutineMonitoringMode::NOT_SUPPORTED, rt.getMonitoringMode() );
   ASSERT_EQ( 0, rt.getUdsTimerValue() );
   EXPECT_FALSE( rt.isResultReady() );
   ASSERT_EQ( RoutineMultipleStartTriggerSupport::DISABLED, rt.getMultipleStartTriggerSupported() );
}

//-----------------------------------------------------------------------------

/// Description:
///    onTimerTickRoutineCtrl
///
/// Expected result:
///    Timer should work without errors
TEST_F( dia_UTRoutine, onTimerTickRoutineCtrl )
{
   dia_MyTestRoutine routineCtrl
   (
      (const char*) routineName,
      0x0001
   );

   routineCtrl.vSetTimer( 2 );
   EXPECT_FALSE( routineCtrl.mRoutineTimeOut );

   tDiaResult retCode = routineCtrl.onTimerTickRoutineCtrl();

   EXPECT_EQ( retCode, DIA_E_NO_ERROR );
   EXPECT_FALSE( routineCtrl.mRoutineTimeOut );

   retCode = routineCtrl.onTimerTickRoutineCtrl();
   EXPECT_EQ( retCode, DIA_E_TIMEOUT );
   EXPECT_TRUE( routineCtrl.mRoutineTimeOut );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutine, onTimerTickRoutineCtrlNoTimerSet )
{
   dia_MyTestRoutine routineCtrl( (const char*) routineName, 0x0001U );

   tDiaResult retCode { routineCtrl.onTimerTickRoutineCtrl() };

   EXPECT_EQ( DIA_SUCCESS, retCode );
   EXPECT_FALSE( routineCtrl.mRoutineTimeOut );
   EXPECT_FALSE( routineCtrl.getTimeOutOccurred() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutine, setMultipleStartTriggerSupported_DifferentParameters_correctlySet )
{
   dia_MyTestRoutine routineCtrl( (const char*) routineName, 0x0001U );

   routineCtrl.setMultipleStartTriggerSupported( RoutineMultipleStartTriggerSupport::ENABLED );
   EXPECT_EQ( RoutineMultipleStartTriggerSupport::ENABLED, routineCtrl.getMultipleStartTriggerSupported() );
   routineCtrl.setMultipleStartTriggerSupported( RoutineMultipleStartTriggerSupport::DISABLED );
   EXPECT_EQ( RoutineMultipleStartTriggerSupport::DISABLED, routineCtrl.getMultipleStartTriggerSupported() );
}

//-----------------------------------------------------------------------------
/// Description:
///    onTimerTickRoutineCtrl_TimerInactivatedViaCounterValue
///
/// Expected result:
///    Timer should work correctly when set to Infinite value
TEST_F( dia_UTRoutine, onTimerTickRoutineCtrl_TimerInactivatedViaCounterValue )
{
   dia_MyTestRoutine routineCtrl
   (
      (const char*) routineName,
      0x0001
   );

   routineCtrl.vSetTimer( DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE );
   EXPECT_FALSE( routineCtrl.mRoutineTimeOut );

   tDiaResult retCode = routineCtrl.onTimerTickRoutineCtrl();

   EXPECT_EQ( retCode, DIA_E_NO_ERROR );
   EXPECT_FALSE( routineCtrl.mRoutineTimeOut );

   retCode = routineCtrl.onTimerTickRoutineCtrl();
   EXPECT_EQ( retCode, DIA_E_NO_ERROR );
   EXPECT_FALSE( routineCtrl.mRoutineTimeOut );
}


//-----------------------------------------------------------------------------
/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( dia_UTRoutine, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   dia_MyTestRoutine routineCtrl
   (
      (const char*) routineName,
      0x0001U
   );

   MyRoutineLong*       myRoutineLong = new MyRoutineLong( (const char*) routineName, 0x0001U, RoutineMonitoringMode::NOT_SUPPORTED );
   std::vector<uint8_t> routinesVec;
   std::vector<uint8_t> params;

   ASSERT_NE( nullptr, myRoutineLong );
   ASSERT_EQ( RoutineMultipleStartTriggerSupport::DISABLED, myRoutineLong->getMultipleStartTriggerSupported() );
   routineCtrl.mock_setStatus( RoutineStatus::UNKNOWN );
   EXPECT_EQ( 0xFFU, routineCtrl.mock_mapStatus2UDSResult() );
   EXPECT_FALSE( routineCtrl.isActive() );

   routineCtrl.mock_setStatus( RoutineStatus::IDLE );
   EXPECT_EQ( 0xFFU, routineCtrl.mock_mapStatus2UDSResult() );
   EXPECT_FALSE( routineCtrl.isActive() );

   routineCtrl.mock_setStatus( RoutineStatus::IN_PROGRESS );
   EXPECT_EQ( 0x03U, routineCtrl.mock_mapStatus2UDSResult() );
   EXPECT_TRUE( routineCtrl.isActive() );

   routineCtrl.mock_setStatus( RoutineStatus::COMPLETED_AND_OK );
   EXPECT_EQ( 0x00U, routineCtrl.mock_mapStatus2UDSResult() );
   EXPECT_FALSE( routineCtrl.isActive() );

   routineCtrl.mock_setStatus( RoutineStatus::COMPLETED_AND_NOK );
   EXPECT_EQ( 0x01U, routineCtrl.mock_mapStatus2UDSResult() );
   EXPECT_FALSE( routineCtrl.isActive() );

   routineCtrl.mock_setStatus( RoutineStatus::ABORTED );
   EXPECT_EQ( 0x02U, routineCtrl.mock_mapStatus2UDSResult() );
   EXPECT_FALSE( routineCtrl.isActive() );

   routineCtrl.mock_setStatus( RoutineStatus::STOPPED );
   EXPECT_EQ( 0x04U, routineCtrl.mock_mapStatus2UDSResult() );
   EXPECT_FALSE( routineCtrl.isActive() );

   routineCtrl.mock_setStatus( RoutineStatus::TIMED_OUT );
   EXPECT_EQ( 0xFFU, routineCtrl.mock_mapStatus2UDSResult() );
   EXPECT_FALSE( routineCtrl.isActive() );

   routineCtrl.mock_setStatus( RoutineStatus::COUNT ); // default case testing
   EXPECT_EQ( 0xFFU, routineCtrl.mock_mapStatus2UDSResult() );
   EXPECT_FALSE( routineCtrl.isActive() );

   routineCtrl.mock_OnRoutineTimeout();

   EXPECT_EQ( DIA_SUCCESS, routineCtrl.setup() );
   EXPECT_EQ( DIA_SUCCESS, routineCtrl.shutdown() );

   EXPECT_FALSE( routineCtrl.isSubfunctionRequestResultSupported() );
   EXPECT_FALSE( routineCtrl.isSubfunctionStopSupported() );

   EXPECT_EQ( DIA_C_U32_ROUTINE_CONTROL_MAX_PROCESSING_TIME_DEFAULT, routineCtrl.getMaxProcessingTime() );
   EXPECT_EQ( DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED, routineCtrl.stop( routinesVec ) );
   EXPECT_EQ( DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED, routineCtrl.mock_requestResult( params ) );
   routineCtrl.vOnServiceTimeout();
   routineCtrl.vOnServiceCancel();

   EXPECT_EQ( DIA_E_SEQUENCE_ERROR, myRoutineLong->mock_requestResult( params ) );
   EXPECT_EQ( DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED, myRoutineLong->requestResult( routinesVec ) );

   EXPECT_EQ( DIA_SUCCESS, myRoutineLong->start( routinesVec, 0x00U, nullptr ) );

   delete myRoutineLong;
   myRoutineLong = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutine, test_get_and_setMonitoringMode )
{
   dia_MyTestRoutine routineCtrl( (const char*) routineName, 0x0001U );

   uint8_t               timerValue { 0U };
   RoutineMonitoringMode mode { RoutineMonitoringMode::ENABLED };

   routineCtrl.setMonitoringMode( mode, timerValue );
   EXPECT_EQ( mode, routineCtrl.getMonitoringMode() );

   mode = RoutineMonitoringMode::DISABLED;

   routineCtrl.setMonitoringMode( mode, timerValue );
   EXPECT_EQ( mode, routineCtrl.getMonitoringMode() );
}

TEST_F( dia_UTRoutine, getErrorCode )
{
   dia_MyTestRoutine testRoutine
   (
      "dia_UTRoutine",
      0x0001,
      RoutineType::SHORT_TERM,
      RoutineMonitoringMode::NOT_SUPPORTED
   );

   EXPECT_EQ( DIA_SUCCESS, testRoutine.getErrorCode() );
}

//-----------------------------------------------------------------------------
/// Description: check isResultReady()
///
/// Expected result:
///   isResultReady() returns false before setResultReady() is called
///   and returns true after setResultReady() is called.
TEST_F( dia_UTRoutine, setResultReady )
{
   dia_MyTestRoutine testRoutine
   (
      "dia_UTRoutine",
      0x0001,
      RoutineType::SHORT_TERM,
      RoutineMonitoringMode::NOT_SUPPORTED
   );

   EXPECT_FALSE( testRoutine.isResultReady() );
   testRoutine.setResultReady();
   EXPECT_TRUE( testRoutine.isResultReady() );
}

// ----------------------------------------------------------------------------

// This test is for coverage of setStartIsPending and getStartIsPending
TEST_F( dia_UTRoutine, setStartIsPending )
{
   dia_MyTestRoutine testRoutine
   (
      "dia_UTRoutine",
      0x0001,
      RoutineType::SHORT_TERM,
      RoutineMonitoringMode::NOT_SUPPORTED
   );

   EXPECT_FALSE( testRoutine.getStartIsPending() );
   testRoutine.setStartIsPending( true );
   EXPECT_TRUE( testRoutine.getStartIsPending() );
}

// ----------------------------------------------------------------------------

// This test is for coverage of setStopIsPending and getStopIsPending
TEST_F( dia_UTRoutine, setStopIsPending )
{
   dia_MyTestRoutine testRoutine
   (
      "dia_UTRoutine",
      0x0001,
      RoutineType::SHORT_TERM,
      RoutineMonitoringMode::NOT_SUPPORTED
   );

   EXPECT_FALSE( testRoutine.getStopIsPending() );
   testRoutine.setStopIsPending( true );
   EXPECT_TRUE( testRoutine.getStopIsPending() );
}

} // namespace routines

} // namesapce dia
