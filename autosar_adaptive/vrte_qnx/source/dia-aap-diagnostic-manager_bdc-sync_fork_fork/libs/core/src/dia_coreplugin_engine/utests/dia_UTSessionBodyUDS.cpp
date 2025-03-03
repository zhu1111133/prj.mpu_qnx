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
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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
#include "dia_MockConversation.h"
#include "dia_MockConversationManager.h"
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

   bool bFsmIsConversationValid( void* pArg ) override
   {
      return EngineBodyUDS::bFsmIsConversationValid( pArg );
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
        m_mockEngineServer( "MyMockEngineServer", m_mockEngineServerConfiguration )
   {
   }

   tDiaResult fakeQueryEngineServer( UID uid, EngineServer** engine );
   SessionController* fakeGetSessionController() const;

protected:
   void SetUp() override;
   void TearDown() override;

   static bool setQueryEngineServerFailed;
   static bool setQueryEngineServerSetNullptr;

   EngineBodyUDSAdapter* m_testObject_p { nullptr };

   MockEngineServerConfiguration m_mockEngineServerConfiguration;
   dia_MockEngineServer          m_mockEngineServer;
   MockEngineManager*            m_mockEngineManager_p { nullptr };
   dia_MockSessionController*    m_mockSessionController_p { nullptr };
   MockServiceDispatcher*        m_mockServiceDispatcher_p { nullptr };
   dia_MockServiceHandler*       m_mockServiceHandler_p { nullptr };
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
   MockEngineManager::s_settings.m_preventSingletonCreation = false;

   m_testObject_p = (EngineBodyUDSAdapter*) EngineBodyUDS::getInstance();
   ASSERT_NE( nullptr, m_testObject_p );
   m_mockEngineManager_p = static_cast<MockEngineManager*>( getInstanceOfEngineManager() );
   ASSERT_NE( nullptr, m_mockEngineManager_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineServer( testing::An<uint32_t>(), testing::An<EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTSessionBodyUDS::fakeQueryEngineServer ) );
   EXPECT_CALL( m_mockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &UTSessionBodyUDS::fakeGetSessionController ) );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngine( testing::An<UID>(), testing::An<Engine**>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   std::vector<uint8_t>        supportedSessions       = { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };
   t_SessionTimingParameterMap sessionTimingParameters =
   {
      { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT,     SessionTimingParameter( 50, 5000, 10, 500 ) },
      { defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, SessionTimingParameter( 50, 5000, 10, 500 ) },
      { defsUds::DIA_C_U8_UDS_SESSION_EXTENDED,    SessionTimingParameter( 50, 5000, 10, 500 ) }
   };

   m_mockEngineServerConfiguration.loadSessions( supportedSessions );
   m_mockSessionController_p = new dia_MockSessionController( m_mockEngineServer );
   ASSERT_NE( nullptr, m_mockSessionController_p );
   EXPECT_CALL( *m_mockSessionController_p, addListener( testing::An<ISessionListener*>() ) ).Times( testing::AtLeast( 0 ) );
   tDiaResult result { m_mockSessionController_p->loadSessions( supportedSessions, sessionTimingParameters ) };

   EXPECT_EQ( DIA_SUCCESS, result );

   m_mockServiceDispatcher_p = new MockServiceDispatcher();
   ASSERT_NE( nullptr, m_mockServiceDispatcher_p );

   m_mockServiceHandler_p = new dia_MockServiceHandler();
   ASSERT_NE( nullptr, m_mockServiceHandler_p );

   // specify expect calls
   EXPECT_CALL( m_mockEngineServer, getDispatcher() ).WillRepeatedly( Return( m_mockServiceDispatcher_p ) );
   EXPECT_CALL( *m_mockServiceDispatcher_p, getServiceHandler( nullptr ) ).WillRepeatedly( Return( m_mockServiceHandler_p ) );

   // switch off Manufacture and Supplier check per default. If you want to write tests with this feature, you have to enable it into the UT.
   m_mockEngineServerConfiguration.mock_disableManufacturerSupplierConfiguration();
}

// ------------------------------------------------------------------------------------------------

/*!
 *
 * tear down unit test
 *
 * \ingroup    SessionBodyUDS
 *
 */
void UTSessionBodyUDS::TearDown()
{
   delete m_mockServiceHandler_p;
   m_mockServiceHandler_p = nullptr;

   delete m_mockServiceDispatcher_p;
   m_mockServiceDispatcher_p = nullptr;

   delete m_mockSessionController_p;
   m_mockSessionController_p = nullptr;

   releaseInstanceOfEngineManager();

   EngineBodyUDS::deleteInstance();
   m_testObject_p = nullptr;

   MockEngineManager::s_settings.m_preventSingletonCreation = false;
}

// ------------------------------------------------------------------------------------------------

/*!
 *
 * method for invoking method queryEngineServer() of MockEngineManager
 *
 * \param[in]  uid
 *                unused
 *
 * \param[out] EngineServer** engine
 *                will be filled with a pointer to m_mockEngineServer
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
      *engine = &m_mockEngineServer;
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

/*!
 *
 * method for invoking method getSessionController() of dia_MockEngineServer
 *
 * \return     returns a pointer to m_mockSessionController_p
 *
 */
SessionController* UTSessionBodyUDS::fakeGetSessionController() const
{
   DIA_TR_SCOPE();

   return m_mockSessionController_p;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test the getter and setter for validationComplete
///
/// Expected result:
///    Values which have been set before are returned by get function.
TEST_F( UTSessionBodyUDS, test_validationComplete )
{
   m_testObject_p->setIsRequestValidationComplete( true );
   EXPECT_TRUE( m_testObject_p->getIsRequestValidationComplete() );
   m_testObject_p->setIsRequestValidationComplete( false );
   EXPECT_FALSE( m_testObject_p->getIsRequestValidationComplete() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test that double deletion works (second deletion is done in tearDown function.
///
/// Expected result:
///    Deleting twice does not harm.
TEST_F( UTSessionBodyUDS, test_doubleDelete )
{
   m_testObject_p->vInit();
   EngineBodyUDS::deleteInstance();
   m_testObject_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test bFsmIsServiceInternal (bad case, no session set)
///
/// Expected result:
///    Returns false, error message occurred (check manually)
TEST_F( UTSessionBodyUDS, test_bFsmIsServiceInternal_BadCase )
{
   EXPECT_FALSE( m_testObject_p->bFsmIsServiceInternal( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmPrepareProcessing (bad case, session not set)
///
/// Expected result:
///    No crash, test is for coverage
TEST_F( UTSessionBodyUDS, test_vFsmPrepareProcessing_BadCase_NoSession )
{
   m_testObject_p->vFsmPrepareProcessing( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmPrepareProcessing
///
/// Expected result:
///    No crash, test is for coverage
TEST_F( UTSessionBodyUDS, test_vFsmPrepareProcessing )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vFsmPrepareProcessing( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmCleanupProcessing (bad case, session not set)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmCleanupProcessing_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmCleanupProcessing( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmCleanupProcessing (bad case, no engine manager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmCleanupProcessing_BadCase_NoInstanceOfEngineManager )
{
   m_testObject_p->vInit();
   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   m_testObject_p->vFsmCleanupProcessing( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmCleanupProcessing (good case)
///
/// Expected result:
///    Call of resetServiceHandler() from ServiceDispatcher
TEST_F( UTSessionBodyUDS, test_vFsmCleanupProcessing )
{
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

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
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   EXPECT_CALL( *m_mockServiceDispatcher_p, resetServiceHandler() ).WillOnce( Return( DIA_SUCCESS ) );
   m_testObject_p->vFsmCleanupProcessing( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmStartProcessingTimer (bad case, session not set)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartProcessingTimer_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmStartProcessingTimer( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmStartProcessingTimer (bad case, no EngineManager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartProcessingTimer_BadCase_NoInstanceOfEngineManager )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   m_testObject_p->vFsmStartProcessingTimer( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmStartProcessing (bad case, session not set)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartProcessing_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmStartProcessing( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmStartProcessing (bad case, no EngineManager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartProcessing_BadCase_NoInstanceOfEngineManager )
{
   m_testObject_p->vInit();
   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   m_testObject_p->vFsmStartProcessing( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmProcessingTimeout
///
/// Expected result:
///    Check if vOnTimeout of ServiceHandler will be called.
TEST_F( UTSessionBodyUDS, test_vFsmProcessingTimeout )
{
   // init test object
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   const uint8_t                      byteBuffer[2U] { 0x10U, 0x03U };
   dia::engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );

   EXPECT_CALL( *m_mockServiceHandler_p, vOnTimeout() ).Times( 1 );

   // call to be tested method
   m_testObject_p->vFsmProcessingTimeout( nullptr );

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSessionBodyUDS, test_vFsmStartProcessingTimer )
{
   // init test object
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   EXPECT_CALL( *m_mockServiceHandler_p, getProcessingTimeoutValue() ).Times( 1 );

   // call to be tested method
   m_testObject_p->vFsmStartProcessingTimer( nullptr );

   delete mockEngineUds_p;
   mockEngineUds_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSessionBodyUDS, vFsmPostProcessingTimeout_validDiagMsgBuffer )
{
   // init test object
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   const uint8_t                      byteBuffer[2U] { 0x10U, 0x03U };
   dia::engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );

   // call to be tested method
   m_testObject_p->vFsmPostProcessingTimeout( nullptr );

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );
   delete mockEngineUds_p;
   mockEngineUds_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSessionBodyUDS, vFsmConfirmationTimeout_validDiagMsgBuffer_WithNRC )
{
   // init test object
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   const uint8_t                      byteBuffer[2U] { defsUds::DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, 0x03U };
   dia::engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );

   // call to be tested method
   m_testObject_p->vFsmConfirmationTimeout( nullptr );

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );
   delete mockEngineUds_p;
   mockEngineUds_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSessionBodyUDS, test_vFsmStartProcessing_validDispatcher )
{
   // init test object
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   m_testObject_p->setup();

   // call to be tested method
   m_testObject_p->vFsmStartProcessing( nullptr );
   delete mockEngineUds_p;
   mockEngineUds_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSessionBodyUDS, test_vFsmStartPostProcessing_validDispatcher )
{
   // init test object
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   m_testObject_p->setup();

   // call to be tested method
   m_testObject_p->vFsmStartPostProcessing( nullptr );
   delete mockEngineUds_p;
   mockEngineUds_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSessionBodyUDS, test_vFsmFinalizeValidation_validDispatcher )
{
   // init test object
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   m_testObject_p->setup();

   // call to be tested method
   m_testObject_p->vFsmFinalizeValidation( nullptr );
   delete mockEngineUds_p;
   mockEngineUds_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmProcessingTimeout (bad case, session not set)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmProcessingTimeout_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmProcessingTimeout( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmProcessingTimeout (bad case, no engine manager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmProcessingTimeout_BadCase_NoEngineManager )
{
   m_testObject_p->vInit();
   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   m_testObject_p->vFsmProcessingTimeout( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmInitRx (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmInitRx_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmInitRx( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmCancelValidation (bad case, no session)
///
/// Expected result:
///    m_IsCanceled is true.
TEST_F( UTSessionBodyUDS, test_vFsmCancelValidation )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vFsmCancelValidation( nullptr );

   EXPECT_TRUE( m_testObject_p->m_isCanceled );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmNopAction
///
/// Expected result:
///    Test is for coverage.
TEST_F( UTSessionBodyUDS, test_vFsmNopAction )
{
   m_testObject_p->vFsmNopAction( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmFinalizeValidation (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmFinalizeValidation_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmFinalizeValidation( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmFinalizeValidation (bad case, no engine manager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmFinalizeValidation_BadCase_NoEngineManager )
{
   m_testObject_p->vInit();
   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   m_testObject_p->vFsmFinalizeValidation( nullptr );
}

// ------------------------------------------------------------------------------------------------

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

   EXPECT_CALL( *m_mockEngineManager_p, queryEngine( testing::An<UID>(), testing::An<Engine**>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_testObject_p->vInit();
   //MessageValidator::m_ValidationResult = DIA_FAILED;
   m_testObject_p->vFsmFinalizeValidation( nullptr );

   releaseInstanceOfNRCGenerator( DIA_SUCCESS );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmValidationTimeout (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmValidationTimeout_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmValidationTimeout( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmValidationTimeout
///
/// Expected result:
///    Expect call of setConfirmationStatusType with argument EN_RES_NO_PROCESSING
TEST_F( UTSessionBodyUDS, test_vFsmValidationTimeout )
{
   // init test object
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   const uint8_t                      byteBuffer[2U] { 0x10U, 0x03U };
   dia::engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );


   // call to be tested method
   EXPECT_CALL( *mockDiagMsgBuffer_p, setConfirmationStatusType( MessageBufferUDS::enConfirmationStatusType::EN_RES_NO_PROCESSING ) ).Times( 1 );
   m_testObject_p->vFsmValidationTimeout( nullptr );

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmStartValidationTimer (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartValidationTimer_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmStartValidationTimer( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmStartValidationTimer
///
/// Expected result:
///    Coverage, no crash.
TEST_F( UTSessionBodyUDS, test_vFsmStartValidationTimer )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   // prepare session
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   const uint8_t                      byteBuffer[2U] { 0x10U, 0x03U };
   dia::engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );

   // call test method
   // future extension: find better criterion for checking the result
   // Access to mpSession->m_timer cannot be checked because it is not mockable.
   m_testObject_p->vFsmStartValidationTimer( nullptr );

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmStopValidationTimer (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStopValidationTimer_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmStopValidationTimer( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmStopValidationTimer
///
/// Expected result:
///    No crash, Coverage
TEST_F( UTSessionBodyUDS, test_vFsmStopValidationTimer )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vFsmStopValidationTimer( nullptr );
   // future extension: find better criterion for checking the result
   // Access to mpSession->m_timer cannot be checked because it is not mockable.
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmSendResponse (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmSendResponse_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmSendResponse( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmConfirmationReceived (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmConfirmationReceived_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmConfirmationReceived( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmConfirmationReceived
///
/// Expected result:
///    no crash, coverage
TEST_F( UTSessionBodyUDS, DISABLED_test_vFsmConfirmationReceived )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vFsmConfirmationReceived( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmConfirmationTimeout (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmConfirmationTimeout_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmConfirmationTimeout( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test vFsmConfirmationTimeout
///
/// Expected result:
///    Emit event, setConfirmationStatusType
TEST_F( UTSessionBodyUDS, test_vFsmConfirmationTimeout )
{
   // int test object
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   const uint8_t                      byteBuffer[2U] { 0x10U, 0x03U };
   dia::engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );

   // call to be tested method
   EXPECT_CALL( *mockEngineUds_p, vEmit( testing::An<dia::ukernel::Event*>() ) ).Times( 1 );
   EXPECT_CALL( *mockDiagMsgBuffer_p, setConfirmationStatusType( testing::An<MessageBufferUDS::enConfirmationStatusType>() ) );
   m_testObject_p->vFsmConfirmationTimeout( nullptr );

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );

   delete mockEngineUds_p;
   mockEngineUds_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmStartPostProcessing (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartPostProcessing_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmStartPostProcessing( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmStartPostProcessing (bad case, no engine manager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmStartPostProcessing_BadCase_NoEngineManager )
{
   m_testObject_p->vInit();
   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   m_testObject_p->vFsmStartPostProcessing( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmCancelProcessing
///
/// Expected result:
///    Test vOnCancel() is called once.
TEST_F( UTSessionBodyUDS, test_vFsmCancelProcessing_success )
{
   uint16_t const                        testerAddress { 0x767U };
   std::shared_ptr<ukernel::EventCancel> eventCancel_sp { std::make_shared<ukernel::EventCancel>( testerAddress ) };
   std::shared_ptr<dia_MockEngineUds>    mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this, mockEngineUds_sp]( dia::UID, EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_sp.get();

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   std::vector<uint8_t>              byteBuffer { 0x10U, 0x03U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( byteBuffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );
   MockMessageBufferUDS* mockDiagMsgBuffer_p { new MockMessageBufferUDS( msg_sp ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   mockEngineUds_sp->setDiagMsgBuffer( mockDiagMsgBuffer_p );

   EXPECT_CALL( *m_mockServiceHandler_p, vOnCancel() ).Times( 1U );

   // call tested method
   m_testObject_p->vFsmCancelProcessing( static_cast<void*>( eventCancel_sp.get() ) );

   // cleanup
   mockEngineUds_sp->setDiagMsgBuffer( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmCancelProcessing (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmCancelProcessing_BadCase_NoSession )
{
   std::shared_ptr<ukernel::EventCancel> eventCancel_sp { std::make_shared<ukernel::EventCancel>( 0x767U ) };

   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();

   m_testObject_p->m_isCanceled = false;

   // call tested method
   m_testObject_p->vFsmCancelProcessing( static_cast<void*>( eventCancel_sp.get() ) );

   EXPECT_FALSE( m_testObject_p->m_isCanceled );
   EXPECT_CALL( *m_mockServiceHandler_p, vOnCancel() ).Times( 0U );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmCancelProcessing when a wrong eventId is received.
///
/// Expected result:
///    Nothing should be done, cancel is skipped.
TEST_F( UTSessionBodyUDS, test_vFsmCancelProcessing_wrong_eventId )
{
   std::shared_ptr<dia_MockEngineUds> mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this, mockEngineUds_sp]( dia::UID, EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_sp.get();

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   std::shared_ptr<ukernel::EventConfTxOk> eventConfTxOk_sp { std::make_shared<ukernel::EventConfTxOk>() };

   m_testObject_p->m_isCanceled = false;

   // call tested method
   m_testObject_p->vFsmCancelProcessing( static_cast<void*>( eventConfTxOk_sp.get() ) );

   EXPECT_FALSE( m_testObject_p->m_isCanceled );
   EXPECT_CALL( *m_mockServiceHandler_p, vOnCancel() ).Times( 0U );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmCancelProcessing when the incoming event is associated with a different tester
///    than the active one.
///
/// Expected result:
///    Nothing should be done, cancel is skipped.
TEST_F( UTSessionBodyUDS, test_vFsmCancelProcessing_different_testerAddress )
{
   std::shared_ptr<ukernel::EventCancel> eventCancel_sp { std::make_shared<ukernel::EventCancel>( 0x767U ) };
   std::shared_ptr<dia_MockEngineUds>    mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this, mockEngineUds_sp]( dia::UID, EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_sp.get();

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   std::vector<uint8_t>              byteBuffer { 0x10U, 0x03U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( byteBuffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x787U );

   MockMessageBufferUDS* mockDiagMsgBuffer_p { new MockMessageBufferUDS( msg_sp ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );

   mockEngineUds_sp->setDiagMsgBuffer( mockDiagMsgBuffer_p );

   EXPECT_CALL( *m_mockServiceHandler_p, vOnCancel() ).Times( 0U );

   // call tested method
   m_testObject_p->vFsmCancelProcessing( static_cast<void*>( eventCancel_sp.get() ) );

   // cleanup
   mockEngineUds_sp->setDiagMsgBuffer( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmCancelProcessing when serviceHandler is nullptr.
///
/// Expected result:
///    Nothing should be done, cancel is skipped.
TEST_F( UTSessionBodyUDS, test_vFsmCancelProcessing_serviceHandler_nullptr )
{
   uint16_t const                        testerAddress { 0x767U };
   std::shared_ptr<ukernel::EventCancel> eventCancel_sp { std::make_shared<ukernel::EventCancel>( testerAddress ) };
   std::shared_ptr<dia_MockEngineUds>    mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this, mockEngineUds_sp]( dia::UID, EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_sp.get();

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( nullptr );
   m_testObject_p->vInit();

   std::vector<uint8_t>              byteBuffer { 0x10U, 0x03U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( byteBuffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   MockMessageBufferUDS* mockDiagMsgBuffer_p { new MockMessageBufferUDS( msg_sp ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );

   mockEngineUds_sp->setDiagMsgBuffer( mockDiagMsgBuffer_p );

   m_testObject_p->m_isCanceled = false;

   // call tested method
   m_testObject_p->vFsmCancelProcessing( static_cast<void*>( eventCancel_sp.get() ) );

   EXPECT_TRUE( m_testObject_p->m_isCanceled );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vInit (bad case, no engine manager)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vInit_NoEngineManager )
{
   bool const origPreventSingletonCreation { MockEngineManager::s_settings.m_preventSingletonCreation };

   MockEngineManager::s_settings.m_preventSingletonCreation = true;

   m_testObject_p->vInit();

   MockEngineManager::s_settings.m_preventSingletonCreation = origPreventSingletonCreation;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmAdoptRequest (bad case, no argument)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmAdoptRequest_BadCase_NoArg )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vFsmAdoptRequest( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmAdoptRequest (bad case, no session)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmAdoptRequest_BadCase_NoSession )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vInvalidate_mpSession();
   m_testObject_p->vFsmAdoptRequest( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmValidationComplete (bad case, MessageValidator failed)
///
/// Expected result:
///    No crash. Test is for coverage of bad cases.
TEST_F( UTSessionBodyUDS, test_vFsmValidationComplete_BadCase_MessageValidatorFailed )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   m_testObject_p->vFsmValidationComplete( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test vFsmStartConfirmationTimer
///
/// Expected result:
///    Coverage
TEST_F( UTSessionBodyUDS, test_vFsmStartConfirmationTimer )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();
   EXPECT_CALL( *m_mockEngineManager_p, queryEngine( testing::An<UID>(), testing::An<Engine**>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_testObject_p->vFsmStartConfirmationTimer( nullptr );
   // future extension: find better criterion for checking the result
   // Access to mpSession->m_timer cannot be checked because it is not mockable.
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test bFsmIsServiceInternal (good case)
///
/// Expected result:
///    isRequestInternal() of DiagMsgBuffer was called.
TEST_F( UTSessionBodyUDS, test_bFsmIsServiceInternal_GoodCase )
{
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   const uint8_t                      byteBuffer[2U] { 0x10U, 0x03U };
   dia::engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );

   // call to be tested method
   EXPECT_CALL( *mockDiagMsgBuffer_p, isRequestInternal() ).Times( 1 );
   m_testObject_p->bFsmIsServiceInternal( nullptr );

   // cleanup
   mockEngineUds_p->setDiagMsgBuffer( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call bFsmIsServiceAccepted and bFsmIsValidationComplete and test that it delivers correct results dependent on which functions are called before.
///
/// Expected result:
///    Functions deliver correct result (initially FALSE, later also TRUE).
TEST_F( UTSessionBodyUDS, test_bFsmIsServiceAccepted_and_bFsmIsValidationComplete )
{
   EXPECT_FALSE( m_testObject_p->bFsmIsServiceAccepted( nullptr ) );
   EXPECT_FALSE( m_testObject_p->bFsmIsValidationComplete( nullptr ) );

   // after call of init function bFsmIsServiceAccepted delivers false again
   m_testObject_p->vFsmInitValidation( nullptr );

   EXPECT_FALSE( m_testObject_p->bFsmIsServiceAccepted( nullptr ) );
   EXPECT_FALSE( m_testObject_p->bFsmIsValidationComplete( nullptr ) );

   m_testObject_p->vFsmValidationComplete( nullptr );

   EXPECT_TRUE( m_testObject_p->bFsmIsServiceAccepted( nullptr ) );

   m_testObject_p->setIsRequestValidationComplete( true );
   EXPECT_TRUE( m_testObject_p->bFsmIsValidationComplete( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call bFsmIsCanceled and vFsmCancelValidation and test that it delivers correct results dependent on vFsmCancelValidation functions are called before.
///
/// Expected result:
///    Functions deliver correct result (initially FALSE, later also TRUE).
TEST_F( UTSessionBodyUDS, test_bFsmIsCanceled )
{
   EXPECT_FALSE( m_testObject_p->bFsmIsCanceled( nullptr ) );

   // after call of cancelValidation function bFsmIsCanceled delivers true
   m_testObject_p->vFsmCancelValidation( nullptr );

   EXPECT_TRUE( m_testObject_p->bFsmIsCanceled( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Verify bFsmIsConversationValid() returns false when a nullptr argument is provided.
///
/// Expected result:
///    Returns false.
TEST_F( UTSessionBodyUDS, test_bFsmIsConversationValid_pArg_nullptr )
{
   // call tested method
   EXPECT_FALSE( m_testObject_p->bFsmIsConversationValid( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Verify bFsmIsConversationValid() returns false when engine uds is nullptr.
///
/// Expected result:
///    Returns false.
TEST_F( UTSessionBodyUDS, test_bFsmIsConversationValid_engineUds_nullptr )
{
   std::vector<uint8_t> byteBuffer { 0x10U, 0x03U };

   std::shared_ptr<MockMessageBufferUDS> mockDiagMsgBuffer_sp { std::make_shared<MockMessageBufferUDS>( byteBuffer, nullptr ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_sp );

   std::shared_ptr<EventReqRx> eventReqRx_sp { std::make_shared<EventReqRx>( mockDiagMsgBuffer_sp.get() ) };

   m_testObject_p->vInvalidate_mpSession();

   // call tested method
   EXPECT_FALSE( m_testObject_p->bFsmIsConversationValid( static_cast<void*>( eventReqRx_sp.get() ) ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Verify bFsmIsConversationValid() returns false when an invalid event is provided.
///
/// Expected result:
///    Returns false.
TEST_F( UTSessionBodyUDS, test_bFsmIsConversationValid_invalidEvent )
{
   std::shared_ptr<dia_MockEngineUds> mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this, mockEngineUds_sp]( dia::UID, EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_sp.get();

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   std::shared_ptr<ukernel::EventConfTxOk> eventConfTxOk_sp { std::make_shared<ukernel::EventConfTxOk>() };

   // call tested method
   EXPECT_FALSE( m_testObject_p->bFsmIsConversationValid( static_cast<void*>( eventConfTxOk_sp.get() ) ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Verify bFsmIsConversationValid() returns false when EventReqRx carries a nullptr buffer.
///
/// Expected result:
///    Returns false.
TEST_F( UTSessionBodyUDS, test_bFsmIsConversationValid_eventReqRx_msgBuffer_nullptr )
{
   std::shared_ptr<dia_MockEngineUds> mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this, mockEngineUds_sp]( dia::UID, EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_sp.get();

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   std::shared_ptr<EventReqRx> eventReqRx_sp { std::make_shared<EventReqRx>( nullptr ) };

   // call tested method
   EXPECT_FALSE( m_testObject_p->bFsmIsConversationValid( static_cast<void*>( eventReqRx_sp.get() ) ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Verify bFsmIsConversationValid() returns true when an internal message is received.
///
/// Expected result:
///    Returns true.
TEST_F( UTSessionBodyUDS, test_bFsmIsConversationValid_internalMsg )
{
   std::shared_ptr<dia_MockEngineUds> mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this, mockEngineUds_sp]( dia::UID, EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_sp.get();

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   std::vector<uint8_t>                  byteBuffer { 0x10U, 0x03U };
   std::shared_ptr<MockMessageBufferUDS> mockDiagMsgBuffer_sp { std::make_shared<MockMessageBufferUDS>( byteBuffer, nullptr ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_sp );

   mockDiagMsgBuffer_sp->setIsInternal( true );

   std::shared_ptr<EventReqRx> eventReqRx_sp { std::make_shared<EventReqRx>( mockDiagMsgBuffer_sp.get() ) };

   // call tested method
   EXPECT_TRUE( m_testObject_p->bFsmIsConversationValid( static_cast<void*>( eventReqRx_sp.get() ) ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Verify bFsmIsConversationValid() returns false when conversation manager is nullptr.
///
/// Expected result:
///    Returns false.
TEST_F( UTSessionBodyUDS, test_bFsmIsConversationValid_conversationMngr_nullptr )
{
   std::shared_ptr<dia_MockEngineUds> mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   mockEngineUds_sp->setConversationManager( nullptr );

   ASSERT_NE( nullptr, mockEngineUds_sp );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this, mockEngineUds_sp]( dia::UID, EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_sp.get();

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   std::vector<uint8_t>                  byteBuffer { 0x10U, 0x03U };
   std::shared_ptr<MockMessageBufferUDS> mockDiagMsgBuffer_sp { std::make_shared<MockMessageBufferUDS>( byteBuffer, nullptr ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_sp );

   std::shared_ptr<EventReqRx> eventReqRx_sp { std::make_shared<EventReqRx>( mockDiagMsgBuffer_sp.get() ) };

   // call tested method
   EXPECT_FALSE( m_testObject_p->bFsmIsConversationValid( static_cast<void*>( eventReqRx_sp.get() ) ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Verify bFsmIsConversationValid() returns the value provided by ConversationManager.
///
/// Expected result:
///    Returns true.
TEST_F( UTSessionBodyUDS, test_bFsmIsConversationValid_conversationMngr_success )
{
   uint16_t const testerAddress { 0x787U };

   std::shared_ptr<MockConversation>        mockConversation_sp { std::make_shared<MockConversation>() };
   std::shared_ptr<MockConversationManager> mockConversationManager_sp { std::make_shared<MockConversationManager>() };
   std::shared_ptr<dia_MockEngineUds>       mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockConversation_sp );
   ASSERT_NE( nullptr, mockConversationManager_sp );
   ASSERT_NE( nullptr, mockEngineUds_sp );

   mockConversation_sp->mock_setActivityStatus( true );
   mockConversation_sp->mock_setTesterAddress( testerAddress );
   ASSERT_EQ( testerAddress, mockConversation_sp->mock_getTesterAddress() );

   mockConversationManager_sp->mock_setConversation( mockConversation_sp );
   mockEngineUds_sp->setConversationManager( std::static_pointer_cast<ConversationManager>( mockConversationManager_sp ) );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1U )
   .WillOnce( [this, mockEngineUds_sp]( dia::UID, EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_sp.get();

            return DIA_SUCCESS;
         } );
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   std::vector<uint8_t>              byteBuffer { 0x10U, 0x03U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( byteBuffer ) ) };

   msg_sp->setInternal( false );
   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   std::shared_ptr<MockMessageBufferUDS> mockDiagMsgBuffer_sp { std::make_shared<MockMessageBufferUDS>( msg_sp ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_sp );

   std::shared_ptr<EventReqRx> eventReqRx_sp { std::make_shared<EventReqRx>( mockDiagMsgBuffer_sp.get() ) };

   // call tested method
   EXPECT_TRUE( m_testObject_p->bFsmIsConversationValid( static_cast<void*>( eventReqRx_sp.get() ) ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTSessionBodyUDS, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   m_testObject_p->vFsmStartPostProcessing( nullptr );
   m_testObject_p->vFsmPostProcessingTimeout( nullptr );
   m_testObject_p->vFsmDispatchInternalMsg( nullptr );
   m_testObject_p->vFsmConfirmationReceived( nullptr );
   m_testObject_p->vFsmStartConfirmationTimer( nullptr );
   m_testObject_p->vFsmStopConfirmationTimer( nullptr );
   m_testObject_p->vFsmPrepareProcessing( nullptr );
   m_testObject_p->vFsmCleanupProcessing( nullptr );
   m_testObject_p->vFsmStartProcessingTimer( nullptr );
   m_testObject_p->vFsmStopProcessingTimer( nullptr );
   m_testObject_p->vFsmStartProcessing( nullptr );
   m_testObject_p->vFsmIgnoreRequest( nullptr );
   m_testObject_p->vFsmResetRx( nullptr );
   m_testObject_p->vFsmStartTests( nullptr );
   m_testObject_p->vFsmAdoptRequest( nullptr );
   m_testObject_p->vFsmStartNextValidation( nullptr );
   m_testObject_p->vFsmHandleValidationFailure( nullptr );
   m_testObject_p->vFsmFinalizeValidation( nullptr );
   m_testObject_p->vFsmConfirmationFailed( nullptr );
   m_testObject_p->vFsmSetDiagActive( nullptr );
   m_testObject_p->vFsmSetDiagInactive( nullptr );
   m_testObject_p->vFsmStartPostProcessingTimer( nullptr );
   m_testObject_p->vFsmStopPostProcessingTimer( nullptr );
   m_testObject_p->vFsmCancelProcessing( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSessionBodyUDS, test_deleteEvents )
{
   m_testObject_p->deleteEvents();
}

// ------------------------------------------------------------------------------------------------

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
   EXPECT_FALSE( m_testObject_p->bFsmIsServiceInternal( nullptr ) );
   m_testObject_p->vInit();
   EXPECT_FALSE( m_testObject_p->bFsmIsServiceInternal( nullptr ) );
}
#endif

// ------------------------------------------------------------------------------------------------

/// Description:
///    Coverage of vAcceptEvent().
///
/// Expected result:
///    This test case for the coverage of the vAcceptEvent.
TEST_F( UTSessionBodyUDS, vAcceptEvent_with_Event )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   dia_EngineUdsFSM::MockFsmBehaviour* mockBehaviour_p { new dia_EngineUdsFSM::MockFsmBehaviour() };
   dia_EngineUdsFSM::MockFsm*          mockFsm_p { new dia_EngineUdsFSM::MockFsm( mockBehaviour_p ) };
   dia_EngineUdsFSM::Fsm*              currentFsm_p { m_testObject_p->getFsm() };

   m_testObject_p->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_EngineUdsFSM::FsmEvent>( dia_EngineUdsFSM::evCancellationConfirmed ), _ ) ).Times( 1 );
   EXPECT_CALL( *mockFsm_p, getStateName() ).Times( 2 ).WillRepeatedly( Return( "Idle" ) );

   auto event_p { new ukernel::Event( ukernel::event::tenEventId::enEvIdCancellationConfirmed ) };

   m_testObject_p->vAcceptEvent( *event_p );
   m_testObject_p->setFsm( currentFsm_p );

   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
   delete event_p;
   event_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

#if 0
/// Description:
///    Coverage of vFsmRequestProcessed().
///
/// Expected result:
///    This test case for the coverage of the vAcceptEvent.
///
/// This test causes Memory fault when call ukernel::event::getEventName( eventId ) at vAcceptEvent().
/// The argument for Event() is a invalid value.
/// ukernel::event::tenEventId::enNumberOfEvents is a value outside the range of ukernel::event::eventNames table
TEST_F( UTSessionBodyUDS, vAcceptEvent_with_Invalid_EventID )
{
   m_testObject_p->vInit();

   dia_EngineUdsFSM::MockFsmBehaviour* mockBehaviour_p { new dia_EngineUdsFSM::MockFsmBehaviour() };
   dia_EngineUdsFSM::MockFsm*          mockFsm_p { new dia_EngineUdsFSM::MockFsm( mockBehaviour_p ) };
   dia_EngineUdsFSM::Fsm*              currentFsm_p { m_testObject_p->getFsm() };

   m_testObject_p->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_EngineUdsFSM::FsmEvent>( dia_EngineUdsFSM::evCancellationConfirmed ), _ ) ).Times( 1 );
   EXPECT_CALL( *mockFsm_p, getStateName() ).Times( 2 ).WillRepeatedly( Return( "Idle" ) );

   auto pEvent { new ukernel::Event( ukernel::event::tenEventId::enNumberOfEvents ) };

   m_testObject_p->vAcceptEvent( *pEvent );

   m_testObject_p->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;

   delete pEvent;
   pEvent = nullptr;
}
#endif

// ------------------------------------------------------------------------------------------------

/// Description:
///    Coverage of vAcceptEvent().
///
/// Expected result:
///    This test case for the coverage of the vAcceptEvent.
TEST_F( UTSessionBodyUDS, vAcceptEvent_with_Event_StateName_is_nullptr )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   dia_EngineUdsFSM::MockFsmBehaviour* mockBehaviour_p { new dia_EngineUdsFSM::MockFsmBehaviour() };
   dia_EngineUdsFSM::MockFsm*          mockFsm_p { new dia_EngineUdsFSM::MockFsm( mockBehaviour_p ) };
   dia_EngineUdsFSM::Fsm*              currentFsm_p { m_testObject_p->getFsm() };

   m_testObject_p->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_EngineUdsFSM::FsmEvent>( dia_EngineUdsFSM::evCancellationConfirmed ), _ ) ).Times( 1 );
   EXPECT_CALL( *mockFsm_p, getStateName() ).Times( 2 ).WillRepeatedly( Return( nullptr ) );

   auto event_p { new ukernel::Event( ukernel::event::tenEventId::enEvIdCancellationConfirmed ) };

   m_testObject_p->vAcceptEvent( *event_p );

   m_testObject_p->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
   delete event_p;
   event_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Coverage of vFsmStartNextValidation.
///
/// Expected result:
///    This test case is for the coverage of the vFsmStartNextValidation
TEST_F( UTSessionBodyUDS, vFsmStartNextValidation_s_engineUds_p_nullptr )
{
   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   dia_EngineUdsFSM::MockFsmBehaviour* mockBehaviour_p { new dia_EngineUdsFSM::MockFsmBehaviour() };
   dia_EngineUdsFSM::MockFsm*          mockFsm_p { new dia_EngineUdsFSM::MockFsm( mockBehaviour_p ) };
   dia_EngineUdsFSM::Fsm*              currentFsm_p { m_testObject_p->getFsm() };

   m_testObject_p->setFsm( mockFsm_p );

   m_testObject_p->vFsmStartNextValidation( nullptr );

   // cleanup
   m_testObject_p->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSessionBodyUDS, vFsmStartNextValidation_s_engineUds_p_valid_Success )
{
   // init test object
   dia::engine::dia_MockEngineUds* mockEngineUds_p { new engine::dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_p]( dia::UID, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            *outEngineServer_pp = mockEngineUds_p;

            return DIA_SUCCESS;
         } );

   m_testObject_p->setEngine( &m_mockEngineServer );
   m_testObject_p->vInit();

   dia_EngineUdsFSM::MockFsmBehaviour* mockBehaviour_p { new dia_EngineUdsFSM::MockFsmBehaviour() };
   dia_EngineUdsFSM::MockFsm*          mockFsm_p { new dia_EngineUdsFSM::MockFsm( mockBehaviour_p ) };
   dia_EngineUdsFSM::Fsm*              currentFsm_p { m_testObject_p->getFsm() };

   m_testObject_p->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_EngineUdsFSM::FsmEvent>( dia_EngineUdsFSM::evValidationCheckOk ), _ ) ).Times( 1 );
   EXPECT_CALL( *mockFsm_p, getStateName() ).Times( 2 ).WillRepeatedly( Return( nullptr ) );

   const uint8_t                      byteBuffer[2U] { 0x10U, 0x03U };
   dia::engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };

   mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );

   m_testObject_p->vFsmStartNextValidation( nullptr );

   // cleanup
   m_testObject_p->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;

   mockEngineUds_p->setDiagMsgBuffer( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Coverage of vAcceptEvent().
///
/// Expected result:
///    This test case for the coverage of the vAcceptEvent.
TEST_F( UTSessionBodyUDS, vAcceptEvent_with_Event_Fsm_is_nullptr )
{
   auto event_p { new ukernel::Event( ukernel::event::tenEventId::enEvIdCancellationConfirmed ) };

   m_testObject_p->vAcceptEvent( *event_p );

   delete event_p;
   event_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

} // namespace engine

} // namespace dia
