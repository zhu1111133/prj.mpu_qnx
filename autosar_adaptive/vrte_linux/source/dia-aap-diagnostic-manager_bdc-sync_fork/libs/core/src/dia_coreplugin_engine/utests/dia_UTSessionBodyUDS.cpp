/*!
 * \file
 *
 * \brief      Contains unit tests for class EngineBodyUDS
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#define private   public
#include <dia_EngineBodyUDS.h>
#undef private
#include <dia_EngineUds.h>
#include "gtest/gtest.h"

#include "dia_Conversation.h"
#include "dia_ConversationSessionListener.h"
#include "interfaces/dia_IMockConversationListener.h"
#include "dia_InterfaceManager.h"

#include "dia_MockEngine.h"
#include "dia_MockEngineManager.h"
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockEngineServer.h>
#include "dia_MockSessionController.h"
#include "dia_MockServiceDispatcher.h"
#include "dia_MockServiceHandler.h"
#include "dia_MockMessageBufferUDS.h"
#include "dia_MockEngineUds.h"
#include "dia_MockEngineUdsFSM.h"
#include <dia_MockMessageBuffer.h>
#include <dia_MockMicroCore.h>
#include "dia_NRCGenerator.h"
#include <dia_ValidatorFactory.h>

using namespace testing;

namespace dia {

namespace engine {

/*!
 * \class   EngineBodyUDSAdapter
 *
 * \brief   derived class from EngineBodyUDS to make
 *          it possible to call protected member methods for testing.
 *
 * \see     EngineBodyUDS, ::testing::Test
 *
 * \ingroup SessionBodyUDS
 *
 */
class EngineBodyUDSAdapter
   : public EngineBodyUDS
{
public:
   EngineBodyUDSAdapter()
      : EngineBodyUDS()
   {
   };

   virtual void vFsmSetDiagActive( void* pArg )
   {
      EngineBodyUDS::vFsmSetDiagActive( pArg );
   }

   virtual void vFsmSetDiagInactive( void* pArg )
   {
      EngineBodyUDS::vFsmSetDiagInactive( pArg );
   }

   bool bFsmIsServiceAccepted( void* pArg ) override
   {
      return EngineBodyUDS::bFsmIsServiceAccepted( pArg );
   }

   bool bFsmIsServiceInternal( void* pArg ) override
   {
      return EngineBodyUDS::bFsmIsServiceInternal( pArg );
   }

   bool bFsmIsValidationComplete( void* pArg ) override
   {
      return EngineBodyUDS::bFsmIsValidationComplete( pArg );
   }

   bool bFsmIsCanceled( void* pArg ) override
   {
      return EngineBodyUDS::bFsmIsCanceled( pArg );
   }

   void vFsmInitValidation( void* pArg ) override
   {
      EngineBodyUDS::vFsmInitValidation( pArg );
   }

   void vFsmValidationComplete( void* pArg ) override
   {
      EngineBodyUDS::vFsmValidationComplete( pArg );
   }

   void vFsmStartPostProcessing( void* pArg ) override
   {
      EngineBodyUDS::vFsmStartPostProcessing( pArg );
   }

   void vFsmStartPostProcessingTimer( void* pArg ) override
   {
      EngineBodyUDS::vFsmStartPostProcessingTimer( pArg );
   }

   void vFsmStopPostProcessingTimer( void* pArg ) override
   {
      EngineBodyUDS::vFsmStopPostProcessingTimer( pArg );
   }

   void vFsmPostProcessingTimeout( void* pArg ) override
   {
      EngineBodyUDS::vFsmPostProcessingTimeout( pArg );
   }

   void vFsmDispatchInternalMsg( void* pArg ) override
   {
      EngineBodyUDS::vFsmDispatchInternalMsg( pArg );
   }

   void vFsmConfirmationTimeout( void* pArg ) override
   {
      EngineBodyUDS::vFsmConfirmationTimeout( pArg );
   }

   void vFsmConfirmationReceived( void* pArg ) override
   {
      EngineBodyUDS::vFsmConfirmationReceived( pArg );
   }

   void vFsmConfirmationFailed( void* pArg ) override
   {
      EngineBodyUDS::vFsmConfirmationFailed( pArg );
   }

   void vFsmSendResponse( void* pArg ) override
   {
      EngineBodyUDS::vFsmSendResponse( pArg );
   }

   void vFsmStartConfirmationTimer( void* pArg ) override
   {
      EngineBodyUDS::vFsmStartConfirmationTimer( pArg );
   }

   void vFsmStopConfirmationTimer( void* pArg ) override
   {
      EngineBodyUDS::vFsmStopConfirmationTimer( pArg );
   }

   void vFsmStartValidationTimer( void* pArg ) override
   {
      EngineBodyUDS::vFsmStartValidationTimer( pArg );
   }

   void vFsmStopValidationTimer( void* pArg ) override
   {
      EngineBodyUDS::vFsmStopValidationTimer( pArg );
   }

   void vFsmPrepareProcessing( void* pArg ) override
   {
      EngineBodyUDS::vFsmPrepareProcessing( pArg );
   }

   void vFsmCleanupProcessing( void* pArg ) override
   {
      EngineBodyUDS::vFsmCleanupProcessing( pArg );
   }

   void vFsmStartProcessingTimer( void* pArg ) override
   {
      EngineBodyUDS::vFsmStartProcessingTimer( pArg );
   }

   void deleteEvents() override
   {
      EngineBodyUDS::deleteEvents();
   }

   void vFsmStopProcessingTimer( void* pArg ) override
   {
      EngineBodyUDS::vFsmStopProcessingTimer( pArg );
   }

   void vFsmStartProcessing( void* pArg ) override
   {
      EngineBodyUDS::vFsmStartProcessing( pArg );
   }

   void vFsmProcessingTimeout( void* pArg ) override
   {
      EngineBodyUDS::vFsmProcessingTimeout( pArg );
   }

   void vFsmCancelProcessing( void* pArg ) override
   {
      EngineBodyUDS::vFsmCancelProcessing( pArg );
   }

   void vFsmIgnoreRequest( void* pArg ) override
   {
      EngineBodyUDS::vFsmIgnoreRequest( pArg );
   }

   void vFsmResetRx( void* pArg ) override
   {
      EngineBodyUDS::vFsmResetRx( pArg );
   }

   void vFsmStartTests( void* pArg ) override
   {
      EngineBodyUDS::vFsmStartTests( pArg );
   }

   void vFsmAdoptRequest( void* pArg ) override
   {
      EngineBodyUDS::vFsmAdoptRequest( pArg );
   }

   void vFsmStartNextValidation( void* pArg ) override
   {
      EngineBodyUDS::vFsmStartNextValidation( pArg );
   }

   void vFsmHandleValidationFailure( void* pArg ) override
   {
      EngineBodyUDS::vFsmHandleValidationFailure( pArg );
   }

   void vFsmFinalizeValidation( void* pArg ) override
   {
      EngineBodyUDS::vFsmFinalizeValidation( pArg );
   }

   void vFsmValidationTimeout( void* pArg ) override
   {
      EngineBodyUDS::vFsmValidationTimeout( pArg );
   }

   void vFsmInitConversation( void* pArg ) override
   {
      EngineBodyUDS::vFsmInitConversation( pArg );
   }

   void vFsmStartConversation( void* pArg ) override
   {
      EngineBodyUDS::vFsmStartConversation( pArg );
   }

   void vFsmInitRx( void* pArg ) override
   {
      EngineBodyUDS::vFsmInitRx( pArg );
   }

   void vFsmCancelValidation( void* pArg ) override
   {
      EngineBodyUDS::vFsmCancelValidation( pArg );
   }

   void vFsmNopAction( void* pArg ) override
   {
      return EngineBodyUDS::vFsmNopAction( pArg );
   }

   void loadValidatorRepository( bool const serviceIsSupported_Authentication ) override
   {
      EngineBodyUDS::loadValidatorRepository( serviceIsSupported_Authentication );
   }

   void vInvalidate_m_ValidatorRep()
   {
      m_validatorRep.clear();
   }

   void vInvalidate_mpSession()
   {
      s_engineUds_p = nullptr;
   }

   std::vector<std::shared_ptr<Validator>> & getValidatorRepository()
   {
      return m_validatorRep;
   }

   void setFsm( dia_EngineUdsFSM::Fsm* f_pFsm )
   {
      m_fsm_p = f_pFsm;
   }

   dia_EngineUdsFSM::Fsm* getFsm()
   {
      return m_fsm_p;
   }
};

/*!
 * \class   UTSessionBodyUDS
 *
 * \brief   base class for unittest related to dia_Conversation
 *
 * \see     EngineBodyUDS, ::testing::Test
 *
 * \ingroup SessionBodyUDS
 *
 */
class UTSessionBodyUDS
   : public ::testing::Test
{
public:
   UTSessionBodyUDS()
      : ::testing::Test(),
        m_MockEngineServer( "MyMockEngineServer", m_MockEngineServerConfiguration )
   {
   }

   tDiaResult fakeQueryEngineServer( UID uid, EngineServer** engine );
   SessionController* fakeGetSessionController() const;

protected:
   void SetUp() override;
   void TearDown() override;

   static bool setQueryEngineServerFailed;
   static bool setQueryEngineServerSetNullptr;

   EngineBodyUDSAdapter* m_pTestObject { nullptr };

   MockEngineServerConfiguration m_MockEngineServerConfiguration;
   dia_MockEngineServer          m_MockEngineServer;
   MockEngineManager*            m_pMockEngineManager { nullptr };
   dia_MockSessionController*    m_pMockSessionController { nullptr };
   MockServiceDispatcher*        m_pMockServiceDispatcher { nullptr };
   dia_MockServiceHandler*       m_pMockServiceHandler { nullptr };
};

bool UTSessionBodyUDS::setQueryEngineServerFailed     = false;
bool UTSessionBodyUDS::setQueryEngineServerSetNullptr = false;

/*!
 *
 * set up unit test
 *
 * \ingroup    SessionBodyUDS
 *
 */
void UTSessionBodyUDS::SetUp()
{
   MockEngineManager::preventSingletonCreation = false;

   m_pTestObject = (EngineBodyUDSAdapter*) EngineBodyUDS::getInstance();
   ASSERT_NE( nullptr, m_pTestObject );
   m_pMockEngineManager = static_cast<MockEngineManager*>( getInstanceOfEngineManager() );
   ASSERT_NE( nullptr, m_pMockEngineManager );
   EXPECT_CALL( *m_pMockEngineManager, queryEngineServer( testing::An<uint32_t>(), testing::An<EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTSessionBodyUDS::fakeQueryEngineServer ) );
   EXPECT_CALL( m_MockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &UTSessionBodyUDS::fakeGetSessionController ) );
   EXPECT_CALL( *m_pMockEngineManager, queryEngine( testing::An<UID>(), testing::An<Engine**>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   std::vector<uint8_t>        supportedSessions       = { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };
   t_SessionTimingParameterMap sessionTimingParameters =
   {
      { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT,     SessionTimingParameter( 50, 5000, 10, 500 ) },
      { defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, SessionTimingParameter( 50, 5000, 10, 500 ) },
      { defsUds::DIA_C_U8_UDS_SESSION_EXTENDED,    SessionTimingParameter( 50, 5000, 10, 500 ) }
   };

   m_MockEngineServerConfiguration.loadSessions( supportedSessions );
   m_pMockSessionController = new dia_MockSessionController( m_MockEngineServer );
   ASSERT_NE( nullptr, m_pMockSessionController );
   EXPECT_CALL( *m_pMockSessionController, addListener( testing::An<ISessionListener*>() ) ).Times( testing::AtLeast( 0 ) );
   tDiaResult result { m_pMockSessionController->loadSessions( supportedSessions, sessionTimingParameters ) };

   EXPECT_EQ( DIA_SUCCESS, result );

   m_pMockServiceDispatcher = new MockServiceDispatcher();
   ASSERT_NE( nullptr, m_pMockServiceDispatcher );

   m_pMockServiceHandler = new dia_MockServiceHandler();
   ASSERT_NE( nullptr, m_pMockServiceHandler );

   // specify expect calls
   EXPECT_CALL( m_MockEngineServer, getDispatcher() ).WillRepeatedly( Return( m_pMockServiceDispatcher ) );
   EXPECT_CALL( *m_pMockServiceDispatcher, getServiceHandler( nullptr ) ).WillRepeatedly( Return( m_pMockServiceHandler ) );

   // switch off Manufacture and Supplier check per default. If you want to write tests with this feature, you have to enable it into the UT.
   m_MockEngineServerConfiguration.mock_disableManufacturerSupplierConfiguration();
}

/*!
 *
 * tear down unit test
 *
 * \ingroup    SessionBodyUDS
 *
 */
void UTSessionBodyUDS::TearDown()
{
   delete m_pMockServiceHandler;
   m_pMockServiceHandler = nullptr;

   delete m_pMockServiceDispatcher;
   m_pMockServiceDispatcher = nullptr;

   delete m_pMockSessionController;
   m_pMockSessionController = nullptr;

   releaseInstanceOfEngineManager();

   EngineBodyUDS::deleteInstance();
   m_pTestObject = nullptr;

   MockEngineManager::preventSingletonCreation = false;
}

/*!
 *
 * method for invoking method queryEngineServer() of MockEngineManager
 *
 * \param[in]  uid
 *                unused
 *
 * \param[out] EngineServer** engine
 *                will be filled with a pointer to m_MockEngineServer
 *
 * \return     tDiaResult
 *                returns always DIA_SUCCESS
 *
 */
tDiaResult UTSessionBodyUDS::fakeQueryEngineServer( UID uid, EngineServer** engine )
{
   DIA_TR_SCOPE();
   (void) uid;

   if( UTSessionBodyUDS::setQueryEngineServerFailed )
   {
      return DIA_FAILED;
   }

   if( !UTSessionBodyUDS::setQueryEngineServerSetNullptr )
   {
      *engine = &m_MockEngineServer;
   }

   return DIA_SUCCESS;
}

/*!
 *
 * method for invoking method getSessionController() of dia_MockEngineServer
 *
 * \return     returns a pointer to m_pMockSessionController
 *
 */
SessionController* UTSessionBodyUDS::fakeGetSessionController() const
{
   DIA_TR_SCOPE();

   return m_pMockSessionController;
}

/// Description:
///    Test the getter and setter for validationComplete
///
/// Expected result:
///    Values which have been set before are returned by get function.
TEST_F( UTSessionBodyUDS, test_validationComplete )
{
   m_pTestObject->setIsRequestValidationComplete( true );
   EXPECT_TRUE( m_pTestObject->getIsRequestValidationComplete() );
   m_pTestObject->setIsRequestValidationComplete( false );
   EXPECT_FALSE( m_pTestObject->getIsRequestValidationComplete() );
}

/// Description:
///    Test that double deletion works (second deletion is done in tearDown function.
///
/// Expected result:
///    Deleting twice does not harm.
TEST_F( UTSessionBodyUDS, test_doubleDelete )
{
   m_pTestObject->vInit();
   EngineBodyUDS::deleteInstance();
   m_pTestObject = nullptr;
}

/// Description:
///    Test bFsmIsServiceInternal (bad case, no session set)
///
/// Expected result:
///    Returns false, error message occurred (check manually)
TEST_F( UTSessionBodyUDS, test_bFsmIsServiceInternal_BadCase )
{
   EXPECT_FALSE( m_pTestObject->bFsmIsServiceInternal( nullptr ) );
}

/// Description:
///    Test vFsmPrepareProcessing (bad case, session not set)
///
/// Expected result:
///    No crash, test is for coverage
TEST_F( UTSessionBodyUDS, test_vFsmPrepareProcessing_BadCase_NoSession )
{
   m_pTestObject->vFsmPrepareProcessing( nullptr );
}

/// Description:
///    Test vFsmPrepareProcessing
///
/// Expected result:
///    No crash, test is for coverage
TEST_F( UTSessionBodyUDS, test_vFsmPrepareProcessing )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vFsmPrepareProcessing( nullptr );
}

/// Description:
///    Test vFsmCleanupProcessing (bad case, session not set)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmCleanupProcessing_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmCleanupProcessing( nullptr );
}

/// Description:
///    Test vFsmCleanupProcessing (bad case, no engine manager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmCleanupProcessing_BadCase_NoInstanceOfEngineManager )
{
   m_pTestObject->vInit();
   MockEngineManager::preventSingletonCreation = true;
   m_pTestObject->vFsmCleanupProcessing( nullptr );
}

/// Description:
///    Test vFsmCleanupProcessing (good case)
///
/// Expected result:
///    Call of resetServiceHandler() from ServiceDispatcher
TEST_F( UTSessionBodyUDS, test_vFsmCleanupProcessing )
{
   EXPECT_CALL( *m_pMockEngineManager, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_MockEngineServerConfiguration ) };

            if( ( nullptr != outEngineServer_pp ) && ( nullptr != mockEngineUds_p ) )
            {
               *outEngineServer_pp = mockEngineUds_p;

               return DIA_SUCCESS;
            }
            else
            {
               DIA_TR_ERR( "Error due to nullptr" );

               return DIA_FAILED;
            }
         } );
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();

   EXPECT_CALL( *m_pMockServiceDispatcher, resetServiceHandler() ).WillOnce( Return( DIA_SUCCESS ) );
   m_pTestObject->vFsmCleanupProcessing( nullptr );
}

/// Description:
///    Test vFsmStartProcessingTimer (bad case, session not set)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartProcessingTimer_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmStartProcessingTimer( nullptr );
}

/// Description:
///    Test vFsmStartProcessingTimer (bad case, no EngineManager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartProcessingTimer_BadCase_NoInstanceOfEngineManager )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   MockEngineManager::preventSingletonCreation = true;
   m_pTestObject->vFsmStartProcessingTimer( nullptr );
}

/// Description:
///    Test vFsmStartProcessing (bad case, session not set)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartProcessing_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmStartProcessing( nullptr );
}

/// Description:
///    Test vFsmStartProcessing (bad case, no EngineManager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartProcessing_BadCase_NoInstanceOfEngineManager )
{
   m_pTestObject->vInit();
   MockEngineManager::preventSingletonCreation = true;
   m_pTestObject->vFsmStartProcessing( nullptr );
}

/// Description:
///    Test vFsmProcessingTimeout
///
/// Expected result:
///    Check if vOnTimeout of ServiceHandler will be called.
TEST_F( UTSessionBodyUDS, test_vFsmProcessingTimeout )
{
   // init test object
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_MockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_pMockEngineManager, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();

   const uint8_t                      byteBuffer[2] { 0x10, 0x03 };
   dia::engine::MockMessageBufferUDS* pMockDiagMsgBuffer { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, pMockDiagMsgBuffer );
   mockEngineUds_p->setDiagMsgBuffer( pMockDiagMsgBuffer );


   EXPECT_CALL( *m_pMockServiceHandler, vOnTimeout() ).Times( 1 );

   // call to be tested method
   m_pTestObject->vFsmProcessingTimeout( nullptr );

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );
}

/// Description:
///    Test vFsmProcessingTimeout (bad case, session not set)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmProcessingTimeout_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmProcessingTimeout( nullptr );
}

/// Description:
///    Test vFsmProcessingTimeout (bad case, no engine manager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmProcessingTimeout_BadCase_NoEngineManager )
{
   m_pTestObject->vInit();
   MockEngineManager::preventSingletonCreation = true;
   m_pTestObject->vFsmProcessingTimeout( nullptr );
}

/// Description:
///    Test vFsmInitConversation (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmInitConversation_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmInitConversation( nullptr );
}

/// Description:
///    Test vFsmStartConversation (bad case, no session)
///
/// Expected result:
///    No crash, Coverage
TEST_F( UTSessionBodyUDS, test_vFsmStartConversation_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmStartConversation( nullptr );
}

/// Description:
///    Test vFsmStartConversation
///
/// Expected result:
///    Coverage
TEST_F( UTSessionBodyUDS, test_vFsmStartConversation )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vFsmStartConversation( nullptr );
   // future extension: find better criterion to check the result of the test
}

/// Description:
///    Test vFsmInitRx (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmInitRx_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmInitRx( nullptr );
}

/// Description:
///    Test vFsmCancelValidation (bad case, no session)
///
/// Expected result:
///    m_IsCanceled is true.
TEST_F( UTSessionBodyUDS, test_vFsmCancelValidation )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vFsmCancelValidation( nullptr );

   EXPECT_TRUE( m_pTestObject->m_isCanceled );
}

/// Description:
///    Test vFsmNopAction
///
/// Expected result:
///    Test is for coverage.
TEST_F( UTSessionBodyUDS, test_vFsmNopAction )
{
   m_pTestObject->vFsmNopAction( nullptr );
}

/// Description:
///    Test vFsmFinalizeValidation (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmFinalizeValidation_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmFinalizeValidation( nullptr );
}

/// Description:
///    Test vFsmFinalizeValidation (bad case, no engine manager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmFinalizeValidation_BadCase_NoEngineManager )
{
   m_pTestObject->vInit();
   MockEngineManager::preventSingletonCreation = true;
   m_pTestObject->vFsmFinalizeValidation( nullptr );
}

// DISABLED because of future extension
/// Description:
///    Test vFsmFinalizeValidation
///
/// Expected result:
///
TEST_F( UTSessionBodyUDS, DISABLED_test_vFsmFinalizeValidation )
{
   // initialize mock of MicorCore
   ukernel::setMicroCoreFunctionPointers
   (
      ukernel::UTcreateInstanceOfMicroCore,
      ukernel::UTgetInstanceOfMicroCore,
      ukernel::UTreleaseInstanceOfMicroCore
   );
   ukernel::MockMicroCore::preventSingletonCreation = false;
   ukernel::MockMicroCore::useMockSingleton         = true;

   //getInstanceOfNRCGenerator( MessageValidator::m_ValidationResult );

   EXPECT_CALL( *m_pMockEngineManager, queryEngine( testing::An<UID>(), testing::An<Engine**>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_pTestObject->vInit();
   //MessageValidator::m_ValidationResult = DIA_FAILED;
   m_pTestObject->vFsmFinalizeValidation( nullptr );

   releaseInstanceOfNRCGenerator( DIA_SUCCESS );
}

/// Description:
///    Test vFsmValidationTimeout (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmValidationTimeout_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmValidationTimeout( nullptr );
}

/// Description:
///    Test vFsmValidationTimeout
///
/// Expected result:
///    Expect call of setConfirmationStatusType with argument EN_RES_NO_PROCESSING
TEST_F( UTSessionBodyUDS, test_vFsmValidationTimeout )
{
   // init test object
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_MockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_pMockEngineManager, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();

   const uint8_t                      byteBuffer[2] { 0x10, 0x03 };
   dia::engine::MockMessageBufferUDS* pMockDiagMsgBuffer { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, pMockDiagMsgBuffer );
   mockEngineUds_p->setDiagMsgBuffer( pMockDiagMsgBuffer );


   // call to be tested method
   EXPECT_CALL( *pMockDiagMsgBuffer, setConfirmationStatusType( MessageBufferUDS::enConfirmationStatusType::EN_RES_NO_PROCESSING ) ).Times( 1 );
   m_pTestObject->vFsmValidationTimeout( nullptr );

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );
}

/// Description:
///    Test vFsmStartValidationTimer (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartValidationTimer_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmStartValidationTimer( nullptr );
}

/// Description:
///    Test vFsmStartValidationTimer
///
/// Expected result:
///    Coverage, no crash.
TEST_F( UTSessionBodyUDS, test_vFsmStartValidationTimer )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();

   // prepare session
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_MockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   const uint8_t                      byteBuffer[2] { 0x10, 0x03 };
   dia::engine::MockMessageBufferUDS* pMockDiagMsgBuffer { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, pMockDiagMsgBuffer );
   mockEngineUds_p->setDiagMsgBuffer( pMockDiagMsgBuffer );

   // call test method
   // future extension: find better criterion for checking the result
   // Access to mpSession->m_timer cannot be checked because it is not mockable.
   m_pTestObject->vFsmStartValidationTimer( nullptr );

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );
}

/// Description:
///    Test vFsmStopValidationTimer (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStopValidationTimer_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmStopValidationTimer( nullptr );
}

/// Description:
///    Test vFsmStopValidationTimer
///
/// Expected result:
///    No crash, Coverage
TEST_F( UTSessionBodyUDS, test_vFsmStopValidationTimer )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vFsmStopValidationTimer( nullptr );
   // future extension: find better criterion for checking the result
   // Access to mpSession->m_timer cannot be checked because it is not mockable.
}

/// Description:
///    Test vFsmSendResponse (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmSendResponse_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmSendResponse( nullptr );
}

/// Description:
///    Test vFsmConfirmationReceived (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmConfirmationReceived_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmConfirmationReceived( nullptr );
}

/// Description:
///    Test vFsmConfirmationReceived
///
/// Expected result:
///    no crash, coverage
TEST_F( UTSessionBodyUDS, DISABLED_test_vFsmConfirmationReceived )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vFsmConfirmationReceived( nullptr );
}

/// Description:
///    Test vFsmConfirmationTimeout (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmConfirmationTimeout_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmConfirmationTimeout( nullptr );
}

/// Description:
///    test vFsmConfirmationTimeout
///
/// Expected result:
///    Emit event, setConfirmationStatusType
TEST_F( UTSessionBodyUDS, test_vFsmConfirmationTimeout )
{
   // int test object
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_MockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_pMockEngineManager, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();

   const uint8_t                      byteBuffer[2] { 0x10, 0x03 };
   dia::engine::MockMessageBufferUDS* pMockDiagMsgBuffer { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, pMockDiagMsgBuffer );
   mockEngineUds_p->setDiagMsgBuffer( pMockDiagMsgBuffer );

   // call to be tested method
   EXPECT_CALL( *mockEngineUds_p, vEmit( testing::An<dia::ukernel::Event*>() ) ).Times( 1 );
   EXPECT_CALL( *pMockDiagMsgBuffer, setConfirmationStatusType( testing::An<MessageBufferUDS::enConfirmationStatusType>() ) );
   m_pTestObject->vFsmConfirmationTimeout( nullptr );

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );

   delete mockEngineUds_p;
   mockEngineUds_p = nullptr;
}

/// Description:
///    Test vFsmStartPostProcessing (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartPostProcessing_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmStartPostProcessing( nullptr );
}

/// Description:
///    Test vFsmStartPostProcessing (bad case, no engine manager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartPostProcessing_BadCase_NoEngineManager )
{
   m_pTestObject->vInit();
   MockEngineManager::preventSingletonCreation = true;
   m_pTestObject->vFsmStartPostProcessing( nullptr );
}

/// Description:
///    Test vFsmCancelProcessing
///
/// Expected result:
///    Test vOnCancel() is called once.
TEST_F( UTSessionBodyUDS, test_vFsmCancelProcessingX )
{
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_MockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_pMockEngineManager, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();

   const uint8_t                      byteBuffer[2] { 0x10, 0x03 };
   dia::engine::MockMessageBufferUDS* pMockDiagMsgBuffer { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, pMockDiagMsgBuffer );
   mockEngineUds_p->setDiagMsgBuffer( pMockDiagMsgBuffer );

   EXPECT_CALL( *m_pMockServiceHandler, vOnCancel() ).Times( 1 );

   // call to be tested method
   m_pTestObject->vFsmCancelProcessing( nullptr );

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );
}

/// Description:
///    Test vFsmCancelProcessing (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmCancelProcessing_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmCancelProcessing( nullptr );
}

/// Description:
///    Test vFsmCancelProcessing (bad case, no engine manager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmCancelProcessing_BadCase_NoEngineManager )
{
   m_pTestObject->vInit();
   MockEngineManager::preventSingletonCreation = true;
   m_pTestObject->vFsmCancelProcessing( nullptr );
}

/// Description:
///    Test vFsmCancelProcessing (bad case, queryEngineServer fail)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmCancelProcessing_BadCase_queryEngineServer_Failed )
{
   //m_pTestObject->setEngine(&m_MockEngineServer);
   m_pTestObject->vInit();

   // prepare session
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_MockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   const uint8_t                      byteBuffer[2] { 0x10, 0x03 };
   dia::engine::MockMessageBufferUDS* pMockDiagMsgBuffer { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, pMockDiagMsgBuffer );
   mockEngineUds_p->setDiagMsgBuffer( pMockDiagMsgBuffer );

   EXPECT_CALL( *m_pMockServiceHandler, vOnCancel() ).Times( 0 );

   UTSessionBodyUDS::setQueryEngineServerFailed = true;

   // call to be tested method
   m_pTestObject->vFsmCancelProcessing( nullptr );

   UTSessionBodyUDS::setQueryEngineServerFailed = false;

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );
}

/// Description:
///    Test vFsmCancelProcessing (bad case, no engine server)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmCancelProcessing_BadCase_queryEngineServer_Success_with_nullptr )
{
   //m_pTestObject->setEngine(&m_MockEngineServer);
   m_pTestObject->vInit();

   // prepare session
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_MockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   const uint8_t                      byteBuffer[2] { 0x10, 0x03 };
   dia::engine::MockMessageBufferUDS* pMockDiagMsgBuffer { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, pMockDiagMsgBuffer );
   mockEngineUds_p->setDiagMsgBuffer( pMockDiagMsgBuffer );

   EXPECT_CALL( *m_pMockServiceHandler, vOnCancel() ).Times( 0 );

   UTSessionBodyUDS::setQueryEngineServerSetNullptr = true;

   // call to be tested method
   m_pTestObject->vFsmCancelProcessing( nullptr );

   UTSessionBodyUDS::setQueryEngineServerSetNullptr = false;

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );
}

/// Description:
///    Test vFsmAdoptRequest (bad case, no argument)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmAdoptRequest_BadCase_NoArg )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vFsmAdoptRequest( nullptr );
}

/// Description:
///    Test vFsmAdoptRequest (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmAdoptRequest_BadCase_NoSession )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vInvalidate_mpSession();
   m_pTestObject->vFsmAdoptRequest( nullptr );
}

/// Description:
///    Test vFsmValidationComplete (bad case, MessageValidator failed)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmValidationComplete_BadCase_MessageValidatorFailed )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   m_pTestObject->vFsmValidationComplete( nullptr );
}

/// Description:
///    Test vFsmStartConfirmationTimer
///
/// Expected result:
///    Coverage
TEST_F( UTSessionBodyUDS, test_vFsmStartConfirmationTimer )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();
   EXPECT_CALL( *m_pMockEngineManager, queryEngine( testing::An<UID>(), testing::An<Engine**>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_pTestObject->vFsmStartConfirmationTimer( nullptr );
   // future extension: find better criterion for checking the result
   // Access to mpSession->m_timer cannot be checked because it is not mockable.
}

/// Description:
///    Test bFsmIsServiceInternal (good case)
///
/// Expected result:
///    isRequestInternal() of DiagMsgBuffer was called.
TEST_F( UTSessionBodyUDS, test_bFsmIsServiceInternal_GoodCase )
{
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_MockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_pMockEngineManager, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();

   const uint8_t                      byteBuffer[2] { 0x10, 0x03 };
   dia::engine::MockMessageBufferUDS* pMockDiagMsgBuffer { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, pMockDiagMsgBuffer );
   mockEngineUds_p->setDiagMsgBuffer( pMockDiagMsgBuffer );

   // call to be tested method
   EXPECT_CALL( *pMockDiagMsgBuffer, isRequestInternal() ).Times( 1 );
   m_pTestObject->bFsmIsServiceInternal( nullptr );

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );
}


/// Description:
///    Call bFsmIsServiceAccepted and bFsmIsValidationComplete and test that it delivers correct results dependent on which functions are called before.
///
/// Expected result:
///    Functions deliver correct result (initially FALSE, later also TRUE).
TEST_F( UTSessionBodyUDS, test_bFsmIsServiceAccepted_and_bFsmIsValidationComplete )
{
   EXPECT_FALSE( m_pTestObject->bFsmIsServiceAccepted( nullptr ) );
   EXPECT_FALSE( m_pTestObject->bFsmIsValidationComplete( nullptr ) );

   // after call of init function bFsmIsServiceAccepted delivers false again
   m_pTestObject->vFsmInitValidation( nullptr );

   EXPECT_FALSE( m_pTestObject->bFsmIsServiceAccepted( nullptr ) );
   EXPECT_FALSE( m_pTestObject->bFsmIsValidationComplete( nullptr ) );

   m_pTestObject->vFsmValidationComplete( nullptr );

   EXPECT_TRUE( m_pTestObject->bFsmIsServiceAccepted( nullptr ) );

   m_pTestObject->setIsRequestValidationComplete( true );
   EXPECT_TRUE( m_pTestObject->bFsmIsValidationComplete( nullptr ) );
}

/// Description:
///    Call bFsmIsCanceled and vFsmCancelValidation and test that it delivers correct results dependent on vFsmCancelValidation functions are called before.
///
/// Expected result:
///    Functions deliver correct result (initially FALSE, later also TRUE).
TEST_F( UTSessionBodyUDS, test_bFsmIsCanceled )
{
   EXPECT_FALSE( m_pTestObject->bFsmIsCanceled( nullptr ) );

   // after call of cancelValidation function bFsmIsCanceled delivers true
   m_pTestObject->vFsmCancelValidation( nullptr );

   EXPECT_TRUE( m_pTestObject->bFsmIsCanceled( nullptr ) );
}

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTSessionBodyUDS, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   m_pTestObject->vFsmStartPostProcessing( nullptr );
   m_pTestObject->vFsmPostProcessingTimeout( nullptr );
   m_pTestObject->vFsmDispatchInternalMsg( nullptr );
   m_pTestObject->vFsmConfirmationReceived( nullptr );
   m_pTestObject->vFsmStartConfirmationTimer( nullptr );
   m_pTestObject->vFsmStopConfirmationTimer( nullptr );
   m_pTestObject->vFsmPrepareProcessing( nullptr );
   m_pTestObject->vFsmCleanupProcessing( nullptr );
   m_pTestObject->vFsmStartProcessingTimer( nullptr );
   m_pTestObject->vFsmStopProcessingTimer( nullptr );
   m_pTestObject->vFsmStartProcessing( nullptr );
   m_pTestObject->vFsmIgnoreRequest( nullptr );
   m_pTestObject->vFsmResetRx( nullptr );
   m_pTestObject->vFsmStartTests( nullptr );
   m_pTestObject->vFsmAdoptRequest( nullptr );
   m_pTestObject->vFsmStartNextValidation( nullptr );
   m_pTestObject->vFsmHandleValidationFailure( nullptr );
   m_pTestObject->vFsmFinalizeValidation( nullptr );
   m_pTestObject->vFsmConfirmationFailed( nullptr );
   m_pTestObject->vFsmSetDiagActive( nullptr );
   m_pTestObject->vFsmSetDiagInactive( nullptr );
   m_pTestObject->vFsmStartPostProcessingTimer( nullptr );
   m_pTestObject->vFsmStopPostProcessingTimer( nullptr );
}

TEST_F( UTSessionBodyUDS, test_deleteEvents )
{
   m_pTestObject->deleteEvents();
}

#if 0
// TODO: This test asserts, because m_diagMsgBuffer_p is nullptr. It needs to be set before calling bFsmIsServiceInternal, but this is not so easy.
/// Description:
///    Call bFsmIsServiceInternal and test that it delivers correct results dependent on whether vInit is called before or not.
///
/// Expected result:
///    Function delivers correct result.
TEST_F( UTSessionBodyUDS, test_bFsmIsServiceInternal )
{
//    std::vector<uint8_t>       l_ByteBuffer;
//    TestMessageBuffer          l_MsgBuffer(l_ByteBuffer, nullptr);
//    EventReqRx l_oEv(&l_MsgBuffer);
//
//    EXPECT_EQ(DIA_FAILED, mTestObject->setDiagnosisMessageBuffer(l_oEv));
//
   EXPECT_FALSE( m_pTestObject->bFsmIsServiceInternal( nullptr ) );
   m_pTestObject->vInit();
   EXPECT_FALSE( m_pTestObject->bFsmIsServiceInternal( nullptr ) );
}
#endif

/// Description:
///    Coverage of vAcceptEvent().
///
/// Expected result:
///    This test case for the coverage of the vAcceptEvent.
TEST_F( UTSessionBodyUDS, vAcceptEvent_with_Event )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();

   dia_EngineUdsFSM::dia_MockFsm* pMockFsm { new dia_EngineUdsFSM::dia_MockFsm() };
   dia_EngineUdsFSM::Fsm*         currentFsm { m_pTestObject->getFsm() };

   m_pTestObject->setFsm( pMockFsm );
   EXPECT_CALL( *pMockFsm, acceptEvent( Matcher<dia_EngineUdsFSM::FsmEvent>( dia_EngineUdsFSM::evCancellationConfirmed ), _ ) ).Times( 1 );
   EXPECT_CALL( *pMockFsm, getStateName() ).Times( 2 ).WillRepeatedly( Return( "Idle" ) );

   auto pEvent = new ukernel::Event( ukernel::event::enEvIdCancellationConfirmed );

   m_pTestObject->vAcceptEvent( *pEvent );

   m_pTestObject->setFsm( currentFsm );
   delete pMockFsm;
   pMockFsm = nullptr;

   delete pEvent;
   pEvent = nullptr;
}

#if 0
/// Description:
///    Coverage of vFsmRequestProcessed().
///
/// Expected result:
///    This test case for the coverage of the vAcceptEvent.
///
/// This test causes Memory fault when call ukernel::event::getEventName( eventId ) at vAcceptEvent().
/// The argument for Event() is a invalid value.
/// ukernel::event::enNumberOfEvents is a value outside the range of ukernel::event::eventNames table
TEST_F( UTSessionBodyUDS, vAcceptEvent_with_Invalid_EventID )
{
   m_pTestObject->vInit();

   dia_EngineUdsFSM::dia_MockFsm* pMockFsm { new dia_EngineUdsFSM::dia_MockFsm() };
   dia_EngineUdsFSM::Fsm*         currentFsm { m_pTestObject->getFsm() };

   m_pTestObject->setFsm( pMockFsm );
   EXPECT_CALL( *pMockFsm, acceptEvent( Matcher<dia_EngineUdsFSM::FsmEvent>( dia_EngineUdsFSM::evCancellationConfirmed ), _ ) ).Times( 1 );
   EXPECT_CALL( *pMockFsm, getStateName() ).Times( 2 ).WillRepeatedly( Return( "Idle" ) );

   auto pEvent = new ukernel::Event( ukernel::event::enNumberOfEvents );

   m_pTestObject->vAcceptEvent( *pEvent );

   m_pTestObject->setFsm( currentFsm );
   delete pMockFsm;
   pMockFsm = nullptr;

   delete pEvent;
   pEvent = nullptr;
}
#endif

/// Description:
///    Coverage of vAcceptEvent().
///
/// Expected result:
///    This test case for the coverage of the vAcceptEvent.
TEST_F( UTSessionBodyUDS, vAcceptEvent_with_Event_StateName_is_nullptr )
{
   m_pTestObject->setEngine( &m_MockEngineServer );
   m_pTestObject->vInit();

   dia_EngineUdsFSM::dia_MockFsm* pMockFsm { new dia_EngineUdsFSM::dia_MockFsm() };
   dia_EngineUdsFSM::Fsm*         currentFsm { m_pTestObject->getFsm() };

   m_pTestObject->setFsm( pMockFsm );
   EXPECT_CALL( *pMockFsm, acceptEvent( Matcher<dia_EngineUdsFSM::FsmEvent>( dia_EngineUdsFSM::evCancellationConfirmed ), _ ) ).Times( 1 );
   EXPECT_CALL( *pMockFsm, getStateName() ).Times( 2 ).WillRepeatedly( Return( nullptr ) );

   auto pEvent = new ukernel::Event( ukernel::event::enEvIdCancellationConfirmed );

   m_pTestObject->vAcceptEvent( *pEvent );

   m_pTestObject->setFsm( currentFsm );
   delete pMockFsm;
   pMockFsm = nullptr;

   delete pEvent;
   pEvent = nullptr;
}

/// Description:
///    Coverage of vAcceptEvent().
///
/// Expected result:
///    This test case for the coverage of the vAcceptEvent.
TEST_F( UTSessionBodyUDS, vAcceptEvent_with_Event_Fsm_is_nullptr )
{
   auto pEvent = new ukernel::Event( ukernel::event::enEvIdCancellationConfirmed );

   m_pTestObject->vAcceptEvent( *pEvent );

   delete pEvent;
   pEvent = nullptr;
}

} // namespace engine

} // namespace dia
