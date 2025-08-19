/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_ServiceHandler.h>
#include <dia_LookupKey.h>
#include <dia_MockPropertyManager.h>
#include <dia_MockConfigurationManager.h>
#include <dia_PropertyBagRAM.h>

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

// C++ standard library headers
#include <limits.h>


using namespace ::testing;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::SetArgReferee;

namespace dia {

namespace engine {

class dia_TestServiceHandler
   : public ServiceHandler
{
public:
   //! default class constructor
   dia_TestServiceHandler()
   {
   }

   //! class constructor ( that takes a name )
   dia_TestServiceHandler( const char* f_name_p )
      : ServiceHandler( f_name_p )
   {
   }

   //! class constructor ( that takes a name )
   dia_TestServiceHandler( const char* f_name_p, uint32_t f_timeoutVal )
      : ServiceHandler( f_name_p, f_timeoutVal )
   {
   }

   //! class destructor
   ~dia_TestServiceHandler() override
   {
   }

   //! method case if the processing timer has been elapsed
   virtual void vOnTimeout()
   {
   }

   //! method case if the processing was cancelled
   virtual void vOnCancel()
   {
   }

   //! setup a lookup key for the lookup table
   virtual tDiaResult makeLookupKeys( std::vector<LookupKey*>& f_keys_r )
   {
      if( mLookupKeys.empty() )
      {
         mLookupKeys.push_back( new LookupKey( 0x22U, (uint16_t) 0x0102U ) );
      }
      f_keys_r = mLookupKeys;

      return dia::DIA_SUCCESS;
   }
};

//-----------------------------------------------------------------------------

class dia_UTServiceHandler
   : public ::testing::Test
{
public:
   //! setup
   void SetUp() override;

   //! Teardown
   void TearDown() override;

protected:
   props::MockPropertyManager* m_propMgr_p { nullptr };
};

//-----------------------------------------------------------------------------

void dia_UTServiceHandler::SetUp()
{
   m_propMgr_p = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();
   ASSERT_NE( nullptr, m_propMgr_p );
   m_propMgr_p->loadProperties( props::aCommonPropData );
   m_propMgr_p->addPropertyBag( new props::PropertyBagRAM );
}

//-----------------------------------------------------------------------------

void dia_UTServiceHandler::TearDown()
{
   props::releaseInstanceOfPropertyManager();
}

//-----------------------------------------------------------------------------

/// Description:
///    Call cancel timeout method (not implemented in base class)
///
/// Expected result:
///    nothing should happen
TEST_F( dia_UTServiceHandler, vOnCancellingTimeout )
{
   dia_TestServiceHandler srvHandler( "MyTestHandler" );

   srvHandler.vOnCancellingTimeout();
}

//-----------------------------------------------------------------------------

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( dia_UTServiceHandler, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   ServiceHandler::mMaxProcessingTime = DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32;

   std::vector<tArgsType> vecArgs;
   dia_TestServiceHandler srvHandler;

   srvHandler.ServiceHandler::vOnTimeout();
   srvHandler.ServiceHandler::vOnCancel();
   srvHandler.vProcessRequest( vecArgs );

   std::vector<tArgsType> filledVecArgs { 1L, 2L };

   srvHandler.vProcessRequest( filledVecArgs );
   srvHandler.vOnCompRes( nullptr );
   srvHandler.vOnCallBack( nullptr, 0U );
   EXPECT_EQ( false, srvHandler.bOnNewReq( nullptr, 0U ) );
   srvHandler.vOnBeginPpg();
   EXPECT_EQ( DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32, srvHandler.getProcessingTimeoutValue() );
   srvHandler.vPreProcessRequest();
   srvHandler.postProcessRequest();
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandler, DefaultConstructor )
{
   dia_TestServiceHandler srvHandler;

   EXPECT_EQ( nullptr, srvHandler.getName() );
   EXPECT_EQ( false, srvHandler.hasSpecificTimeoutValue() );
   //mMaxProcessingTime is returned when no specific time is given in the constructor
   EXPECT_EQ( ServiceHandler::mMaxProcessingTime, srvHandler.getProcessingTimeoutValue() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandler, Constructor_WithNameAndDefaultTimeout )
{
   dia_TestServiceHandler srvHandler( "MyTestHandler" );

   EXPECT_STREQ( "MyTestHandler", srvHandler.getName() );
   EXPECT_EQ( false, srvHandler.hasSpecificTimeoutValue() );

   //mMaxProcessingTime is returned when no specific time is given in the constructor
   EXPECT_EQ( ServiceHandler::mMaxProcessingTime, srvHandler.getProcessingTimeoutValue() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandler, Constructor_WithNameAndSpecificTimeout )
{
   dia_TestServiceHandler srvHandler( "MyTestHandler", 2000U );

   EXPECT_STREQ( "MyTestHandler", srvHandler.getName() );
   EXPECT_EQ( true, srvHandler.hasSpecificTimeoutValue() );
   EXPECT_EQ( 2000U, srvHandler.getProcessingTimeoutValue() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandler, Constructor_ConfigurationManager_nullptr )
{
   bool preventOri { ukernel::MockConfigurationManager::preventSingletonCreation };
   bool useMockOri { ukernel::MockConfigurationManager::useMockSingleton };

   ukernel::MockConfigurationManager::preventSingletonCreation = true;
   ukernel::MockConfigurationManager::useMockSingleton         = true;

   dia_TestServiceHandler srvHandler {};

   ukernel::MockConfigurationManager::preventSingletonCreation = preventOri;
   ukernel::MockConfigurationManager::useMockSingleton         = useMockOri;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandler, MakeLookupKeys )
{
   dia_TestServiceHandler  srvHandler( "MyTestHandler", 2000U );
   std::vector<LookupKey*> keys;

   EXPECT_EQ( dia::DIA_SUCCESS, srvHandler.makeLookupKeys( keys ) );
   EXPECT_EQ( 1U, keys.size() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandler, calculateAndSetProcessingTimeoutValue_InfiniteMaxResponse )
{
   dia_TestServiceHandler srvHandler( "MyTestHandler" );

   EXPECT_EQ( false, srvHandler.hasSpecificTimeoutValue() );

   uint16_t p2CounterMax { 0xFFU };

   EXPECT_CALL( *m_propMgr_p, getProperty( _, ::testing::A<props::tPropBackendU16&>() ) ).WillOnce( DoAll( SetArgReferee<1>( p2CounterMax ), Return( DIA_SUCCESS ) ) );

   uint32_t p2ExtValueReducedByThreshold { 4500U };
   uint32_t expectedProcessingTimeoutValue { 0U };

   srvHandler.calculateAndSetProcessingTimeoutValue( p2ExtValueReducedByThreshold );
   EXPECT_EQ( expectedProcessingTimeoutValue, srvHandler.getProcessingTimeoutValue() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandler, calculateAndSetProcessingTimeoutValue_FiniteMaxResponse )
{
   dia_TestServiceHandler srvHandler( "MyTestHandler" );

   EXPECT_EQ( false, srvHandler.hasSpecificTimeoutValue() );

   uint16_t p2CounterMax { 0x06U };

   EXPECT_CALL( *m_propMgr_p, getProperty( _, ::testing::A<props::tPropBackendU16&>() ) ).WillOnce( DoAll( SetArgReferee<1>( p2CounterMax ), Return( DIA_SUCCESS ) ) );

   uint32_t p2ExtValueReducedByThreshold { 4500U };
   uint32_t expectedProcessingTimeoutValue { ( p2CounterMax * p2ExtValueReducedByThreshold ) };

   srvHandler.calculateAndSetProcessingTimeoutValue( p2ExtValueReducedByThreshold );
   EXPECT_EQ( expectedProcessingTimeoutValue, srvHandler.getProcessingTimeoutValue() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandler, calculateAndSetProcessingTimeoutValue_FiniteMaxResponse_P2 )
{
   dia_TestServiceHandler srvHandler( "MyTestHandler" );

   EXPECT_EQ( false, srvHandler.hasSpecificTimeoutValue() );

   uint16_t p2CounterMax { 0x08U };

   EXPECT_CALL( *m_propMgr_p, getProperty( _, ::testing::A<props::tPropBackendU16&>() ) ).WillOnce( DoAll( SetArgReferee<1>( p2CounterMax ), Return( DIA_SUCCESS ) ) );

   uint32_t p2ExtValueReducedByThreshold { 8000U };
   uint32_t expectedProcessingTimeoutValue { ( p2CounterMax * p2ExtValueReducedByThreshold ) };

   srvHandler.calculateAndSetProcessingTimeoutValue( p2ExtValueReducedByThreshold );
   EXPECT_EQ( expectedProcessingTimeoutValue, srvHandler.getProcessingTimeoutValue() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test successful execution of setSpecificProcessingTimeoutValue
///
/// Expected result:
///    ProcessingTimeoutValue was set
TEST_F( dia_UTServiceHandler, setSpecificProcessingTimeoutValueSuccess )
{
   dia_TestServiceHandler srvHandler( "MyTestHandler", 2000U );

   EXPECT_EQ( 2000U, srvHandler.getProcessingTimeoutValue() );
   srvHandler.setSpecificProcessingTimeoutValue( 1000U );
   EXPECT_EQ( 1000U, srvHandler.getProcessingTimeoutValue() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test successful execution of setName
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( dia_UTServiceHandler, setNameSuccess )
{
   dia_TestServiceHandler srvHandler( "MyTestHandler", 2000U );

   EXPECT_EQ( "MyTestHandler", srvHandler.getName() );
   EXPECT_EQ( DIA_SUCCESS, srvHandler.setName( "MyNewTestHandler" ) );
   EXPECT_EQ( "MyNewTestHandler", srvHandler.getName() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test successful execution of calculateAndSetProcessingTimeoutValue despite overflow
///
/// Expected result:
///    mMaxProcessingTime is set to DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32
TEST_F( dia_UTServiceHandler, calculateAndSetProcessingTimeoutValueOverflow )
{
   dia_TestServiceHandler srvHandler( "MyTestHandler" );

   EXPECT_EQ( false, srvHandler.hasSpecificTimeoutValue() );

   uint16_t p2CounterMax { 0x02U };

   EXPECT_EQ( DIA_SUCCESS, m_propMgr_p->setProperty( dia::props::DIA_PROP_MAX_RESPONSE_PENDING_NRC, static_cast<uint64_t>( p2CounterMax ) ) );
   srvHandler.calculateAndSetProcessingTimeoutValue( ( UINT32_MAX / 2U ) + 1U );

   EXPECT_EQ( DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32, srvHandler.getProcessingTimeoutValue() );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
