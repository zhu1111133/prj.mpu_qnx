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
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockEngineServer.h>
#include <dia_MockServiceAccessInfo.h>
#include <dia_SessionInfo.h>
#include <dia_defsUds.h>
#include <dia_security.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers

using namespace ::testing;
namespace dia {

namespace engine {

class UTSessionInfo
   : public ::testing::Test
{
public:
   void SetUp() override
   {
   };

   void TearDown() override
   {
   };

   std::shared_ptr<ServiceAccessInfo> fakeGetServiceConfigurationNotSupported( uint8_t const f_SvcId, uint8_t f_sessionID, tDiaResult& f_errorCode )
   {
      (void) f_SvcId;
      (void) f_sessionID;
      f_errorCode = DIA_E_ACCESS_SERVICE_NOT_SUPPORTED;

      return m_mockServiceAccessInfo_sp;
   }

protected:
   std::shared_ptr<engine::MockServiceAccessInfo> m_mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };
};

// ----------------------------------------------------------------------------------------------------------------- //
class TestSessionInfo
   : public SessionInfo
{
public:
   TestSessionInfo( uint8_t const f_svcId )
      : SessionInfo( f_svcId )
   {
   }

   tDiaResult handleErrorCode( tDiaResult const f_errorCode, uint8_t const f_sessionId, bool& f_svcSupportedInSession )
   {
      return SessionInfo::handleErrorCode( f_errorCode, f_sessionId, f_svcSupportedInSession );
   }

   void setServiceAccessInfoForCurSession( std::shared_ptr<ServiceAccessInfo> f_serviceAccessInfoForCurSession )
   {
      m_serviceAccessInfoForCurSession = f_serviceAccessInfoForCurSession;
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSessionInfo, test_InitValues )
{
   TestSessionInfo testObject( 1U );

   EXPECT_FALSE( testObject.getInfoValid() );
   EXPECT_EQ( 0U, testObject.getCurSessionId() );
   EXPECT_EQ( 0U, testObject.getPrevSessionId() );
   EXPECT_FALSE( testObject.getSecurityAccessConfigured() );
   EXPECT_FALSE( testObject.getSvcSupported() );
   EXPECT_FALSE( testObject.getSvcSupportedInCurSession() );
   EXPECT_FALSE( testObject.getSvcSupportedInPrevSession() );

   // call for code coverage with invalid values
   testObject.trace();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSessionInfo, test_trace )
{
   TestSessionInfo testObject( 1U );

   std::shared_ptr<ServiceAccessInfo> serviceAccessInfoForCurSession { std::make_shared<ServiceAccessInfo>() };

   testObject.setServiceAccessInfoForCurSession( serviceAccessInfoForCurSession );

   // call for code coverage with invalid values
   testObject.trace();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSessionInfo, test_getSecurityAccessConfigured_InvalidSecLevels )
{
   TestSessionInfo testObject( 1U );

   uint8_t const                      sid { 133U };
   uint8_t const                      didLen { 1U };
   std::vector<uint8_t> const         sessions {};
   std::vector<UID> const             secLevels { 0U, 0U };
   uint32_t const                     minBytes { 0U };
   uint32_t const                     maxBytes { 10U };
   std::shared_ptr<ServiceAccessInfo> serviceAccessInfoForCurSession { std::make_shared<ServiceAccessInfo>( sid, didLen, sessions,
                                                                                                            secLevels, minBytes, maxBytes ) };

   testObject.setServiceAccessInfoForCurSession( serviceAccessInfoForCurSession );

   EXPECT_FALSE( testObject.getSecurityAccessConfigured() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSessionInfo, test_getSecurityAccessConfigured_ValidSecLevels )
{
   TestSessionInfo testObject( 1U );

   uint8_t const                      sid { 133U };
   uint8_t const                      didLen { 1U };
   std::vector<uint8_t> const         sessions {};
   std::vector<UID> const             secLevels { 0U, 0xD8D5567FU };
   uint32_t const                     minBytes { 0U };
   uint32_t const                     maxBytes { 10U };
   std::shared_ptr<ServiceAccessInfo> serviceAccessInfoForCurSession { std::make_shared<ServiceAccessInfo>( sid, didLen, sessions,
                                                                                                            secLevels, minBytes, maxBytes ) };

   testObject.setServiceAccessInfoForCurSession( serviceAccessInfoForCurSession );

   EXPECT_TRUE( testObject.getSecurityAccessConfigured() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSessionInfo, test_SetValues_WithEngineServerNullptr )
{
   TestSessionInfo testObject( 1U );

   EngineServer* engineServer_p { nullptr };
   uint8_t       newSessionId = 1U;
   uint8_t       oldSessionId = 1U;

   EXPECT_EQ( DIA_FAILED, testObject.set( engineServer_p, newSessionId, oldSessionId ) );

   EXPECT_FALSE( testObject.getInfoValid() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSessionInfo, test_handleErrorCode_SUCCESS )
{
   TestSessionInfo  testObject( 133U );
   tDiaResult const errorCode { DIA_SUCCESS };
   uint8_t const    sessionId { 1U };
   bool             svcSupportedInSession { false };

   EXPECT_EQ( DIA_SUCCESS, testObject.handleErrorCode( errorCode, sessionId, svcSupportedInSession ) );
   EXPECT_TRUE( svcSupportedInSession );
   EXPECT_TRUE( testObject.getSvcSupported() );
}


// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSessionInfo, test_handleErrorCode_DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION )
{
   TestSessionInfo  testObject( 133U );
   tDiaResult const errorCode { DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION };
   uint8_t const    sessionId { 1U };
   bool             svcSupportedInSession { false };

   EXPECT_EQ( DIA_SUCCESS, testObject.handleErrorCode( errorCode, sessionId, svcSupportedInSession ) );
   EXPECT_FALSE( svcSupportedInSession );
   EXPECT_TRUE( testObject.getSvcSupported() );
}


// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSessionInfo, test_handleErrorCode_DIA_E_ACCESS_SERVICE_NOT_SUPPORTED )
{
   TestSessionInfo  testObject( 133U );
   tDiaResult const errorCode { DIA_E_ACCESS_SERVICE_NOT_SUPPORTED };
   uint8_t const    sessionId { 1U };
   bool             svcSupportedInSession { false };

   EXPECT_EQ( DIA_SUCCESS, testObject.handleErrorCode( errorCode, sessionId, svcSupportedInSession ) );
   EXPECT_FALSE( svcSupportedInSession );
   EXPECT_FALSE( testObject.getSvcSupported() );
}


// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSessionInfo, test_handleErrorCode_INVALID )
{
   TestSessionInfo  testObject( 133U );
   tDiaResult const errorCode { DIA_E_INVALID_POINTER };
   uint8_t const    sessionId { 1U };
   bool             svcSupportedInSession { false };

   EXPECT_EQ( DIA_FAILED, testObject.handleErrorCode( errorCode, sessionId, svcSupportedInSession ) );
   EXPECT_FALSE( svcSupportedInSession );
   EXPECT_FALSE( testObject.getSvcSupported() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSessionInfo, test_SetValues_WithValidEngineServer )
{
   TestSessionInfo               testObject( 1U );
   MockEngineServerConfiguration mockEngineServerConfiguration;

   EXPECT_CALL( mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Invoke( this, &UTSessionInfo::fakeGetServiceConfigurationNotSupported ) );

   EngineServer* engineServer_p { new dia_MockEngineServer( "MyMockEngineServer", mockEngineServerConfiguration ) };
   uint8_t       newSessionId = 2U;
   uint8_t       oldSessionId = 1U;

   EXPECT_EQ( DIA_SUCCESS, testObject.set( engineServer_p, newSessionId, oldSessionId ) );

   EXPECT_TRUE( testObject.getInfoValid() );
   EXPECT_EQ( 2U, testObject.getCurSessionId() );
   EXPECT_EQ( 1U, testObject.getPrevSessionId() );

   EXPECT_FALSE( testObject.getSecurityAccessConfigured() );
   EXPECT_FALSE( testObject.getSvcSupported() );
   EXPECT_FALSE( testObject.getSvcSupportedInCurSession() );
   EXPECT_FALSE( testObject.getSvcSupportedInPrevSession() );

   // call for code coverage with valid values
   testObject.trace();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSessionInfo, test_SetValues_WithValidEngineServerConfiguredSecAccess )
{
   TestSessionInfo               testObject( 133U );
   MockEngineServerConfiguration mockEngineServerConfiguration;

   EXPECT_CALL( mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Invoke( this, &UTSessionInfo::fakeGetServiceConfigurationNotSupported ) );

   std::vector<uint8_t> vec;

   vec.push_back( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT );     //add default session
   vec.push_back( defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING ); //add programming session (none default session)
   vec.push_back( defsUds::DIA_C_U8_UDS_SESSION_EXTENDED );    //add extended session (none default session)

   mockEngineServerConfiguration.loadSessions( vec );

   uint8_t              sid { 0U };
   uint16_t             did { 0U };
   uint16_t             didLen { 1U };
   uint8_t              runLevel { 0U };
   std::vector<uint8_t> supportedSessions { vec };
   std::vector<UID>     supportedSecurityLevels { 133, security::DIA_UID_SECURITY_LEVEL_UNIT_TEST };

   std::vector<EngineServerConfiguration::ServiceDataItem> srvDataRep;
   EngineServerConfiguration::ServiceDataItem              item( sid, did, didLen, runLevel, supportedSessions, supportedSecurityLevels );

   srvDataRep.push_back( item );

   ServiceAccessInfo myTestAccessInfo = ServiceAccessInfo( 0x10, 0, 0, 1, { 0x01, 0x60 }, { 5, 6 }, 1, 100 );

   myTestAccessInfo.setSecurityLevels( { security::DIA_UID_SECURITY_LEVEL_UNIT_TEST } );

#if 0
   static EngineServerConfiguration::ServiceDataItem serviceDataInfoRep[] = {
//   SID                                        DID     DIDlen RunLevel              SupportedSessions           SupportedSecurityLevels
      { DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING, 0x0001, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x02, 0x03, 0x60 }, { security::DIA_UID_SECURITY_LEVEL_UNIT_TEST } }
   };
#endif
   mockEngineServerConfiguration.loadServiceInfo( srvDataRep );


   EngineServer* engineServer_p { new dia_MockEngineServer( "MyMockEngineServer", mockEngineServerConfiguration ) };
   uint8_t       newSessionId = 2U;
   uint8_t       oldSessionId = 1U;

//   EXPECT_CALL( *engineServer_p, getServerConfiguration() ).Times( 2 );
//   EXPECT_CALL( *engineServer_p, getServerConfiguration() ).WillRepeatedly( Return( mockEngineServerConfiguration ) );
//TODO   EXPECT_CALL( mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).Times( 2 ).WillRepeatedly( Return( nullptr ) );

   EXPECT_EQ( DIA_SUCCESS, testObject.set( engineServer_p, newSessionId, oldSessionId ) );

   EXPECT_TRUE( testObject.getInfoValid() );
   EXPECT_EQ( 2U, testObject.getCurSessionId() );
   EXPECT_EQ( 1U, testObject.getPrevSessionId() );

   EXPECT_FALSE( testObject.getSecurityAccessConfigured() );
   EXPECT_FALSE( testObject.getSvcSupported() );
   EXPECT_FALSE( testObject.getSvcSupportedInCurSession() );
   EXPECT_FALSE( testObject.getSvcSupportedInPrevSession() );

   // call for code coverage with valid values
   testObject.trace();
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
