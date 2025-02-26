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
 * \copyright  (c) 2013 Robert Bosch GmbH. All rights reserved.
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

   virtual tDiaResult start( std::vector<uint8_t>& /*params*/, uint8_t timerValue = DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE )
   {
      (void) timerValue;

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

   tDiaResult start( std::vector<uint8_t>&, uint8_t ) override
   {
      return DIA_SUCCESS;
   }

   //mock_methods
   virtual tDiaResult mock_requestResult( std::vector<uint8_t>& routineControlArg )
   {
      return RoutineLong::requestResultWithOptionRecord( routineControlArg );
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
   routineCtrl.mock_setStatus( RoutineStatus::UNKNOWN );
   EXPECT_EQ( 0xFFU, routineCtrl.mock_mapStatus2UDSResult() );

   routineCtrl.mock_setStatus( RoutineStatus::IDLE );
   EXPECT_EQ( 0xFFU, routineCtrl.mock_mapStatus2UDSResult() );

   routineCtrl.mock_setStatus( RoutineStatus::IN_PROGRESS );
   EXPECT_EQ( 0x03U, routineCtrl.mock_mapStatus2UDSResult() );

   routineCtrl.mock_setStatus( RoutineStatus::COMPLETED_AND_OK );
   EXPECT_EQ( 0x00U, routineCtrl.mock_mapStatus2UDSResult() );

   routineCtrl.mock_setStatus( RoutineStatus::COMPLETED_AND_NOK );
   EXPECT_EQ( 0x01U, routineCtrl.mock_mapStatus2UDSResult() );

   routineCtrl.mock_setStatus( RoutineStatus::ABORTED );
   EXPECT_EQ( 0x02U, routineCtrl.mock_mapStatus2UDSResult() );

   routineCtrl.mock_setStatus( RoutineStatus::TIMED_OUT );
   EXPECT_EQ( 0xFFU, routineCtrl.mock_mapStatus2UDSResult() );

   routineCtrl.mock_setStatus( RoutineStatus::COUNT ); // default case testing
   EXPECT_EQ( 0xFFU, routineCtrl.mock_mapStatus2UDSResult() );

   routineCtrl.mock_OnRoutineTimeout();

   EXPECT_EQ( DIA_SUCCESS, routineCtrl.setup() );
   EXPECT_EQ( DIA_SUCCESS, routineCtrl.shutdown() );

   EXPECT_FALSE( routineCtrl.isSubfunctionRequestResultSupported() );
   EXPECT_FALSE( routineCtrl.isSubfunctionStopSupported() );

   EXPECT_EQ( DIA_C_U32_ROUTINE_CONTROL_MAX_PROCESSING_TIME_DEFAULT, routineCtrl.getMaxProcessingTime() );
   EXPECT_EQ( DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED, routineCtrl.stop( routinesVec ) );
   EXPECT_EQ( DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED, routineCtrl.mock_requestResult( params ) );
   routineCtrl.vOnServiceTimeout();

   EXPECT_EQ( DIA_E_SEQUENCE_ERROR, myRoutineLong->mock_requestResult( params ) );
   EXPECT_EQ( DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED, myRoutineLong->requestResult( routinesVec ) );
   EXPECT_EQ( DIA_SUCCESS, myRoutineLong->start( routinesVec, 0x00U ) );

   delete myRoutineLong;
   myRoutineLong = nullptr;
}

////! class constructor
//dia_Routine (
//   const char* name,
//   uint16_t udsID, // uds subfunction
//   dia_eRoutineID ID, // unique internal identifier
//   dia_eRoutineType routineType=DIA_EN_RTCTRL_TYPE_SHORT_TERM, // short-term or long-term
//   dia_eRoutineCtrlMonitoringMode monitoring=DIA_EN_RTCTRL_MONITORING_MODE_NOT_SUPPORTED
//   );
////! class destructor
//~dia_Routine () override;
//
////! retrieve the levels name
//virtual const char* getName ( void ) const;
////! return the type of the signal
//virtual uint16_t getUdsID ( void ) const;
////! return the type of the signal
//virtual dia_eRoutineID eGetID ( void ) const;
////! return the type of the signal
//virtual dia_eRoutineType eGetType ( void ) const;
//
////! get the status of the IOCtrl signal
//virtual dia_eRoutineStatus eGetStatus ( void ) const;
////! set the status of the IOCtrl signal
//virtual void eSetStatus ( dia_eRoutineStatus newStatus );
//
////! return the timer mode for the signal
//virtual dia_eRoutineCtrlMonitoringMode eGetMonitoringMode ( void ) const;
////! set the control mode for the signal
//virtual void eSetMonitoringMode ( dia_eRoutineCtrlMonitoringMode mode, uint8_t timerValue = DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE );
//
////! retrieve the value of the maximum processing time in ms
//virtual uint32_t getMaxProcessingTime ( void ) const { return 10000; }
//
////! start the specified routine
//virtual tDiaResult start ( std::vector<uint8_t>& params, uint8_t timerValue=DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) = 0; //lint !e1735 Info: verified that subclasses use same default parameter
////! stop the specified routine
//virtual tDiaResult stop ( std::vector<uint8_t>& params ) { return DIA_E_NOT_IMPLEMENTED; }
////! return control back to the ECU for the specified signal
//virtual tDiaResult requestResult ( void ) { return DIA_E_NOT_IMPLEMENTED; }
////! return control back to the ECU for the specified signal
//virtual tDiaResult requestResult ( std::vector<uint8_t>& results ) = 0;
//
////! check if the routine specific timer is elapsed
//virtual bool bIsTimerElapsed ( void ) const;
//
////! return the timer value for this routine
//virtual uint8_t u8GetTimerValue ( void ) const;
//
////! overloaded method called by the timer after a timer tick (resolution 1s)
//virtual bool vOnRoutineCtrlTimerTick ( void );
//
////! handle the elapsed short term adjustment timer
//virtual void vOnRoutineTimeout ( void );
////! handle timeout from UDS session object
//virtual void vOnServiceTimeout ( void ) {}
//
////! check if the result of the request is available
//virtual bool bIsResultReady ( void ) const;
//
////! set the timer for this signal (specified in seconds
//virtual void vSetTimer ( uint16_t seconds );
//
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityModule, LockAccess)
//{
//   ASSERT_EQ(DIA_SUCCESS, lockAccess(DIA_EN_SECURITY_LOCK_LEVEL_LOCKED));
//   ASSERT_EQ(true, isAccessLocked());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityModule, UnlockAccess)
//{
//   ASSERT_EQ(DIA_SUCCESS, unlockAccess());
//   ASSERT_EQ(false, isAccessLocked());
//}
//
//

} // namespace routines

} // namesapce dia
