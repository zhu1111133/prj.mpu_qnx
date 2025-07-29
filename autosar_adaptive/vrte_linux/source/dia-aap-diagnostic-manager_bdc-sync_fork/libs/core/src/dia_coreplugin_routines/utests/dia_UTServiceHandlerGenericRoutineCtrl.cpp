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
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */

#include "generics/dia_UTSetupEngine.h"
#include "dia_MockEngineManager.h"
#include "dia_MockRoutine.h"
#include "dia_MockRoutineCtrlManager.h"
#include "dia_InterfaceManager.h"
#define protected   public
#include "dia_ServiceHandlerGenericRoutineCtrl.h"
#undef protected
#include <dia_routines.h>

namespace dia {

using namespace engine::defsUds;
namespace routines {

constexpr uint8_t DIA_C_U8_UTSETUPENGINE_DEFAULT_SESSION_ID = 0U;

class dia_UTServiceHandlerGenericRoutineCtrl
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
public:
   virtual tDiaResult fakeQueryRoutineByDID( uint16_t /*did*/, std::shared_ptr<routines::Routine>& ppRoutine )
   {
      ppRoutine = mpMockRoutine;

      return DIA_SUCCESS;
   }

   virtual tDiaResult fakeQueryRoutine( UID /*uID*/, std::shared_ptr<routines::Routine>& ppRoutine )
   {
      ppRoutine = mpMockRoutine;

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
   std::shared_ptr<routines::Routine>                mpMockRoutine;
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
   setRoutineCtrlManagerFunctionPointers( routines::UTgetInstanceOfRoutineControlManager, routines::UTreleaseInstanceOfRoutineControlManager );
   routines::MockRoutineCtrlManager::preventSingletonCreation = false;
   mpMockRoutineCtrlManager                                   = (routines::MockRoutineCtrlManager*) routines::getInstanceOfRoutineControlManager();
   EXPECT_NE( (routines::MockRoutineCtrlManager*) 0, mpMockRoutineCtrlManager );
   mpMockRoutine = std::make_shared<routines::MockRoutine>( "MockRoutine", 0x1234U, routines::RoutineType::SHORT_TERM );
   mpTestObj     = std::make_shared<ServiceHandlerGenericRoutineCtrl>();
   ASSERT_NE( nullptr, mpMockRoutine );
   ASSERT_NE( nullptr, mpTestObj );
   SetupEngine( mpTestObj );
   mpTestObj->setEngine( *mpMockEngineServer );
   routines::getInstanceOfRoutineControlManager()->addRoutine( mpMockRoutine );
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
   routines::MockRoutineCtrlManager::preventSingletonCreation = true;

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


   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( mpMockRoutine->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );


   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), start( An<std::vector<uint8_t>&>(), (uint8_t) routines::DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isResultReady() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), requestResult( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x71U, 0x01U, 0x12U, 0x34U } );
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
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( mpMockRoutine->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isSubfunctionStopSupported() ).WillRepeatedly( Return( false ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x31U, 0x12U } );
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vProcessRequest when RoutineOption is STOP and stop routine with error
///
/// Expected result:
///    check negtive response is given correctly
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_stopRoutine_ERROR )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x02U, 0x12U, 0x34U } );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( mpMockRoutine->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), stop( An<std::vector<uint8_t>&>() ) ).WillOnce( Return( DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x31U, 0x12U } );
}

//-----------------------------------------------------------------------------

/// Description:
///    test the functionality of vProcessRequest when RoutineOption is STOP and stopRoutine is ok
///
/// Expected result:
///    check positive response is given correctly
TEST_F( dia_UTServiceHandlerGenericRoutineCtrl, vProcessRequest_stopRoutine_ok_resultReady )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x02U, 0x12U, 0x34U } );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( mpMockRoutine->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), stop( An<std::vector<uint8_t>&>() ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isResultReady() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), requestResult( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x71U, 0x02U, 0x12U, 0x34U } );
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
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( mpMockRoutine->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isSubfunctionStopSupported() ).WillRepeatedly( Return( false ) );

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
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( mpMockRoutine->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isSubfunctionRequestResultSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), requestResult( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isResultReady() ).WillRepeatedly( Return( true ) );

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
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( mpMockRoutine->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isSubfunctionRequestResultSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), requestResult( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isResultReady() ).WillRepeatedly( Return( true ) );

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
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( mpMockRoutine->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isSubfunctionRequestResultSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), requestResultWithOptionRecord( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), requestResult( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isResultReady() ).Times( 2 ).WillOnce( Return( false ) ).WillOnce( Return( true ) );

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
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( mpMockRoutine->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isSubfunctionRequestResultSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), requestResultWithOptionRecord( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_E_ROUTINE_RESULT_PENDING ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isResultReady() ).WillRepeatedly( Return( false ) );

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
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( mpMockRoutine->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isSubfunctionRequestResultSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), requestResultWithOptionRecord( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_E_ROUTINE_RESULT_PENDING ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isResultReady() ).WillRepeatedly( Return( false ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), getMaxProcessingTime() ).WillOnce( Return( 10000U ) );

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
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( mpMockRoutine->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );

   mpTestObj->vProcessRequest( mVecArgs );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isSubfunctionRequestResultSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), requestResult( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isResultReady() ).WillRepeatedly( Return( true ) );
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
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x01U, 0x12U, 0x34U } );
   routines::MockRoutine mockRoutine( "MockRoutine", 0x1234U, routines::RoutineType::SHORT_TERM );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( mpMockRoutine->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );

   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), start( An<std::vector<uint8_t>&>(), (uint8_t) routines::DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isResultReady() ).WillRepeatedly( Return( false ) );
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
   mpTestObj->vOnRoutineCanceled( mockRoutine );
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
   routines::MockRoutine mockRoutine( "MockRoutine", 0x1234U, routines::RoutineType::SHORT_TERM );

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutineByUdsRoutineID( 0x1234U, An<std::shared_ptr<routines::Routine>&>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutineByDID ) );
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), queryRoutine( mpMockRoutine->getUID(), An<std::shared_ptr<routines::Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericRoutineCtrl::fakeQueryRoutine ) );

   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), start( An<std::vector<uint8_t>&>(), (uint8_t) routines::DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *(routines::MockRoutine*) ( mpMockRoutine.get() ), isResultReady() ).WillRepeatedly( Return( false ) );
   mpTestObj->vProcessRequest( mVecArgs );

   //After running the vProcessRequest, now the mUID is valid;
   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), onRoutineCancel( mpMockRoutine->getUID() ) ).Times( 1 );
   mpTestObj->vOnCancel();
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

   EXPECT_CALL( *( (routines::MockRoutineCtrlManager*) mpMockRoutineCtrlManager ), onRoutineCancel( mpMockRoutine->getUID() ) ).Times( 0 );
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
}

} // namespace routines

} // namespace dia
