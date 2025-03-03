/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers

//! Really ugly trick for linux version in order to build with ROE ON
#define RoEManager   UTForManager
#define private      public
#define protected    public
#include "dia_ResponseOnEventManager.h"
#undef private
#undef protected
#undef RoEManager

#include "dia_ResponseOnEventScheduler.h"
#include <dia_MockConfigurationManager.h>

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

//Headers
#include "dia_MockROECollectionStrategyDID.h"
#include "dia_DefaultCollectionStrategyDID.h"
#include "dia_MockResponseOnEventDIDScheduler.h"

//--------------------------------------------------
#include <dia_MockEngineServer.h>
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockEngineManager.h>

//--------------------------------------------------
#include <dia_MockEngine.h>
#include <dia_MockSessionController.h>
#include <dia_MockSession.h>

#include <dia_MockPersistenceManager.h>

#include "dia_ConfigurationManager.h"

#include <dia_defsUds.h>

#include <memory>

using namespace testing;

namespace dia {

namespace roe {

class TestResponseOnEventManager;

static TestResponseOnEventManager* mTestResponseOnEventManager { nullptr };

class TestResponseOnEventManager
   : public ResponseOnEventManager
{
public:

   MOCK_METHOD( tDiaResult, startAllSchedulers, ( ), ( const, override ) );
   MOCK_METHOD( tDiaResult, stopAllSchedulers, ( ), ( const, override ) );

public:
   TestResponseOnEventManager()
      : mGetInstanceOrig( g_getInstanceOfResponseOnEventManager_fp ),
        mReleaseInstanceOrig( g_releaseInstanceOfResponseOnEventManager_fp )
   {
      mTestResponseOnEventManager                  = this;
      g_getInstanceOfResponseOnEventManager_fp     = getInstance;
      g_releaseInstanceOfResponseOnEventManager_fp = deleteInstance;
   }

   virtual ~TestResponseOnEventManager()
   {
      g_getInstanceOfResponseOnEventManager_fp     = mGetInstanceOrig;
      g_releaseInstanceOfResponseOnEventManager_fp = mReleaseInstanceOrig;
   }

   tDiaResult activate()
   {
      return ResponseOnEventManager::activate();
   }

   tDiaResult deactivate()
   {
      return ResponseOnEventManager::deactivate();
   }

   tDiaResult processRequest( ResponseOnEventEventRequest f_request )
   {
      return ResponseOnEventManager::processRequest( std::move( f_request ) );
   }

   tDiaResult my_startAllSchedulers() const
   {
      return ResponseOnEventManager::startAllSchedulers();
   }

   tDiaResult my_stopAllSchedulers() const
   {
      return ResponseOnEventManager::stopAllSchedulers();
   }

   tDiaResult process_onChangeOfDataIdentifier( ResponseOnEventEventRequest&& f_request )
   {
      return ResponseOnEventManager::process_onChangeOfDataIdentifier( std::move( f_request ) );
   }

   tDiaResult process_startResponseOnEvent( ResponseOnEventEventRequest&& f_request )
   {
      return ResponseOnEventManager::process_startResponseOnEvent( std::move( f_request ) );
   }

   tDiaResult process_stopResponseOnEvent( ResponseOnEventEventRequest&& f_request )
   {
      return ResponseOnEventManager::process_stopResponseOnEvent( std::move( f_request ) );
   }

   t_ResponseOnEventManagerFP mGetInstanceOrig     = nullptr;
   t_voidFP                   mReleaseInstanceOrig = nullptr;
};

class UTResponseOnEventManager
   : public ::testing::Test
{
public:
   UTResponseOnEventManager()
      : ::testing::Test(),
        m_MockEngineServer( "MyMockEngineServer", m_MockEngineServerConfiguration ),
        m_pMockEngineManager( nullptr ),
        m_MockSessionController_p( nullptr )
   {
   }

   tDiaResult fakeQueryEngineServer( UID f_uid, dia::engine::EngineServer** f_engine );
   engine::SessionController* fakeGetSessionController() const;
   tDiaResult fakeStrategySetup();

   // internally used to fill the configuration with did's attributes
   struct ConfigDidEntry
   {
      uint16_t m_id { 0U };
      uint32_t m_minLength { 0U };
      uint32_t m_maxLength { 0U };
   };

   // helper function used to populate the configuration with did lengths
   void test_addDidLengthsInConfiguration( ConfigDidEntry const f_didEntry ) const;

protected:
   std::shared_ptr<TestResponseOnEventManager> m_ResponseOnEventManager_sp { nullptr };

   ukernel::ConfigurationManager* m_ConfigMgr_p { nullptr };

   //EngineServer
   engine::dia_MockEngineServer          m_MockEngineServer;
   engine::MockEngineServerConfiguration m_MockEngineServerConfiguration;
   dia::engine::MockEngineManager*       m_pMockEngineManager { nullptr };

   engine::dia_MockSessionController* m_MockSessionController_p { nullptr };

   dia::persistence::MockPersistenceManager* m_MockPersistenceManager_p { nullptr };

   static bool setQueryEngineServerFailed;
   static bool setGetSessionControllNullptr;
   static bool setStrategySetupFailed;

protected:
   void SetUp() override;
   void TearDown() override;
};

bool UTResponseOnEventManager::setQueryEngineServerFailed   = false;
bool UTResponseOnEventManager::setGetSessionControllNullptr = false;
bool UTResponseOnEventManager::setStrategySetupFailed       = false;


tDiaResult UTResponseOnEventManager::fakeQueryEngineServer( UID f_uid, dia::engine::EngineServer** f_engine )
{
   (void) f_uid;

   if( UTResponseOnEventManager::setQueryEngineServerFailed )
   {
      return DIA_FAILED;
   }

   *f_engine = &m_MockEngineServer;

   return DIA_SUCCESS;
}

engine::SessionController* UTResponseOnEventManager::fakeGetSessionController() const
{
   if( UTResponseOnEventManager::setGetSessionControllNullptr )
   {
      return nullptr;
   }

   return m_MockSessionController_p;
}

tDiaResult UTResponseOnEventManager::fakeStrategySetup()
{
   if( UTResponseOnEventManager::setStrategySetupFailed )
   {
      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

void UTResponseOnEventManager::test_addDidLengthsInConfiguration( ConfigDidEntry const f_didEntry ) const
{
   // set did attributes in configuration
   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDCM_up { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   std::unique_ptr<ukernel::ConfigurationItem> didLengthsConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "AllDIDs" ) };
   std::unique_ptr<ukernel::ConfigurationItem> diagDidTestItem_up { std::make_unique<ukernel::ConfigurationItem>( "DIDChild" ) };

   ASSERT_NE( nullptr, configurationItemDCM_up );
   ASSERT_NE( nullptr, didLengthsConfigItem_up );
   ASSERT_NE( nullptr, diagDidTestItem_up );

   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "id" ), f_didEntry.m_id ) );
   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "minimumLength" ), f_didEntry.m_minLength ) );
   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "maximumLength" ), f_didEntry.m_maxLength ) );

   ASSERT_EQ( DIA_SUCCESS, didLengthsConfigItem_up->addChild( diagDidTestItem_up ) );

   ASSERT_EQ( DIA_SUCCESS, configurationItemDCM_up->addChild( didLengthsConfigItem_up ) );

   std::unique_ptr<ukernel::Configuration> cfg_up { std::make_unique<ukernel::Configuration>( "Test" ) };

   ASSERT_NE( nullptr, cfg_up );

   ASSERT_EQ( DIA_SUCCESS, cfg_up->addConfigItem( configurationItemDCM_up ) );

   ASSERT_EQ( DIA_SUCCESS, m_ConfigMgr_p->addConfiguration( "TestConfig", std::move( cfg_up ) ) );
}

void UTResponseOnEventManager::SetUp()
{
   m_ResponseOnEventManager_sp = std::make_shared<TestResponseOnEventManager>();

   m_MockSessionController_p = new engine::dia_MockSessionController( m_MockEngineServer );

   m_pMockEngineManager = static_cast<engine::MockEngineManager*>( dia::engine::getInstanceOfEngineManager() );
   ASSERT_NE( nullptr, m_pMockEngineManager );

   EXPECT_CALL( *m_pMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<dia::engine::EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTResponseOnEventManager::fakeQueryEngineServer ) );
   EXPECT_CALL( m_MockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &UTResponseOnEventManager::fakeGetSessionController ) );

   dia::persistence::MockPersistenceManager::useMockSingleton = true;
   m_MockPersistenceManager_p                                 = { static_cast<dia::persistence::MockPersistenceManager*>( dia::persistence::getInstanceOfPersistenceManager() ) };
   ASSERT_NE( nullptr, m_MockPersistenceManager_p );

   m_ConfigMgr_p = ukernel::getInstanceOfConfigurationManager();
}

void UTResponseOnEventManager::TearDown()
{
   testing::Mock::AllowLeak( m_MockSessionController_p );
   testing::Mock::AllowLeak( m_pMockEngineManager );

   dia::persistence::releaseInstanceOfPersistenceManager();
   ukernel::releaseInstanceOfConfigurationManager();

   m_MockPersistenceManager_p                                 = nullptr;
   m_ConfigMgr_p                                              = nullptr;
   dia::persistence::MockPersistenceManager::useMockSingleton = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager setResponseOnEventConfiguration with default values.
///
/// Expected result:
///    Return false

TEST_F( UTResponseOnEventManager, setResponseOnEventConfiguration_fail )
{
   const ResponseOnEventConfiguration val;

   m_ResponseOnEventManager_sp->m_isSetup = true;
   EXPECT_EQ( false, m_ResponseOnEventManager_sp->setResponseOnEventConfiguration( val ) );
   m_ResponseOnEventManager_sp->m_isSetup = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager setResponseOnEventConfiguration with params.
///
/// Expected result:
///    Return true

TEST_F( UTResponseOnEventManager, setResponseOnEventConfiguration_success )
{
   ResponseOnEventConfiguration m_eventConfiguration;

   m_eventConfiguration.m_msResponseOnEventSchedulerRate     = 300U;
   m_eventConfiguration.m_maxNumChangeOfDataIdentifierEvents = 8U;
   m_eventConfiguration.m_maxSupportedDIDLength              = 4U;

   EXPECT_EQ( true, m_ResponseOnEventManager_sp->setResponseOnEventConfiguration( m_eventConfiguration ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager getLastStartedByTesterSA with default value.
///
/// Expected result:
///    Return 0U

TEST_F( UTResponseOnEventManager, getLastStartedByTesterSA )
{
   EXPECT_EQ( (uint16_t) 0U, m_ResponseOnEventManager_sp->getLastStartedByTesterSA() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager getLastStartedByTesterPriority with default value.
///
/// Expected result:
///    Return 0U

TEST_F( UTResponseOnEventManager, getLastStartedByTesterPriority )
{
   EXPECT_EQ( (uint8_t) 0U, m_ResponseOnEventManager_sp->getLastStartedByTesterPriority() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager getLastStartedInSessionID with default value.
///
/// Expected result:
///    Return -1

TEST_F( UTResponseOnEventManager, getLastStartedInSessionID )
{
   EXPECT_EQ( (int16_t) -1, m_ResponseOnEventManager_sp->getLastStartedInSessionID() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager getConfiguration with params set.
///
/// Expected result:
///    Return set params

TEST_F( UTResponseOnEventManager, getConfiguration_success )
{
   ResponseOnEventConfiguration m_eventConfiguration;

   m_eventConfiguration.m_msResponseOnEventSchedulerRate     = 300U;
   m_eventConfiguration.m_maxNumChangeOfDataIdentifierEvents = 8U;
   m_eventConfiguration.m_maxSupportedDIDLength              = 4U;

   EXPECT_EQ( true, m_ResponseOnEventManager_sp->setResponseOnEventConfiguration( m_eventConfiguration ) );

   EXPECT_EQ( 300U, m_ResponseOnEventManager_sp->getConfiguration().m_msResponseOnEventSchedulerRate );
   EXPECT_EQ( 8U, m_ResponseOnEventManager_sp->getConfiguration().m_maxNumChangeOfDataIdentifierEvents );
   EXPECT_EQ( 4U, m_ResponseOnEventManager_sp->getConfiguration().m_maxSupportedDIDLength );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager getDIDMaximumLength, non existing did.
///
/// Expected result:
///    Return 0U

TEST_F( UTResponseOnEventManager, getDIDMaximumLength_nodid )
{
   EXPECT_EQ( 0U, m_ResponseOnEventManager_sp->getDIDMaximumLength( 0x13U ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager getDIDScheduler.
///
/// Expected result:
///    Return nullptr

TEST_F( UTResponseOnEventManager, getDidScheduler_null )
{
   EXPECT_EQ( nullptr, m_ResponseOnEventManager_sp->getDIDScheduler() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager activate, schedulers already created.
///
/// Expected result:
///    Return DIA_E_ALREADY_STARTED

TEST_F( UTResponseOnEventManager, activate_fails_already_started )
{
   m_ResponseOnEventManager_sp->m_isSetup = true;
   EXPECT_EQ( DIA_E_ALREADY_STARTED, m_ResponseOnEventManager_sp->activate() );
   m_ResponseOnEventManager_sp->m_isSetup = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager activate, failed to load did lengths
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventManager, activate_loadDIDLengths_fails )
{
   m_ResponseOnEventManager_sp->m_isSetup = false;

   // expecting DIA_FAILED, could not load the did lengths from configuration
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->activate() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, activate - failed to start listening to session changes
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, activate_startListeningToChanges_fails )
{
   // add a did in configuration
   UTResponseOnEventManager::ConfigDidEntry didEntry {
      didEntry.m_id        = static_cast<uint16_t>( 0xF18AU ),
      didEntry.m_minLength = static_cast<uint32_t>( 4456U ),
      didEntry.m_maxLength = static_cast<uint32_t>( 4458U )
   };

   test_addDidLengthsInConfiguration( didEntry );

   // failed to start listening for session change events!
   UTResponseOnEventManager::setQueryEngineServerFailed = true;

   // expecting DIA_FAILED, could not registered for session changes
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->activate() );

   UTResponseOnEventManager::setQueryEngineServerFailed = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, activate - failed to setup ROE collection strategy
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, activate_setupCollectionStrategy_fails )
{
   // add a did in configuration
   UTResponseOnEventManager::ConfigDidEntry didEntry {
      didEntry.m_id        = static_cast<uint16_t>( 0xF18AU ),
      didEntry.m_minLength = static_cast<uint32_t>( 4456U ),
      didEntry.m_maxLength = static_cast<uint32_t>( 4458U )
   };

   test_addDidLengthsInConfiguration( didEntry );

   EXPECT_CALL( *m_MockSessionController_p, addListener( _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   // setting up the collectionStrategy
   std::function<std::unique_ptr<DefaultCollectionStrategyDID>( void )> mock_collectStrategy_fn {};

   mock_collectStrategy_fn = []() -> std::unique_ptr<MockROECollectionStrategyDID>
                             {
                                return nullptr;
                             };

   m_ResponseOnEventManager_sp->m_createDIDReadStrategy_fn = mock_collectStrategy_fn;

   // expecting DIA_FAILED, could not setup the collection strategy
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->activate() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, activate - failed to load the persisted events
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, activate_loadPersistedEvents_fails )
{
   // add a did in configuration
   UTResponseOnEventManager::ConfigDidEntry didEntry {
      didEntry.m_id        = static_cast<uint16_t>( 0xF18AU ),
      didEntry.m_minLength = static_cast<uint32_t>( 4456U ),
      didEntry.m_maxLength = static_cast<uint32_t>( 4458U )
   };

   test_addDidLengthsInConfiguration( didEntry );

   EXPECT_CALL( *m_MockSessionController_p, addListener( _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   // setting up the collectionStrategy
   std::function<std::unique_ptr<DefaultCollectionStrategyDID>( void )> mock_collectStrategy_fn {};

   mock_collectStrategy_fn = []() -> std::unique_ptr<MockROECollectionStrategyDID>
                             {
                                std::unique_ptr<MockROECollectionStrategyDID> mock_collectionStrategy { std::make_unique<MockROECollectionStrategyDID>() };

                                EXPECT_CALL( *mock_collectionStrategy, setup() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

                                return mock_collectionStrategy;
                             };

   m_ResponseOnEventManager_sp->m_createDIDReadStrategy_fn = mock_collectStrategy_fn;

   ASSERT_NE( nullptr, m_MockPersistenceManager_p );
   EXPECT_CALL( *m_MockPersistenceManager_p, load( _, _ ) ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   // expecting DIA_FAILED, could not load the persisted events
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->activate() );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, activate - succeeds
///
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, activate_success )
{
   // add a did in configuration
   UTResponseOnEventManager::ConfigDidEntry didEntry {
      didEntry.m_id        = static_cast<uint16_t>( 0xF18AU ),
      didEntry.m_minLength = static_cast<uint32_t>( 4456U ),
      didEntry.m_maxLength = static_cast<uint32_t>( 4458U )
   };

   test_addDidLengthsInConfiguration( didEntry );

   EXPECT_CALL( *m_MockSessionController_p, addListener( _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   // setting up the collectionStrategy
   std::function<std::unique_ptr<DefaultCollectionStrategyDID>( void )> mock_collectStrategy_fn {};

   mock_collectStrategy_fn = []() -> std::unique_ptr<MockROECollectionStrategyDID>
                             {
                                std::unique_ptr<MockROECollectionStrategyDID> mock_collectionStrategy { std::make_unique<MockROECollectionStrategyDID>() };

                                EXPECT_CALL( *mock_collectionStrategy, setup() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

                                return mock_collectionStrategy;
                             };

   m_ResponseOnEventManager_sp->m_createDIDReadStrategy_fn = mock_collectStrategy_fn;

   ASSERT_NE( nullptr, m_MockPersistenceManager_p );
   EXPECT_CALL( *m_MockPersistenceManager_p, load( _, _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   // set the setup flag to false
   m_ResponseOnEventManager_sp->m_isSetup = false;

   // expecting DIA_SUCCESS, ROEManager has been successfully activated
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->activate() );
   EXPECT_EQ( true, m_ResponseOnEventManager_sp->m_isSetup );

   EXPECT_NE( nullptr, m_ResponseOnEventManager_sp->m_schedulerDID_sp );
   EXPECT_NE( nullptr, m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, deactivate - failed to stop listening to session changes
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, deactivate_stopListeningToSessionChanges_fails )
{
   UTResponseOnEventManager::setQueryEngineServerFailed = true;

   // expecting DIA_FAILED, could not stop listening to session changes
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->deactivate() );

   UTResponseOnEventManager::setQueryEngineServerFailed = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, deactivate - failed to tear down the schedulers
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventManager, deactivate_tearDownSchedulers_fails )
{
   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();

   EXPECT_CALL( *m_MockSessionController_p, removeListener( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // expecting DIA_FAILED, failed to tear down the schedulers: m_schedulerDID_sp is nullptr
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->deactivate() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, deactivate - failed to tear down the collection strategy
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventManager, deactivate_tearDownCollectionStrategy_fails )
{
   std::shared_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_sp { std::make_shared<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_sp );
   EXPECT_CALL( *mock_didScheduler_sp, tearDown() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_sp );
   ASSERT_NE( nullptr, m_ResponseOnEventManager_sp->m_schedulerDID_sp );

   EXPECT_CALL( *m_MockSessionController_p, removeListener( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   ASSERT_NE( nullptr, m_MockPersistenceManager_p );
   EXPECT_CALL( *m_MockPersistenceManager_p, save( _, _, _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   std::shared_ptr<MockROECollectionStrategyDID> mock_roeCollectionStrategyDID_sp { std::make_shared<MockROECollectionStrategyDID>() };

   ASSERT_NE( nullptr, mock_roeCollectionStrategyDID_sp );
   EXPECT_CALL( *mock_roeCollectionStrategyDID_sp, tearDown() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp = std::move( mock_roeCollectionStrategyDID_sp );

   // expecting DIA_FAILED, failed to tear down the collection strategy
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->deactivate() );
}

#if defined ( __QNXNTO__ )
// The test below will only be executed on qnx because on linux there is no possibility to force delete_timer() to return
// an error code (i.e. on linux, timer_t is of type <void*> and if a nullptr is provided the api will just thrown an exception)

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, deactivate - failed to tear down the schedulers timer
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTResponseOnEventManager, deactivate_tearDownSchedulersTimer_fails )
{
   std::shared_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_sp { std::make_shared<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_sp );
   EXPECT_CALL( *mock_didScheduler_sp, tearDown() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_sp );
   ASSERT_NE( nullptr, m_ResponseOnEventManager_sp->m_schedulerDID_sp );

   EXPECT_CALL( *m_MockSessionController_p, removeListener( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   ASSERT_NE( nullptr, m_MockPersistenceManager_p );
   EXPECT_CALL( *m_MockPersistenceManager_p, save( _, _, _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   std::shared_ptr<MockROECollectionStrategyDID> mock_roeCollectionStrategyDID_sp { std::make_shared<MockROECollectionStrategyDID>() };

   ASSERT_NE( nullptr, mock_roeCollectionStrategyDID_sp );

   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp = std::move( mock_roeCollectionStrategyDID_sp );

   // force deleteTimer() call to fail because of an invalid timer ID
   m_ResponseOnEventManager_sp->m_schedulersTimer.m_isTimerValid = true;
   m_ResponseOnEventManager_sp->m_schedulersTimer.m_timerHandle  = static_cast<timer_t>( -1 );

   // expecting DIA_FAILED, could not tear down the schedulers timer
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->deactivate() );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp.reset();
}
#endif

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, deactivate - succeeds
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, deactivate_success )
{
   std::shared_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_sp { std::make_shared<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_sp );
   EXPECT_CALL( *mock_didScheduler_sp, tearDown() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_sp );
   ASSERT_NE( nullptr, m_ResponseOnEventManager_sp->m_schedulerDID_sp );

   EXPECT_CALL( *m_MockSessionController_p, removeListener( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   ASSERT_NE( nullptr, m_MockPersistenceManager_p );
   EXPECT_CALL( *m_MockPersistenceManager_p, save( _, _, _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   std::shared_ptr<MockROECollectionStrategyDID> mock_roeCollectionStrategyDID_sp { std::make_shared<MockROECollectionStrategyDID>() };

   ASSERT_NE( nullptr, mock_roeCollectionStrategyDID_sp );

   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp = std::move( mock_roeCollectionStrategyDID_sp );

   // set the setup flag to true
   m_ResponseOnEventManager_sp->m_isSetup = true;

   // expecting DIA_SUCCESS, successfully deactivated ROE manager
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->deactivate() );
   EXPECT_EQ( false, m_ResponseOnEventManager_sp->m_isSetup );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, setupCollectionStrategy - failed to setup the default collection strategy
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, setupCollectionStrategy_fails_noStrategyProvided )
{
   // do not provide any collection strategy, so that the default one is created
   m_ResponseOnEventManager_sp->m_createDIDReadStrategy_fn = nullptr;

   // expecting DIA_FAILED, could not setup the default collection strategy
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->setupCollectionStrategy() );
   EXPECT_NE( nullptr, m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp );

   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, setupCollectionStrategy - failed to create the ROE strategy
///
/// Expected result:
/// Return DIA_E_INVALID_POINTER

TEST_F( UTResponseOnEventManager, setupCollectionStrategy_fails_nullStrategyPtr )
{
   // set the collectionStrategy
   std::function<std::unique_ptr<DefaultCollectionStrategyDID>( void )> mock_collectStrategy_fn {};

   mock_collectStrategy_fn = []() -> std::unique_ptr<MockROECollectionStrategyDID>
                             {
                                return nullptr;
                             };

   m_ResponseOnEventManager_sp->m_createDIDReadStrategy_fn = mock_collectStrategy_fn;

   // expecting DIA_E_INVALID_POINTER, could not create the collection strategy
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_ResponseOnEventManager_sp->setupCollectionStrategy() );
   EXPECT_EQ( nullptr, m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, setupCollectionStrategy - failed to setup the provided collection strategy
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, setupCollectionStrategy_setup_fails )
{
   // set the collectionStrategy
   std::function<std::unique_ptr<DefaultCollectionStrategyDID>( void )> mock_collectStrategy_fn {};

   mock_collectStrategy_fn = []() -> std::unique_ptr<MockROECollectionStrategyDID>
                             {
                                std::unique_ptr<MockROECollectionStrategyDID> mock_collectionStrategy_up { std::make_unique<MockROECollectionStrategyDID>() };

                                EXPECT_CALL( *mock_collectionStrategy_up, setup() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

                                return mock_collectionStrategy_up;
                             };

   m_ResponseOnEventManager_sp->m_createDIDReadStrategy_fn = mock_collectStrategy_fn;

   // expecting DIA_FAILED, could not setup the collection strategy
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->setupCollectionStrategy() );
   EXPECT_NE( nullptr, m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp );

   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, setupCollectionStrategy - successfully setup the collection strategy
///
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, setupCollectionStrategy_success )
{
   // set the collectionStrategy
   std::function<std::unique_ptr<DefaultCollectionStrategyDID>( void )> mock_collectStrategy_fn {};

   mock_collectStrategy_fn = []() -> std::unique_ptr<MockROECollectionStrategyDID>
                             {
                                std::unique_ptr<MockROECollectionStrategyDID> mock_collectionStrategy_up { std::make_unique<MockROECollectionStrategyDID>() };

                                EXPECT_CALL( *mock_collectionStrategy_up, setup() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

                                return mock_collectionStrategy_up;
                             };

   m_ResponseOnEventManager_sp->m_createDIDReadStrategy_fn = mock_collectStrategy_fn;

   // expecting DIA_SUCCESS, successfully setup the ROE collection strategy
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->setupCollectionStrategy() );
   EXPECT_NE( nullptr, m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp );

   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, setupSchedulers - no collection strategy
///
/// Expected result:
/// Return DIA_E_INVALID_POINTER

TEST_F( UTResponseOnEventManager, setupSchedulers_fails_noCollectionStrategy )
{
   // set the collection strategy to nullptr
   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp = nullptr;

   // expecting DIA_E_INVALID_POINTER, no collection strategy provided
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_ResponseOnEventManager_sp->setupSchedulers() );
   EXPECT_EQ( nullptr, m_ResponseOnEventManager_sp->m_schedulerDID_sp );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, setupSchedulers - successfully setup the schedulers
///
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, setupSchedulers_success )
{
   // set the collectionStrategy
   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp = std::make_shared<MockROECollectionStrategyDID>();

   // expecting DIA_SUCCESS, successfully setup the schedulers
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->setupSchedulers() );
   EXPECT_NE( nullptr, m_ResponseOnEventManager_sp->m_schedulerDID_sp );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, tearDownCollectionStrategy - no collection strategy
///
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, tearDownCollectionStrategy_succeeds_noCollectionStrategy )
{
   // set the collection strategy to nullptr
   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp = nullptr;

   // expecting DIA_SUCCESS, the collection strategy is nullptr -> nothing to cleanup
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->tearDownCollectionStrategy() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, tearDownCollectionStrategy - failed to tear down the collection strategy
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, tearDownCollectionStrategy_tearDown_fails )
{
   // set the collection strategy
   std::shared_ptr<MockROECollectionStrategyDID> mock_roeCollectionStrategyDID_sp { std::make_shared<MockROECollectionStrategyDID>() };

   ASSERT_NE( nullptr, mock_roeCollectionStrategyDID_sp );

   EXPECT_CALL( *mock_roeCollectionStrategyDID_sp, tearDown() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp = std::move( mock_roeCollectionStrategyDID_sp );

   // expecting DIA_FAILED, could not tear down the collection strategy
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->tearDownCollectionStrategy() );

   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, tearDownCollectionStrategy - succeeds
///
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, tearDownCollectionStrategy_success )
{
   // set the collection strategy
   std::shared_ptr<MockROECollectionStrategyDID> mock_roeCollectionStrategyDID_sp { std::make_shared<MockROECollectionStrategyDID>() };

   ASSERT_NE( nullptr, mock_roeCollectionStrategyDID_sp );

   EXPECT_CALL( *mock_roeCollectionStrategyDID_sp, tearDown() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp = std::move( mock_roeCollectionStrategyDID_sp );

   // expecting DIA_SUCCESS, could not tear down the collection strategy
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->tearDownCollectionStrategy() );

   m_ResponseOnEventManager_sp->m_roeCollectionStrategyDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, tearDownSchedulers - fails because the didScheduler is nullptr
///
/// Expected result:
/// Return DIA_E_INVALID_POINTER

TEST_F( UTResponseOnEventManager, tearDownSchedulers_fails_nullSchedulerPtr )
{
   // set the didScheduler to nullptr
   m_ResponseOnEventManager_sp->m_schedulerDID_sp = nullptr;

   // expecting DIA_E_INVALID_POINTER, the didScheduler is nullptr
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_ResponseOnEventManager_sp->tearDownSchedulers() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, tearDownSchedulers - failed to save the ROE events into the peristency
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, tearDownSchedulers_saveInPersistency_fails )
{
   // set the didScheduler
   std::shared_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_sp { std::make_shared<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_sp );
   EXPECT_CALL( *mock_didScheduler_sp, tearDown() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_sp );

   ASSERT_NE( nullptr, m_MockPersistenceManager_p );
   EXPECT_CALL( *m_MockPersistenceManager_p, save( _, _, _ ) ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   // expecting DIA_FAILED, could not save the ROE events into the peristency
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->tearDownSchedulers() );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, tearDownSchedulers - failed to tear down the DID scheduler
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, tearDownSchedulers_tearDown_fails )
{
   // set the didScheduler
   std::shared_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_sp { std::make_shared<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_sp );
   EXPECT_CALL( *mock_didScheduler_sp, tearDown() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_sp );

   ASSERT_NE( nullptr, m_MockPersistenceManager_p );
   EXPECT_CALL( *m_MockPersistenceManager_p, save( _, _, _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   // expecting DIA_FAILED, could not tear down the DID scheduler
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->tearDownSchedulers() );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, tearDownSchedulers - successfully tear down all ROE schedulers
///
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, tearDownSchedulers_succeeds )
{
   // set the didScheduler
   std::shared_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_sp { std::make_shared<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_sp );
   EXPECT_CALL( *mock_didScheduler_sp, tearDown() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_sp );

   ASSERT_NE( nullptr, m_MockPersistenceManager_p );
   EXPECT_CALL( *m_MockPersistenceManager_p, save( _, _, _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   // expecting DIA_SUCCESS, all schedulers have been successfully cleaned up
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->tearDownSchedulers() );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager processRequest, the manager is not ready for use
///
/// Expected result:
/// Return DIA_E_CONDITIONS_NOT_CORRECT

TEST_F( UTResponseOnEventManager, processRequest_fails )
{
   ResponseOnEventEventRequest default_request {};

   EXPECT_EQ( DIA_E_CONDITIONS_NOT_CORRECT, m_ResponseOnEventManager_sp->processRequest( default_request ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager processRequest, processRequest Start success
///
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, processRequest_start_success )
{
   EXPECT_CALL( m_MockEngineServer, getActiveSessionID() ).WillOnce( testing::Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );

   EXPECT_CALL( *m_ResponseOnEventManager_sp, startAllSchedulers() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   ResponseOnEventEventRequest requestTest;

   requestTest.setSubfunctionID( (uint8_t) ResponseOnEventType::startResponseOnEvent );

   m_ResponseOnEventManager_sp->m_isSetup = true;
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->processRequest( requestTest ) );
   m_ResponseOnEventManager_sp->m_isSetup = false;

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager processRequest, processRequest stop success
///
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, processRequest_stop_success )
{
   EXPECT_CALL( *m_ResponseOnEventManager_sp, stopAllSchedulers() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   ResponseOnEventEventRequest requestTest;

   requestTest.setSubfunctionID( (uint8_t) ResponseOnEventType::stopResponseOnEvent );

   m_ResponseOnEventManager_sp->m_isSetup = true;
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->processRequest( requestTest ) );
   m_ResponseOnEventManager_sp->m_isSetup = false;

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager processRequest, clear success
///
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, processRequest_clear_success )
{
   std::unique_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_up { std::make_unique<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_up );

   EXPECT_CALL( *mock_didScheduler_up, postClearEvent() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_up );
   ASSERT_NE( nullptr, m_ResponseOnEventManager_sp->m_schedulerDID_sp );

   ResponseOnEventEventRequest requestTest;

   requestTest.setSubfunctionID( (uint8_t) ResponseOnEventType::clearResponseOnEvent );

   m_ResponseOnEventManager_sp->m_isSetup = true;
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->processRequest( requestTest ) );
   m_ResponseOnEventManager_sp->m_isSetup = false;

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager processRequest, SubfunctionID not supported
///
/// Expected result:
/// Return DIA_E_SUBFUNCTION_NOT_SUPPORTED

TEST_F( UTResponseOnEventManager, processRequest_notsupported )
{
   ResponseOnEventEventRequest requestTest;

   requestTest.setSubfunctionID( (uint8_t) 12U );

   m_ResponseOnEventManager_sp->m_isSetup = true;

   EXPECT_EQ( DIA_E_SUBFUNCTION_NOT_SUPPORTED, m_ResponseOnEventManager_sp->processRequest( requestTest ) );

   m_ResponseOnEventManager_sp->m_isSetup = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager process_startResponseOnEvent, failing to get the current session id!
///
/// Expected result:
/// Return DIA_E_GENERAL_REJECT

TEST_F( UTResponseOnEventManager, process_start_reject_1 )
{
   ResponseOnEventEventRequest && request {};
   request.setSubfunctionID( (uint8_t) ResponseOnEventType::startResponseOnEvent );
   request.setRequesterTesterSA( (uint16_t) 0x747U );
   request.setSubfunctionID( (uint8_t) 0x86U );
   request.setSTRT( { (uint8_t) 0x86U, { 0x00U, 0x22U } } );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = nullptr;

   UTResponseOnEventManager::setQueryEngineServerFailed = true;
   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ResponseOnEventManager_sp->process_startResponseOnEvent( std::move( request ) ) );
   UTResponseOnEventManager::setQueryEngineServerFailed = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager process_startResponseOnEvent, failed to issue the start all schedulers!
///
/// Expected result:
/// Return DIA_E_GENERAL_REJECT

TEST_F( UTResponseOnEventManager, process_start_reject_2 )
{
   EXPECT_CALL( m_MockEngineServer, getActiveSessionID() ).WillOnce( testing::Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );

   ResponseOnEventEventRequest && request {};
   request.setSubfunctionID( (uint8_t) ResponseOnEventType::startResponseOnEvent );
   request.setRequesterTesterSA( (uint16_t) 0x747U );
   request.setSTRT( { (uint8_t) 0x86U, { 0x00U, 0x22U } } );

   UTResponseOnEventManager::setQueryEngineServerFailed = false;

   EXPECT_CALL( *m_ResponseOnEventManager_sp, startAllSchedulers() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ResponseOnEventManager_sp->process_startResponseOnEvent( std::move( request ) ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager process_stopResponseOnEvent, failed to issue the stop all schedulers!!!
///
/// Expected result:
/// Return DIA_E_GENERAL_REJECT

TEST_F( UTResponseOnEventManager, process_stop_reject )
{
   ResponseOnEventEventRequest && request {};
   request.setSubfunctionID( (uint8_t) ResponseOnEventType::stopResponseOnEvent );
   request.setRequesterTesterSA( (uint16_t) 0x747U );
   request.setSTRT( { (uint8_t) 0x86U, { 0x00U, 0x22U } } );

   UTResponseOnEventManager::setQueryEngineServerFailed = false;

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = nullptr;

   EXPECT_CALL( *m_ResponseOnEventManager_sp, stopAllSchedulers() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ResponseOnEventManager_sp->process_stopResponseOnEvent( std::move( request ) ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager process_clearResponseOnEvent, failed to issue the clearResponseOnEvent event!
///
/// Expected result:
/// Return DIA_E_GENERAL_REJECT

TEST_F( UTResponseOnEventManager, process_clear_reject )
{
   ResponseOnEventEventRequest && request {};
   request.setSubfunctionID( (uint8_t) ResponseOnEventType::clearResponseOnEvent );
   request.setRequesterTesterSA( (uint16_t) 0x747U );
   request.setSTRT( { (uint8_t) 0x86U, { 0x00U, 0x22U } } );

   UTResponseOnEventManager::setQueryEngineServerFailed = false;

   std::unique_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_up { std::make_unique<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_up );

   EXPECT_CALL( *mock_didScheduler_up, postClearEvent() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );
   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_up );

   EXPECT_EQ( DIA_E_GENERAL_REJECT, m_ResponseOnEventManager_sp->process_clearResponseOnEvent( std::move( request ) ) );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager processRequest, onChange success
///
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, processRequest_onChange_success )
{
   std::unique_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_up { std::make_unique<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_up );

   std::vector<uint8_t>        params { 1U, 1U };
   ChangeOfDataIdentifierEvent changeOfDataEvents { 1U, 1U, std::move( params ) };


   mock_didScheduler_up->m_changeOfDataIdentifierEventsRepo.push_back( changeOfDataEvents );
   mock_didScheduler_up->m_changeOfDataIdentifierEventLookup.insert( { 1U, mock_didScheduler_up->m_changeOfDataIdentifierEventsRepo.size() - 1U } );

   ASSERT_EQ( 1U, mock_didScheduler_up->m_changeOfDataIdentifierEventsRepo.size() );
   ASSERT_EQ( 1U, mock_didScheduler_up->m_changeOfDataIdentifierEventLookup.size() );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_up );
   ASSERT_NE( nullptr, m_ResponseOnEventManager_sp->m_schedulerDID_sp );

   ResponseOnEventServiceToRespondToRecord STRTR { (uint8_t) 1U, { (uint8_t) 0U, (uint8_t) 1U } };
   ResponseOnEventEventRequest             requestTest;

   requestTest.setSubfunctionID( (uint8_t) ResponseOnEventType::onChangeOfDataIdentifier );
   requestTest.addNewEventParameter( (uint8_t) 0U );
   requestTest.addNewEventParameter( (uint8_t) 1U );

   requestTest.setSTRT( std::move( STRTR ) );

   m_ResponseOnEventManager_sp->m_isSetup = true;
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->processRequest( requestTest ) );
   m_ResponseOnEventManager_sp->m_isSetup = false;

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager process_onChangeOfDataIdentifier, failed to issue the onChangeOfDataIdentifier event!
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, process_onChange_failed )
{
   ResponseOnEventConfiguration roeConfiguration;

   roeConfiguration.m_maxNumChangeOfDataIdentifierEvents = 2U;

   std::unique_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_up { std::make_unique<MockResponseOnEventDIDScheduler>( roeConfiguration ) };

   ASSERT_NE( nullptr, mock_didScheduler_up );

   engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;

   ResponseOnEventEventRequest requestTest;

   requestTest.setSubfunctionID( (uint8_t) ResponseOnEventType::onChangeOfDataIdentifier );
   requestTest.addNewEventParameter( (uint8_t) 4U );
   requestTest.addNewEventParameter( (uint8_t) 8U );

   UTResponseOnEventManager::setQueryEngineServerFailed = false;

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_up );

   m_ResponseOnEventManager_sp->m_windowTime.exchange( EventWindowType::powerWindowTime );

   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->process_onChangeOfDataIdentifier( std::move( requestTest ) ) );

   m_ResponseOnEventManager_sp->m_windowTime.exchange( EventWindowType::unknownWindowTime );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager startAllSchedulers,
///
/// Expected result:
/// DIA_TR_ERROR "failed to issue the startResponseOnEvent event for the DID scheduler!"
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, startAllSchedulers_fail )
{
   std::unique_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_up { std::make_unique<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_up );

   EXPECT_CALL( *mock_didScheduler_up, postStartEvent() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_up );

   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->my_startAllSchedulers() );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager startAllSchedulers,
///
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, startAllSchedulers_success )
{
   std::unique_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_up { std::make_unique<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_up );

   EXPECT_CALL( *mock_didScheduler_up, postStartEvent() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_up );

   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->my_startAllSchedulers() );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager stopAllSchedulers.
///
/// Expected result:
/// DIA_TR_ERROR "Failed to issue the stopResponseOnEvent event for the DID scheduler!"
/// DIA_SUCCESS

TEST_F( UTResponseOnEventManager, stopAllSchedulers_fail )
{
   std::unique_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_up { std::make_unique<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_up );

   EXPECT_CALL( *mock_didScheduler_up, postStopEvent() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_up );

   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->my_stopAllSchedulers() );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager stopAllSchedulers.
///
/// Expected result:
/// DIA_SUCCESS

TEST_F( UTResponseOnEventManager, stopAllSchedulers_success )
{
   std::unique_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_up { std::make_unique<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_up );

   EXPECT_CALL( *mock_didScheduler_up, postStopEvent() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_up );

   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->my_stopAllSchedulers() );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, startListeningToSessionChanges - engineManager is nullptr
///
/// Expected result:
/// Return false

TEST_F( UTResponseOnEventManager, startListeningToSessionChanges_fails_nullEngineManager )
{
   dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;

   // expecting false, engineManager is nullptr
   EXPECT_EQ( false, m_ResponseOnEventManager_sp->startListeningToSessionChanges() );

   dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, startListeningToSessionChange - fail to query the engine server instance
///
/// Expected result:
/// Return false

TEST_F( UTResponseOnEventManager, startListeningToSessionChange_queryEngine_fails )
{
   UTResponseOnEventManager::setQueryEngineServerFailed = true;

   // expecting false, could not query the engine server instance
   EXPECT_EQ( false, m_ResponseOnEventManager_sp->startListeningToSessionChanges() );

   UTResponseOnEventManager::setQueryEngineServerFailed = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, startListeningToSessionChange - sessionController is nullptr
///
/// Expected result:
/// Return false

TEST_F( UTResponseOnEventManager, startListeningToSessionChange_fails_nullSessionController )
{
   UTResponseOnEventManager::setGetSessionControllNullptr = true;

   // expecting false, session controller is nullptr
   EXPECT_EQ( false, m_ResponseOnEventManager_sp->startListeningToSessionChanges() );

   UTResponseOnEventManager::setGetSessionControllNullptr = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, startListeningToSessionChange - fail to add the session listener
///
/// Expected result:
/// Return false

TEST_F( UTResponseOnEventManager, startListeningToSessionChange_addListener_fails )
{
   EXPECT_CALL( *m_MockSessionController_p, addListener( _ ) ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   // expecting false, could not add the listener to session changes
   EXPECT_EQ( false, m_ResponseOnEventManager_sp->startListeningToSessionChanges() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, startListeningToSessionChange - success
///
/// Expected result:
/// Return true

TEST_F( UTResponseOnEventManager, startListeningToSessionChange_success )
{
   EXPECT_CALL( *m_MockSessionController_p, addListener( _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   // expecting true, successfully added the listener to session changes
   EXPECT_EQ( true, m_ResponseOnEventManager_sp->startListeningToSessionChanges() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, stopListeningToSessionChanges - engineManager is nullptr
///
/// Expected result:
/// Return false

TEST_F( UTResponseOnEventManager, stopListeningToSessionChanges_fails_nullEngineManager )
{
   dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;

   // expecting fals, could not get the engineManager instance
   EXPECT_EQ( false, m_ResponseOnEventManager_sp->stopListeningToSessionChanges() );

   dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, stopListeningToSessionChanges - fail to query the engine server instance
///
/// Expected result:
/// Return false

TEST_F( UTResponseOnEventManager, stopListeningToSessionChanges_queryEngine_fails )
{
   UTResponseOnEventManager::setQueryEngineServerFailed = true;

   // expecting false, could not query the engine server instance
   EXPECT_EQ( false, m_ResponseOnEventManager_sp->stopListeningToSessionChanges() );

   UTResponseOnEventManager::setQueryEngineServerFailed = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, stopListeningToSessionChanges - fail to remove the session listener
///
/// Expected result:
/// Return false

TEST_F( UTResponseOnEventManager, stopListeningToSessionChanges_removeListener_fails )
{
   EXPECT_CALL( *m_MockSessionController_p, removeListener( _ ) ).WillRepeatedly( Return( DIA_FAILED ) );

   // expecting false, could not remove the listener
   EXPECT_EQ( false, m_ResponseOnEventManager_sp->stopListeningToSessionChanges() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, stopListeningToSessionChanges - success
///
/// Expected result:
/// Return true

TEST_F( UTResponseOnEventManager, stopListeningToSessionChanges_success )
{
   EXPECT_CALL( *m_MockSessionController_p, removeListener( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // expecting true, successfully stop listening to session changes
   EXPECT_EQ( true, m_ResponseOnEventManager_sp->stopListeningToSessionChanges() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager saveCurrentSessionID.
///
/// Expected result:
/// Return true

TEST_F( UTResponseOnEventManager, saveCurrentSessionID_true )
{
   EXPECT_CALL( m_MockEngineServer, getActiveSessionID() ).WillOnce( testing::Return( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );
   EXPECT_EQ( true, m_ResponseOnEventManager_sp->saveCurrentSessionID() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager saveCurrentSessionID.
///
/// Expected result:
/// Return false

TEST_F( UTResponseOnEventManager, saveCurrentSessionID_false )
{
   UTResponseOnEventManager::setQueryEngineServerFailed = true;
   EXPECT_EQ( false, m_ResponseOnEventManager_sp->saveCurrentSessionID() );
   UTResponseOnEventManager::setQueryEngineServerFailed = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager saveCurrentSessionID, getInstanceOfEngineManager return nullptr
///
/// Expected result:
/// Return false

TEST_F( UTResponseOnEventManager, saveCurrentSessionID_getInstanceOfEngine_false )
{
   dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;

   EXPECT_EQ( false, m_ResponseOnEventManager_sp->saveCurrentSessionID() );

   dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, loadDIDLengths - configurationManager is nullptr
///
/// Expected result:
/// Return DIA_E_INVALID_POINTER

TEST_F( UTResponseOnEventManager, loadDIDLengths_fails_nullConfigManager )
{
   ukernel::MockConfigurationManager::preventSingletonCreation = true;
   ukernel::MockConfigurationManager::useMockSingleton         = true;

   // clear the ROEManager cache
   m_ResponseOnEventManager_sp->m_didLength.clear();

   // expecting DIA_E_INVALID_POINTER, could not read the did lengths because configurationManager is nullptr
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_ResponseOnEventManager_sp->loadDIDLengths() );
   EXPECT_EQ( 0U, m_ResponseOnEventManager_sp->m_didLength.size() );

   ukernel::MockConfigurationManager::preventSingletonCreation = false;
   ukernel::MockConfigurationManager::useMockSingleton         = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, loadDIDLengths - no <AllDIDs> path in configuration
///
/// Expected result:
/// Return DIA_E_INVALID_POINTER

TEST_F( UTResponseOnEventManager, loadDIDLengths_fails_noPathInConfig )
{
   // clear the ROEManager cache
   m_ResponseOnEventManager_sp->m_didLength.clear();

   // expecting DIA_E_INVALID_POINTER, could not find the <AllDIDs> path in configuration
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_ResponseOnEventManager_sp->loadDIDLengths() );
   EXPECT_EQ( 0U, m_ResponseOnEventManager_sp->m_didLength.size() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, loadDIDLengths - no did found in configuration
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, loadDIDLengths_fails_noDidInConfig )
{
   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDCM_up { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   std::unique_ptr<ukernel::ConfigurationItem> didLengthsConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "AllDIDs" ) };

   ASSERT_NE( nullptr, configurationItemDCM_up );
   ASSERT_NE( nullptr, didLengthsConfigItem_up );

   ASSERT_EQ( DIA_SUCCESS, configurationItemDCM_up->addChild( didLengthsConfigItem_up ) );

   std::unique_ptr<ukernel::Configuration> cfg_up { std::make_unique<ukernel::Configuration>( "Test" ) };

   ASSERT_NE( nullptr, cfg_up );

   ASSERT_EQ( DIA_SUCCESS, cfg_up->addConfigItem( configurationItemDCM_up ) );
   ASSERT_EQ( DIA_SUCCESS, m_ConfigMgr_p->addConfiguration( "TestConfig", std::move( cfg_up ) ) );

   // clear the ROEManager cache
   m_ResponseOnEventManager_sp->m_didLength.clear();

   // expecting DIA_FAILED, could not find any did in configuration
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->loadDIDLengths() );
   EXPECT_EQ( 0U, m_ResponseOnEventManager_sp->m_didLength.size() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, loadDIDLengths - no id property in configuration
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, loadDIDLengths_fails_noIdPropInConfig )
{
   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDCM_up { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   std::unique_ptr<ukernel::ConfigurationItem> didLengthsConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "AllDIDs" ) };
   std::unique_ptr<ukernel::ConfigurationItem> diagDidTestItem_up { std::make_unique<ukernel::ConfigurationItem>( "DIDChild1" ) };

   ASSERT_NE( nullptr, configurationItemDCM_up );
   ASSERT_NE( nullptr, didLengthsConfigItem_up );
   ASSERT_NE( nullptr, diagDidTestItem_up );

   ASSERT_EQ( DIA_SUCCESS, didLengthsConfigItem_up->addChild( diagDidTestItem_up ) );

   ASSERT_EQ( DIA_SUCCESS, configurationItemDCM_up->addChild( didLengthsConfigItem_up ) );

   std::unique_ptr<ukernel::Configuration> cfg_up { std::make_unique<ukernel::Configuration>( "Test" ) };

   ASSERT_NE( nullptr, cfg_up );

   ASSERT_EQ( DIA_SUCCESS, cfg_up->addConfigItem( configurationItemDCM_up ) );

   ASSERT_EQ( DIA_SUCCESS, m_ConfigMgr_p->addConfiguration( "TestConfig", std::move( cfg_up ) ) );

   // clear the ROEManager cache
   m_ResponseOnEventManager_sp->m_didLength.clear();

   // expecting DIA_FAILED, could not find an ID property in configuration
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->loadDIDLengths() );
   EXPECT_EQ( 0U, m_ResponseOnEventManager_sp->m_didLength.size() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, loadDIDLengths - no minimumLength property in configuration
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, loadDIDLengths_fails_noMinLengthPropInConfig )
{
   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDCM_up { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   std::unique_ptr<ukernel::ConfigurationItem> didLengthsConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "AllDIDs" ) };
   std::unique_ptr<ukernel::ConfigurationItem> diagDidTestItem_up { std::make_unique<ukernel::ConfigurationItem>( "DIDChild1" ) };

   ASSERT_NE( nullptr, configurationItemDCM_up );
   ASSERT_NE( nullptr, didLengthsConfigItem_up );
   ASSERT_NE( nullptr, diagDidTestItem_up );

   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "id" ), static_cast<uint16_t>( 0xF18AU ) ) );

   ASSERT_EQ( DIA_SUCCESS, didLengthsConfigItem_up->addChild( diagDidTestItem_up ) );

   ASSERT_EQ( DIA_SUCCESS, configurationItemDCM_up->addChild( didLengthsConfigItem_up ) );

   std::unique_ptr<ukernel::Configuration> cfg_up { std::make_unique<ukernel::Configuration>( "Test" ) };

   ASSERT_NE( nullptr, cfg_up );

   ASSERT_EQ( DIA_SUCCESS, cfg_up->addConfigItem( configurationItemDCM_up ) );

   ASSERT_EQ( DIA_SUCCESS, m_ConfigMgr_p->addConfiguration( "TestConfig", std::move( cfg_up ) ) );

   // clear the ROEManager cache
   m_ResponseOnEventManager_sp->m_didLength.clear();

   // expecting DIA_FAILED, could not find a minimumLength property in configuration
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->loadDIDLengths() );
   EXPECT_EQ( 0U, m_ResponseOnEventManager_sp->m_didLength.size() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, loadDIDLengths - no maximumLength property in configuration
///
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, loadDIDLengths_fails_noMaxLengthPropInConfig )
{
   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDCM_up { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   std::unique_ptr<ukernel::ConfigurationItem> didLengthsConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "AllDIDs" ) };
   std::unique_ptr<ukernel::ConfigurationItem> diagDidTestItem_up { std::make_unique<ukernel::ConfigurationItem>( "DIDChild1" ) };

   ASSERT_NE( nullptr, configurationItemDCM_up );
   ASSERT_NE( nullptr, didLengthsConfigItem_up );
   ASSERT_NE( nullptr, diagDidTestItem_up );

   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "id" ), static_cast<uint16_t>( 0xF18AU ) ) );
   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "minimumLength" ), static_cast<uint32_t>( 4456U ) ) );

   ASSERT_EQ( DIA_SUCCESS, didLengthsConfigItem_up->addChild( diagDidTestItem_up ) );

   ASSERT_EQ( DIA_SUCCESS, configurationItemDCM_up->addChild( didLengthsConfigItem_up ) );

   std::unique_ptr<ukernel::Configuration> cfg_up { std::make_unique<ukernel::Configuration>( "Test" ) };

   ASSERT_NE( nullptr, cfg_up );

   ASSERT_EQ( DIA_SUCCESS, cfg_up->addConfigItem( configurationItemDCM_up ) );

   ASSERT_EQ( DIA_SUCCESS, m_ConfigMgr_p->addConfiguration( "TestConfig", std::move( cfg_up ) ) );

   // clear the ROEManager cache
   m_ResponseOnEventManager_sp->m_didLength.clear();

   // expecting DIA_FAILED, could not find a maximumLength property in configuration
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->loadDIDLengths() );
   EXPECT_EQ( 0U, m_ResponseOnEventManager_sp->m_didLength.size() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, loadDIDLengths - success
///
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, loadDIDLengths_success )
{
   // add a did in configuration
   UTResponseOnEventManager::ConfigDidEntry didEntry {
      didEntry.m_id        = static_cast<uint16_t>( 0xF18AU ),
      didEntry.m_minLength = static_cast<uint32_t>( 4456U ),
      didEntry.m_maxLength = static_cast<uint32_t>( 4458U )
   };

   test_addDidLengthsInConfiguration( didEntry );

   // clear the ROEManager cache
   m_ResponseOnEventManager_sp->m_didLength.clear();

   // expecting DIA_SUCCESS, all properties of the DIDs have been successfully read
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->loadDIDLengths() );

   // verify if the item was added into ROEManager cache
   std::map<uint16_t, std::pair<uint32_t, uint32_t>>::iterator it { m_ResponseOnEventManager_sp->m_didLength.find( didEntry.m_id ) };

   EXPECT_EQ( 1U, m_ResponseOnEventManager_sp->m_didLength.size() );
   EXPECT_EQ( true, it != m_ResponseOnEventManager_sp->m_didLength.end() );
   EXPECT_EQ( didEntry.m_minLength, it->second.first );
   EXPECT_EQ( didEntry.m_maxLength, it->second.second );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager vOnSessionChanged, never started
/// Expected result:
/// Return

TEST_F( UTResponseOnEventManager, vOnSessionChanged_never_started )
{
   // verify that the startROE event is not triggered
   EXPECT_CALL( *m_ResponseOnEventManager_sp, startAllSchedulers() ).Times( 0U );

   m_ResponseOnEventManager_sp->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager vOnSessionChanged, Nothing to do, ROE not previously started in the default session
/// Expected result:
/// Return

TEST_F( UTResponseOnEventManager, vOnSessionChanged_entered_default_session_false )
{
   // verify that the startROE event is not triggered
   EXPECT_CALL( *m_ResponseOnEventManager_sp, startAllSchedulers() ).Times( 0U );

   m_ResponseOnEventManager_sp->m_startedInSessionID = engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED;

   m_ResponseOnEventManager_sp->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager vOnSessionChanged, "start all schedulers", ( defaultSession == newSessionId ) && ( newSessionId != oldSessionId )
/// Expected result:
/// Return

TEST_F( UTResponseOnEventManager, vOnSessionChanged_start_success )
{
   // verify that the startROE event is triggered
   EXPECT_CALL( *m_ResponseOnEventManager_sp, startAllSchedulers() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_startedInSessionID = engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT;

   m_ResponseOnEventManager_sp->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager vOnSessionChanged, stop all schedulers, defaultSession != newSessionId, Session changed
/// Expected result:
/// Return

TEST_F( UTResponseOnEventManager, vOnSessionChanged_stop )
{
   // verify that the stopROE event is triggered
   EXPECT_CALL( *m_ResponseOnEventManager_sp, stopAllSchedulers() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_startedInSessionID = 1U;
   m_ResponseOnEventManager_sp->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_INVALID, engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager vOnSessionChanged, Nothing to do, default -> default"
/// Expected result:
/// Return

TEST_F( UTResponseOnEventManager, vOnSessionChanged_default_to_default )
{
   // verify that the startROE/stopROE events are not triggered
   EXPECT_CALL( *m_ResponseOnEventManager_sp, startAllSchedulers() ).Times( 0U );
   EXPECT_CALL( *m_ResponseOnEventManager_sp, stopAllSchedulers() ).Times( 0U );

   m_ResponseOnEventManager_sp->m_startedInSessionID = engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT;

   m_ResponseOnEventManager_sp->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, handleDefaultSessionActive - ROE shall not start since it was not previously started
/// Expected result:
/// Return

TEST_F( UTResponseOnEventManager, handleDefaultSessionActive_roeNotStarted_doNothing )
{
   // verify that the startROE event is not triggered since the ROE was not previously started
   EXPECT_CALL( *m_ResponseOnEventManager_sp, startAllSchedulers() ).Times( 0U );

   m_ResponseOnEventManager_sp->m_startedInSessionID = engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING;

   m_ResponseOnEventManager_sp->handleDefaultSessionActive();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, handleDefaultSessionActive - ROE tries to start but fails
/// Expected result:
/// Return

TEST_F( UTResponseOnEventManager, handleDefaultSessionActive_startAllSchedulers_fails )
{
   // verify that startAllSchedulers() is called and setup it to return DIA_FAILED
   EXPECT_CALL( *m_ResponseOnEventManager_sp, startAllSchedulers() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   m_ResponseOnEventManager_sp->m_startedInSessionID = engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT;

   m_ResponseOnEventManager_sp->handleDefaultSessionActive();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, handleDefaultSessionActive - ROE is successfully started
/// Expected result:
/// Return

TEST_F( UTResponseOnEventManager, handleDefaultSessionActive_startAllSchedulers_success )
{
   // verify that startAllSchedulers() is called and setup it to return DIA_SUCCESS
   EXPECT_CALL( *m_ResponseOnEventManager_sp, startAllSchedulers() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_startedInSessionID = engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT;

   m_ResponseOnEventManager_sp->handleDefaultSessionActive();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, handleDefaultSessionInactive - the ROE shall not start since it was not previously started
/// Expected result:
/// Return

TEST_F( UTResponseOnEventManager, handleDefaultSessionInactive_stopAllSchedulers_fails )
{
   // verify that stopAllSchedulers() is called and setup it to return DIA_FAILED
   EXPECT_CALL( *m_ResponseOnEventManager_sp, stopAllSchedulers() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   m_ResponseOnEventManager_sp->handleDefaultSessionInactive();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, handleDefaultSessionInactive - the ROE shall not start since it was not previously started
/// Expected result:
/// Return

TEST_F( UTResponseOnEventManager, handleDefaultSessionInactive_stopAllSchedulers_success )
{
   // verify that stopAllSchedulers() is called and setup it to return DIA_SUCCESS
   EXPECT_CALL( *m_ResponseOnEventManager_sp, stopAllSchedulers() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->handleDefaultSessionInactive();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, loadPersistedEvents - persistenceManager is nullptr
/// Expected result:
/// Return DIA_E_INVALID_POINTER

TEST_F( UTResponseOnEventManager, loadPersistedEvents_fails_nullPersistenceManager )
{
   persistence::MockPersistenceManager::preventSingletonCreation = true;

   ASSERT_EQ( nullptr, dia::persistence::getInstanceOfPersistenceManager() );

   // expecting DIA_E_INVALID_POINTER, persistenceManager is nullptr
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_ResponseOnEventManager_sp->loadPersistedEvents() );

   persistence::MockPersistenceManager::preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, loadPersistedEvents - succeeds: the ROE persistency file does not exist yet
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, loadPersistedEvents_succeeds_noPersistencyFileYet )
{
   ASSERT_NE( nullptr, m_MockPersistenceManager_p );

   std::shared_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_sp { std::make_shared<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_sp );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_sp );
   ASSERT_NE( nullptr, m_ResponseOnEventManager_sp->m_schedulerDID_sp );

   EXPECT_CALL( *m_MockPersistenceManager_p, load( _, _ ) ).Times( 1U ).WillOnce( Return( DIA_E_FILE_DOES_NOT_EXIST ) );

   // expecting DIA_SUCCESS, the persistency file does not exist yet (i.e. first startup)
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->loadPersistedEvents() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, loadPersistedEvents - fails: could not read the persistency file
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, loadPersistedEvents_load_fails )
{
   ASSERT_NE( nullptr, m_MockPersistenceManager_p );

   std::shared_ptr<MockResponseOnEventDIDScheduler> mock_didScheduler_sp { std::make_shared<MockResponseOnEventDIDScheduler>() };

   ASSERT_NE( nullptr, mock_didScheduler_sp );

   m_ResponseOnEventManager_sp->m_schedulerDID_sp = std::move( mock_didScheduler_sp );
   ASSERT_NE( nullptr, m_ResponseOnEventManager_sp->m_schedulerDID_sp );

   EXPECT_CALL( *m_MockPersistenceManager_p, load( _, _ ) ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   // expecting DIA_FAILED, an error occurred when reading from the persistency file
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->loadPersistedEvents() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, loadPersistedEvents - failed to resumeProcessingAtStartup
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, loadPersistedEvents_resumeProcessingAtStartup_fails )
{
   ASSERT_NE( nullptr, dia::persistence::getInstanceOfPersistenceManager() );

   EXPECT_CALL( *m_MockPersistenceManager_p, load( _, _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_startedByTesterSA.exchange( 0x767U );

   UTResponseOnEventManager::setQueryEngineServerFailed = true;

   ASSERT_EQ( false, m_ResponseOnEventManager_sp->saveCurrentSessionID() );

   // expecting DIA_SUCCESS, the ROE events were read from persistency
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->loadPersistedEvents() );

   UTResponseOnEventManager::setQueryEngineServerFailed = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, loadPersistedEvents - successfully loaded the ROE events from persistency
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, loadPersistedEvents_success )
{
   ASSERT_NE( nullptr, dia::persistence::getInstanceOfPersistenceManager() );

   EXPECT_CALL( *m_MockPersistenceManager_p, load( _, _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_ResponseOnEventManager_sp->m_startedByTesterSA.exchange( 0x0U );

   // expecting DIA_SUCCESS, the ROE events were read from persistency
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->loadPersistedEvents() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, resumeProcessingAtStartup - no events loaded from persistency
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, resumeProcessingAtStartup_success_noEventsToResume )
{
   m_ResponseOnEventManager_sp->m_startedByTesterSA.exchange( 0x0U );

   // expecting DIA_SUCCESS, there are no ROE events to resume
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->resumeProcessingAtStartup() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, resumeProcessingAtStartup - failed to save the current session ID
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, resumeProcessingAtStartup_saveCurrentSession_fails )
{
   m_ResponseOnEventManager_sp->m_startedByTesterSA.exchange( 0x767U );

   UTResponseOnEventManager::setQueryEngineServerFailed = true;

   // expecting DIA_FAILED, could not save the current session ID
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->resumeProcessingAtStartup() );

   UTResponseOnEventManager::setQueryEngineServerFailed = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, resumeProcessingAtStartup - failed to start RoE
/// Expected result:
/// Return DIA_FAILED

TEST_F( UTResponseOnEventManager, resumeProcessingAtStartup_startRoE_fails )
{
   m_ResponseOnEventManager_sp->m_startedByTesterSA.exchange( 0x767U );

   UTResponseOnEventManager::setQueryEngineServerFailed = false;

   EXPECT_CALL( *m_ResponseOnEventManager_sp, startAllSchedulers() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   // expecting DIA_FAILED, coud not start the ROE schedulers
   EXPECT_EQ( DIA_FAILED, m_ResponseOnEventManager_sp->resumeProcessingAtStartup() );

   UTResponseOnEventManager::setQueryEngineServerFailed = true;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager, resumeProcessingAtStartup - successfully resumed the ROE processing at startup
/// Expected result:
/// Return DIA_SUCCESS

TEST_F( UTResponseOnEventManager, resumeProcessingAtStartup_success )
{
   m_ResponseOnEventManager_sp->m_startedByTesterSA.exchange( 0x767U );

   UTResponseOnEventManager::setQueryEngineServerFailed = false;

   EXPECT_CALL( *m_ResponseOnEventManager_sp, startAllSchedulers() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   // expecting DIA_SUCCESS, ROE processing is successfully resumed
   EXPECT_EQ( DIA_SUCCESS, m_ResponseOnEventManager_sp->resumeProcessingAtStartup() );

   UTResponseOnEventManager::setQueryEngineServerFailed = true;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROEManager setCreateDIDCollectionStrategyFunction
/// Expected result:
/// nullptr

TEST_F( UTResponseOnEventManager, setCreateDIDCollectionStrategyFunction_nullptr )
{
   m_ResponseOnEventManager_sp->setCreateDIDCollectionStrategyFunction( []()
         {
            return nullptr;
         } );

   EXPECT_EQ( nullptr, m_ResponseOnEventManager_sp->m_createDIDReadStrategy_fn() );
}

} // namespace roe

} // namespace dia
