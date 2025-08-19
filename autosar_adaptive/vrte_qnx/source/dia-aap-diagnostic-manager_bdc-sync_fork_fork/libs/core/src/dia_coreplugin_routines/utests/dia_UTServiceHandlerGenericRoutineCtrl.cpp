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
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "generics/dia_UTSetupEngine.h"
#include "dia_MockEngineManager.h"
#include "dia_MockRoutine.h"
#include "dia_MockRoutineCtrlManager.h"
#include "dia_MockMessageBufferUDS.h"
#include "dia_InterfaceManager.h"
#define protected   public
#include "dia_ServiceHandlerGenericRoutineCtrl.h"
#undef protected
#include <dia_routines.h>

namespace dia {

using namespace engine::defsUds;
namespace routines {

constexpr uint8_t DIA_C_U8_UTSETUPENGINE_DEFAULT_SESSION_ID = 0U;

class MockServiceHandlerGenericRoutineCtrl
   : public ServiceHandlerGenericRoutineCtrl
{
public:
   MockServiceHandlerGenericRoutineCtrl()
      : ServiceHandlerGenericRoutineCtrl()
   {
   }

   virtual ~MockServiceHandlerGenericRoutineCtrl()
   {
   }

   void setmpRtCtrlInterfaceToNullptr()
   {
      mpRtCtrlInterface = nullptr;
   }

   void setmUID( UID f_uid )
   {
      mUID = f_uid;
   }
};


class dia_UTServiceHandlerGenericRoutineCtrl
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
public:
   virtual tDiaResult fakeQueryRoutineByDID( uint16_t /*did*/, std::shared_ptr<routines::Routine>& ppRoutine )
   {
      ppRoutine = m_mockRoutine_sp;

      return DIA_SUCCESS;
   }

   virtual tDiaResult fakeQueryRoutine( UID /*uID*/, std::shared_ptr<routines::Routine>& ppRoutine )
   {
      ppRoutine = m_mockRoutine_sp;

      return DIA_SUCCESS;
   }

protected:
   void SetUp() override;
   void TearDown() override;


protected:
   engine::MockEngineServerConfiguration*            mpMockConfig;
   engine::dia_MockEngineServer*                     mpMockEngineServer;
   engine::dia_MockSession*                          mpMockSession;
   std::shared_ptr<ServiceHandlerGenericRoutineCtrl> mpTestObj;
   routines::MockRoutineCtrlManager*                 mpMockRoutineCtrlManager;
   std::shared_ptr<routines::Routine>                m_mockRoutine_sp;
};

//-----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericRoutineCtrl::SetUp( void )
{
   mpMockConfig = new engine::MockEngineServerConfiguration;
   std::vector<uint8_t> sessions { DIA_C_U8_UTSETUPENGINE_DEFAULT_SESSION_ID };

   ASSERT_NE( nullptr, mpMockConfig );
   mpMockConfig->loadSessions( sessions );
   mpMockEngineServer = new engine::dia_MockEngineServer( "dia_MockEngineServer", *mpMockConfig );

   ASSERT_NE( nullptr, mpMockEngineServer );
   mpMockSession = new engine::dia_MockSession( 0x60U, *mpMockEngineServer );

   ASSERT_NE( nullptr, mpMockSession );

   MockRoutineCtrlManager::s_settings.storeAndSet( true, false );

   mpMockRoutineCtrlManager = (routines::MockRoutineCtrlManager*) routines::getInstanceOfRoutineControlManager();
   EXPECT_NE( (routines::MockRoutineCtrlManager*) 0, mpMockRoutineCtrlManager );
   m_mockRoutine_sp = std::make_shared<routines::MockRoutine>( "MockRoutine", 0x1234U, routines::RoutineType::SHORT_TERM );
   mpTestObj        = std::make_shared<ServiceHandlerGenericRoutineCtrl>();
   ASSERT_NE( nullptr, m_mockRoutine_sp );
   ASSERT_NE( nullptr, mpTestObj );
   SetupEngine( mpTestObj );
   mpTestObj->setEngine( *mpMockEngineServer );
   routines::getInstanceOfRoutineControlManager()->addRoutine( m_mockRoutine_sp );
   ukernel::getInstanceOfInterfaceManager()->setInterface<routines::IRoutineControl>( mpMockRoutineCtrlManager );
}

//-----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericRoutineCtrl::TearDown( void )
{
   TearDownEngine();
   ukernel::getInstanceOfInterfaceManager()->unsetInterface<routines::IRoutineControl>( mpMockRoutineCtrlManager );
   routines::releaseInstanceOfRoutineControlManager();

   delete mpMockSession;
   mpMockSession = nullptr;
   delete mpMockEngineServer;
   mpMockEngineServer = nullptr;
   delete mpMockConfig;
   mpMockConfig = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_NoInterfaceToRoutineControlManager )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x01U, 0x12U, 0x34U } );

   // destroy singleton and prevent recreation
   ukernel::getInstanceOfInterfaceManager()->unsetInterface<routines::IRoutineControl>( mpMockRoutineCtrlManager );
   routines::releaseInstanceOfRoutineControlManager();

   MockRoutineCtrlManager::s_settings.storeAndSet( false, true );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_ROUTINE_CONTROL, DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_InvalidMessageLength )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x01U, 0x12U } );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_ROUTINE_CONTROL, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_RoutineNotFound )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x01U, 0x12U, 0x34U } );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Return( DIA_FAILED ) );


   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_ROUTINE_CONTROL, DIA_E_U8_UDS_OUT_OF_RANGE );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_InvalidControlValue )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0xFFU, 0x12U, 0x34U } );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_ROUTINE_CONTROL, DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_startRoutine_ok_resultReady )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x01U, 0x12U, 0x34U } );

   engine::MockEngineManager* mockEngineManager_p { static_cast<engine::MockEngineManager*>( engine::getInstanceOfEngineManager() ) };

   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( m_mockRoutine_sp->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );

   mpTestObj->vProcessRequest( mVecArgs );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vProcessRequest when RoutineOption is STOP and isSubfunctionStopSupported is false
///
/// Expected result:
///    check negtive response is given correctly
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_stopRoutine_isSubfunctionStopSupported_False )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x02U, 0x12U, 0x34U } );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( m_mockRoutine_sp->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isSubfunctionStopSupported() ).WillRepeatedly( Return( false ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x31U, 0x12U } );
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vProcessRequest when RoutineOption is STOP but routine is not running
///
/// Expected result:
///    check negative response NRC24 RequestSequenceError is given
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_stopRoutine_not_running_SEQUENCE_ERROR )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x02U, 0x12U, 0x34U } );

   ON_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isActive() ).WillByDefault( Return( false ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( m_mockRoutine_sp->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x31U, 0x24U } );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_stopRoutine_ok )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x02U, 0x12U, 0x34U } );

   engine::MockEngineManager* mockEngineManager_p { static_cast<engine::MockEngineManager*>( engine::getInstanceOfEngineManager() ) };

   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isActive() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );

   EXPECT_CALL( *mpMockRoutineCtrlManager, stopRoutine( _, _ ) ).WillOnce( Return( DIA_SUCCESS ) );

   mpTestObj->stopRoutine( *m_mockRoutine_sp );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_stopRoutine_RoutineCtrlManagerReturnsError )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x02U, 0x12U, 0x34U } );

   engine::MockEngineManager* mockEngineManager_p { static_cast<engine::MockEngineManager*>( engine::getInstanceOfEngineManager() ) };

   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isActive() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), setStopIsPending( false ) ).Times( 1 );

   EXPECT_CALL( *mpMockRoutineCtrlManager, stopRoutine( _, _ ) ).WillOnce( Return( DIA_FAILED ) );

   mpTestObj->stopRoutine( *m_mockRoutine_sp );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vProcessRequest when RoutineOption is RESULT_GET and isSubfunctionStopSupported is false
///
/// Expected result:
///    check negtive response is given correctly
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_getRoutineResult_isSubfunctionStopSupported_False )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x03U, 0x12U, 0x34U } );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( m_mockRoutine_sp->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isSubfunctionStopSupported() ).WillRepeatedly( Return( false ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x31U, 0x12U } );
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vProcessRequest when RoutineOption is RESULT_GET, resultReady is ready and getRoutineResult is ok
///
/// Expected result:
///    check positive response is given correctly
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_getRoutineResult_ok_resultReady )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x03U, 0x12U, 0x34U } );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( m_mockRoutine_sp->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isSubfunctionRequestResultSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), requestResult( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isResultReady() ).WillRepeatedly( Return( true ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x71U, 0x03U, 0x12U, 0x34U } );
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vProcessRequest when RoutineOption is RESULT_GET, getRoutineResult returns error
///
/// Expected result:
///    check negtive response is given correctly
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_getRoutineResult_ERROR_resultReady )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x03U, 0x12U, 0x34U } );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( m_mockRoutine_sp->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isSubfunctionRequestResultSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), requestResult( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isResultReady() ).WillRepeatedly( Return( true ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x031U, 0x12U } );
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vProcessRequest when RoutineOption is RESULT_GET, getRoutineResult is ok but resultReady is not ready at first but then to be ready
///
/// Expected result:
///    check postive response is given correctly
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_getRoutineResult_OK_FirstResultNotReadyThenResultReady )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x03U, 0x12U, 0x34U } );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( m_mockRoutine_sp->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isSubfunctionRequestResultSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), requestResultWithOptionRecord( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), requestResult( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isResultReady() ).Times( 2 ).WillOnce( Return( false ) ).WillOnce( Return( true ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x71U, 0x03U, 0x12U, 0x34U } );
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vProcessRequest when RoutineOption is RESULT_GET, getRoutineResult returns Pending but resultReady is not ready
///
/// Expected result:
///    check postive response is given correctly
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_getRoutineResult_Pending_ResultNotReady )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x03U, 0x12U, 0x34U } );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( m_mockRoutine_sp->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isSubfunctionRequestResultSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), requestResultWithOptionRecord( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_E_ROUTINE_RESULT_PENDING ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isResultReady() ).WillRepeatedly( Return( false ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x71U, 0x03U, 0x12U, 0x34U } );
}

//-----------------------------------------------------------------------------

/// Description:
///    test getProcessingTimeoutValue to increase code coverage
///
/// Expected result:
///    max value
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, getProcessingTimeoutValue_maxValue )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x03U, 0x12U, 0x34U } );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( m_mockRoutine_sp->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isSubfunctionRequestResultSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), requestResultWithOptionRecord( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_E_ROUTINE_RESULT_PENDING ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isResultReady() ).WillRepeatedly( Return( false ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), getMaxProcessingTime() ).WillOnce( Return( 10000U ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x71U, 0x03U, 0x12U, 0x34U } );
   EXPECT_EQ( 10000U, mpTestObj->getProcessingTimeoutValue() );
   mpTestObj->setSpecificProcessingTimeoutValue( 1000U );
   EXPECT_EQ( 1000U, mpTestObj->getProcessingTimeoutValue() );
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vOnRoutineUpdate when requestResult returns DIA_SUCCESS
///
/// Expected result:
///    check postive response is given correctly
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vOnRoutineUpdate_requestResult_OK )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x03U, 0x12U, 0x34U } );
   routines::MockRoutine mockRoutine( "MockRoutine", 0x1234U, routines::RoutineType::SHORT_TERM );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( m_mockRoutine_sp->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );

   mpTestObj->vProcessRequest( mVecArgs );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isSubfunctionRequestResultSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), requestResult( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( m_mockRoutine_sp.get() ), isResultReady() ).WillRepeatedly( Return( true ) );
   //After running the vProcessRequest, now the mUID is valid;
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x03U, 0x12U, 0x34U } );
   EXPECT_CALL( mockRoutine, requestResult( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( mockRoutine, isResultReady() ).WillRepeatedly( Return( true ) );
   mpTestObj->vOnRoutineUpdate( mockRoutine );

   checkUdsResult( std::vector<uint8_t>{ 0x71U, 0x03U, 0x12U, 0x34U } );
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vOnRoutineCanceled
///
/// Expected result:
///    check calling postEvent (vCancellationConfirmed calls postEvent)
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vOnRoutineCanceled_getUID_OK )
{
   constexpr uint8_t startRoutine { 0x01U };

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, startRoutine, 0x12U, 0x34U } );
   //routines::MockRoutine mockRoutine( "MockRoutine", 0x1234U, routines::RoutineType::SHORT_TERM );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( m_mockRoutine_sp->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );

   engine::MockEngineManager* mockEngineManager_p { static_cast<engine::MockEngineManager*>( engine::getInstanceOfEngineManager() ) };

   EXPECT_CALL( *mockEngineManager_p, postEvent( testing::_ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );

   // call original startRoutine
   EXPECT_CALL( *mpMockRoutineCtrlManager, startRoutine( _, _, _, _ ) )
   .WillOnce( Invoke( [this](auto&&... args)
         {
            return mpMockRoutineCtrlManager->RoutineCtrlManager::startRoutine( std::forward<decltype( args )>( args )... );
         } ) );

   MockRoutine* mockRoutine_p { static_cast<MockRoutine*>( m_mockRoutine_sp.get() ) };

   ASSERT_NE( nullptr, mockRoutine_p );

   mpTestObj->vProcessRequest( mVecArgs );

   //After running the vProcessRequest, now the mUID is valid;
   EXPECT_CALL( *mpMockEngineServer, postEvent( testing::Matcher<dia::ukernel::Event*>( _ ) ) )
   .Times( 1 )
   .WillOnce( []( dia::ukernel::Event* event ) -> tDiaResult
         {
            //free resource
            delete event;
            event = nullptr;

            return DIA_SUCCESS;
         } );
   mpTestObj->vOnRoutineCanceled( *mockRoutine_p );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vOnRoutineCanceled
///
/// Expected result:
///    check not calling postEvent (vCancellationConfirmed calls postEvent)
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vOnRoutineCanceled_getUID_NG )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x03U, 0x12U, 0x34U } );
   routines::MockRoutine mockRoutine( "MockRoutine", 0x1234U, routines::RoutineType::SHORT_TERM );

   EXPECT_CALL( *mpMockEngineServer, postEvent( testing::Matcher<dia::ukernel::Event*>( _ ) ) ).Times( 0 );
   mpTestObj->vOnRoutineCanceled( mockRoutine );
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vOnRoutineUpdate when requestResult returns DIA_SUCCESS
///
/// Expected result:
///    check postive response is given correctly
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vOnTimeout_Invalid_mUID )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x03U, 0x12U, 0x34U } );
   routines::MockRoutine mockRoutine( "MockRoutine", 0x1234U, routines::RoutineType::SHORT_TERM );

#if defined( DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT ) && ( 1 == DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT )
   uint8_t defaultNrc { DIA_E_U8_UDS_GENERAL_REJECT };
#else
   uint8_t defaultNrc { DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT };
#endif

   mpTestObj->vOnTimeout();
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x31U, defaultNrc } );
}

TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, getRoutineID )
{
   ASSERT_EQ( 0U, mpTestObj->getRoutineID( 0U ) );
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vOnRoutineUpdate when requestResult returns DIA_SUCCESS
///
/// Expected result:
///    check calling onRoutineCancel
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vOnCancel )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x01U, 0x12U, 0x34U } );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( m_mockRoutine_sp->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );

   engine::MockEngineManager* mockEngineManager_p { static_cast<engine::MockEngineManager*>( engine::getInstanceOfEngineManager() ) };

   EXPECT_CALL( *mockEngineManager_p, postEvent( testing::_ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );

   // call original startRoutine
   EXPECT_CALL( *mpMockRoutineCtrlManager, startRoutine( _, _, _, _ ) )
   .WillOnce( Invoke( [this](auto&&... args)
         {
            return mpMockRoutineCtrlManager->RoutineCtrlManager::startRoutine( std::forward<decltype( args )>( args )... );
         } ) );

   mpTestObj->vProcessRequest( mVecArgs );

   //After running the vProcessRequest, now the mUID is valid;
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), onRoutineCancel( m_mockRoutine_sp->getUID() ) ).Times( 1 );
   mpTestObj->vOnCancel();

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vOnRoutineUpdate when requestResult returns DIA_SUCCESS
///
/// Expected result:
///    check not calling onRoutineCancel
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vOnCancel_Invalid_mUID )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x03U, 0x12U, 0x34U } );
   routines::MockRoutine mockRoutine( "MockRoutine", 0x1234U, routines::RoutineType::SHORT_TERM );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), onRoutineCancel( m_mockRoutine_sp->getUID() ) ).Times( 0 );
   mpTestObj->vOnCancel();
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of makeLookupKeys
///
/// Expected result:
///    check not calling postEvent (vCancellationConfirmed calls postEvent)
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, makeLookupKeys )
{
   std::vector<engine::LookupKey*> keys;

   ASSERT_TRUE( keys.empty() );
   ASSERT_EQ( DIA_SUCCESS, mpTestObj->makeLookupKeys( keys ) );
   ASSERT_FALSE( keys.empty() );
   // call a second time to cover the other branch
   ASSERT_EQ( DIA_SUCCESS, mpTestObj->makeLookupKeys( keys ) );
   ASSERT_FALSE( keys.empty() );
}

//-----------------------------------------------------------------------------

// This test covers the branch in ServiceHandlerGenericRoutineCtrl::getRoutineUdsID( UID uID ) where nullptr == mpRtCtrlInterface
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, getRoutineUdsID_mpRtCtrlInterface_nullptr )
{
   MockServiceHandlerGenericRoutineCtrl testObj;

   testObj.setmpRtCtrlInterfaceToNullptr();
   ASSERT_EQ( 0xFFFFU, testObj.getRoutineUdsID( 0U ) );
}

//-----------------------------------------------------------------------------

// This test covers the branch in ServiceHandlerGenericRoutineCtrl::getRoutineUdsID( UID uID ) where nullptr != mpRtCtrlInterface
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, getRoutineUdsID_mpRtCtrlInterface_valid )
{
   ASSERT_EQ( 0xFFFFU, mpTestObj->getRoutineUdsID( 0U ) );
   ASSERT_EQ( 0xFFFFU, mpTestObj->getRoutineUdsID( 1U ) );
}

//-----------------------------------------------------------------------------

// This test covers the branch in ServiceHandlerGenericRoutineCtrl::getRoutineID( uint16_t subID ) where nullptr == mpRtCtrlInterface
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, getRoutineID_mpRtCtrlInterface_nullptr )
{
   MockServiceHandlerGenericRoutineCtrl testObj;

   testObj.setmpRtCtrlInterfaceToNullptr();
   ASSERT_EQ( 0U, testObj.getRoutineID( 0U ) );
}

//-----------------------------------------------------------------------------

// This test covers the branch in vOnTimeout where mUID != DIA_EN_RTCTRL_ID_UNKNOWN
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, DISABLED_vOnTimeout_mUID_not_DIA_EN_RTCTRL_ID_UNKNOWN )
{
   MockServiceHandlerGenericRoutineCtrl testObj;

   testObj.setmUID( DIA_EN_RTCTRL_ID_UNKNOWN + 1U );
   // \todo: The next function crashes.
   testObj.vOnTimeout();
}

//-----------------------------------------------------------------------------

// This test covers the branch in vOnRoutineUpdate( routines::Routine& f_routine ) where mUID != f_routine.getUID()
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vOnRoutineUpdate_mUID_not_f_routine_getUID )
{
   MockServiceHandlerGenericRoutineCtrl testObj;
   MockRoutine                          mockRoutine( "MockRoutine", 0x1234U, routines::RoutineType::SHORT_TERM );

   testObj.vOnRoutineUpdate( mockRoutine );
}

//-----------------------------------------------------------------------------

// This test covers the branch in vOnRoutineUpdate( routines::Routine& f_routine ) where requestResult returns DIA_FAILED
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vOnRoutineUpdate_requestResult_DIA_FAILED )
{
   MockServiceHandlerGenericRoutineCtrl testObj;
   MockRoutine                          mockRoutine( "MockRoutine", 0U, routines::RoutineType::SHORT_TERM );

   testObj.setmUID( mockRoutine.getUID() );

   EXPECT_CALL( mockRoutine, isResultReady() ).WillOnce( Return( true ) );
   EXPECT_CALL( mockRoutine, requestResult( _ ) ).WillOnce( Return( DIA_FAILED ) );

   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   testObj.setMsgBuffer( mockDiagMsgBuffer_p );

   testObj.vOnRoutineUpdate( mockRoutine );
}

//-----------------------------------------------------------------------------

// This test covers the last else branch in getRoutineResult( routines::Routine& f_routine )
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, getRoutineResult_requestResultWithOptionRecord_returns_DIA_FAILED )
{
   MockServiceHandlerGenericRoutineCtrl testObj;
   MockRoutine                          mockRoutine( "MockRoutine", 0U, routines::RoutineType::SHORT_TERM );

   testObj.setmUID( mockRoutine.getUID() );

   EXPECT_CALL( mockRoutine, isSubfunctionRequestResultSupported() ).WillOnce( Return( true ) );
   EXPECT_CALL( mockRoutine, isResultReady() ).WillOnce( Return( false ) );
   EXPECT_CALL( mockRoutine, requestResultWithOptionRecord( _ ) ).WillOnce( Return( DIA_FAILED ) );

   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   testObj.setMsgBuffer( mockDiagMsgBuffer_p );

   testObj.getRoutineResult( mockRoutine );
}

//-----------------------------------------------------------------------------

// This test covers the last else branch in getRoutineResult( routines::Routine& f_routine )
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, getRoutineResult_ResultReadyFalse_requestResultWithOptionRecord_returns_DIA_SUCCESS )
{
   MockServiceHandlerGenericRoutineCtrl testObj;
   MockRoutine                          mockRoutine( "MockRoutine", 0U, routines::RoutineType::SHORT_TERM );

   testObj.setmUID( mockRoutine.getUID() );

   EXPECT_CALL( mockRoutine, isSubfunctionRequestResultSupported() ).WillOnce( Return( true ) );
   EXPECT_CALL( mockRoutine, isResultReady() ).WillOnce( Return( false ) ).WillOnce( Return( false ) );
   EXPECT_CALL( mockRoutine, requestResultWithOptionRecord( _ ) ).WillOnce( Return( DIA_SUCCESS ) );

   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   testObj.setMsgBuffer( mockDiagMsgBuffer_p );

   testObj.getRoutineResult( mockRoutine );
}

//-----------------------------------------------------------------------------

// This test covers the last else branch in getRoutineResult( routines::Routine& f_routine )
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, getRoutineResult_ResultReadyTrue_requestResult_returns_FAILED )
{
   MockServiceHandlerGenericRoutineCtrl testObj;
   MockRoutine                          mockRoutine( "MockRoutine", 0U, routines::RoutineType::SHORT_TERM );

   testObj.setmUID( mockRoutine.getUID() );

   EXPECT_CALL( mockRoutine, isSubfunctionRequestResultSupported() ).WillOnce( Return( true ) );
   EXPECT_CALL( mockRoutine, isResultReady() ).WillRepeatedly( Return( true ) );
   // seems that the compiler first calls getStatus although getStartIsPending appears first in the line
   EXPECT_CALL( mockRoutine, getStatus() ).WillOnce( Return( RoutineStatus::IN_PROGRESS ) );
   // EXPECT_CALL( mockRoutine, getStartIsPending() ).WillOnce( Return( true ) );
   EXPECT_CALL( mockRoutine, requestResult( _ ) ).WillOnce( Return( DIA_FAILED ) );

   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   testObj.setMsgBuffer( mockDiagMsgBuffer_p );

   testObj.getRoutineResult( mockRoutine );
}

//-----------------------------------------------------------------------------

// This test covers the last else branch in getRoutineResult( routines::Routine& f_routine )
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, getRoutineResult_ResultReadyTrue_requestResult_returns_SUCCESS )
{
   MockServiceHandlerGenericRoutineCtrl testObj;
   MockRoutine                          mockRoutine( "MockRoutine", 0U, routines::RoutineType::SHORT_TERM );

   testObj.setmUID( mockRoutine.getUID() );

   EXPECT_CALL( mockRoutine, isSubfunctionRequestResultSupported() ).WillOnce( Return( true ) );
   EXPECT_CALL( mockRoutine, isResultReady() ).WillRepeatedly( Return( true ) );
   // seems that the compiler first calls getStatus although getStartIsPending appears first in the line
   EXPECT_CALL( mockRoutine, getStatus() ).WillOnce( Return( RoutineStatus::IN_PROGRESS ) );
   // EXPECT_CALL( mockRoutine, getStartIsPending() ).WillOnce( Return( true ) );
   EXPECT_CALL( mockRoutine, requestResult( _ ) ).WillOnce( Return( DIA_SUCCESS ) );

   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   testObj.setMsgBuffer( mockDiagMsgBuffer_p );

   testObj.getRoutineResult( mockRoutine );
}

//-----------------------------------------------------------------------------

// This test covers the branch in vSendRoutineCtrlPositiveResponse where subID == 0xFFFF
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vSendRoutineCtrlPositiveResponse_subID_0xFFFF )
{
   std::vector<uint8_t> data {};

   mpTestObj->vSendRoutineCtrlPositiveResponse( 0U, data );
}

} // namespace routines

} // namespace dia
