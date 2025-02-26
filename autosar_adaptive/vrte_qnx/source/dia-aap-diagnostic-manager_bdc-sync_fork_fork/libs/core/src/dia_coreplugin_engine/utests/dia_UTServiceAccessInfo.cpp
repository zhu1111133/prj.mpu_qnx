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
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "gtest/gtest.h"

#include <dia_ServiceAccessInfo.h>
#include <dia_defsUds.h>
#include <dia_SecurityLevelConfiguration.h>
#include <dia_MockSecurityLevel.h>
#include <dia_SecurityLevel.h>

using namespace ::testing;

namespace dia {

namespace engine {

// ----------------------------------------------------------------------------------------------------------------- //

class UTServiceAccessInfo
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTServiceAccessInfo::SetUp( void )
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTServiceAccessInfo::TearDown( void )
{
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTServiceAccessInfo, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   ServiceAccessInfo myTestAccessInfo { ServiceAccessInfo( 0x10U, 0U, 0U, 1U, { 0x01U, 0x60U }, { 5U, 6U }, 1U, 100U ) };

   // setSecurityLevels with empty vector. Nothing should happen
   myTestAccessInfo.setSecurityLevels( {} );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successfull execution of the different constructors
///
/// Expected result:
///    Constructors create valid objects
TEST_F( UTServiceAccessInfo, ConstructorsSuccess )
{
   uint32_t                                          defaultMinLength { 0U };
   uint32_t                                          minLength { 1U };
   uint32_t                                          maxLength { 100U };
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap { { 0U, { minLength, maxLength } } };
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesRespLengthMap { { 0U, { minLength, maxLength } } };

   uint8_t              sid { 0x10U };
   uint16_t             did { 0U };
   uint8_t              didLen { 0U };
   uint8_t              runLevel { 1U };
   std::vector<uint8_t> sessions { 0x1U, 0x6U };
   std::vector<UID>     secLevels { 5U, 6U };

   ServiceAccessInfo myTestAccessInfo1 { ServiceAccessInfo( sid, did, didLen, runLevel, sessions, secLevels, minLength, maxLength ) };

   EXPECT_NE( nullptr, &myTestAccessInfo1 );

   EXPECT_EQ( minLength, myTestAccessInfo1.getMinBytes() );
   EXPECT_EQ( defaultMinLength, myTestAccessInfo1.getMinRespBytes() );
   EXPECT_EQ( maxLength, myTestAccessInfo1.getMaxBytes() );

   ServiceAccessInfo myTestAccessInfo2 { ServiceAccessInfo( sid, didLen, sessions, secLevels, minLength, maxLength ) };

   EXPECT_NE( nullptr, &myTestAccessInfo2 );

   EXPECT_EQ( minLength, myTestAccessInfo2.getMinBytes() );
   EXPECT_EQ( defaultMinLength, myTestAccessInfo2.getMinRespBytes() );
   EXPECT_EQ( maxLength, myTestAccessInfo2.getMaxBytes() );

   ServiceAccessInfo myTestAccessInfo3 { ServiceAccessInfo( sid, didLen, sessions, secLevels, bytesLengthMap ) };

   EXPECT_NE( nullptr, &myTestAccessInfo3 );

   EXPECT_EQ( minLength, myTestAccessInfo3.getMinBytes() );
   EXPECT_EQ( defaultMinLength, myTestAccessInfo3.getMinRespBytes() );
   EXPECT_EQ( maxLength, myTestAccessInfo3.getMaxBytes() );

   ServiceAccessInfo myTestAccessInfo4 { ServiceAccessInfo( sid, did, didLen, runLevel, { 0x01U, 0x60U }, { 5U, 6U }, bytesLengthMap ) };

   EXPECT_NE( nullptr, &myTestAccessInfo4 );

   EXPECT_EQ( minLength, myTestAccessInfo4.getMinBytes() );
   EXPECT_EQ( defaultMinLength, myTestAccessInfo4.getMinRespBytes() );
   EXPECT_EQ( maxLength, myTestAccessInfo4.getMaxBytes() );

   ServiceAccessInfo myTestAccessInfo5 { ServiceAccessInfo( sid, did, didLen, runLevel, sessions, secLevels, bytesLengthMap, bytesRespLengthMap ) };

   EXPECT_NE( nullptr, &myTestAccessInfo5 );
   EXPECT_EQ( minLength, myTestAccessInfo5.getMinBytes() );
   // here we get the correct MinRespBytes minLength, because we set it in the constructor
   EXPECT_EQ( minLength, myTestAccessInfo5.getMinRespBytes() );
   EXPECT_EQ( maxLength, myTestAccessInfo5.getMaxBytes() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successfull execution of setSessions
///
/// Expected result:
///    Sessions are set
TEST_F( UTServiceAccessInfo, setSessionsSuccess )
{
   ServiceAccessInfo myTestAccessInfo { ServiceAccessInfo( 0x10U, 0U, 0U, 1U, { 0x01U, 0x60U }, { 5U, 6U }, 1U, 100U ) };

   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01U ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60U ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( 0x02U ) );

   myTestAccessInfo.setSessions( { 0x01U, 0x02U, 0x60U } );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01U ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60U ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x02U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that setSessions fails when vector is empty
///
/// Expected result:
///    No change of the sessions
TEST_F( UTServiceAccessInfo, setSessionsEmptyVector )
{
   std::vector<uint8_t> const myTestsessions;
   ServiceAccessInfo          myTestAccessInfo { ServiceAccessInfo( 0x10U, 0U, 0U, 1U, { 0x01U, 0x60U }, { 5U, 6U }, 1U, 100U ) };

   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01U ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60U ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( 0x02U ) );

   myTestAccessInfo.setSessions( myTestsessions );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01U ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60U ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( 0x02U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that setSessions fails when Session is invalid
///
/// Expected result:
///    No change of the sessions
TEST_F( UTServiceAccessInfo, setSessionsInvalidSession )
{
   ServiceAccessInfo myTestAccessInfo { ServiceAccessInfo( 0x10U, 0U, 0U, 1U, { 0x01U, 0x60U }, { 5U, 6U }, 1U, 100U ) };

   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01U ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60U ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( defsUds::DIA_C_U8_UDS_SESSION_INVALID ) );

   myTestAccessInfo.setSessions( { defsUds::DIA_C_U8_UDS_SESSION_INVALID } );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01U ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60U ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( defsUds::DIA_C_U8_UDS_SESSION_INVALID ) );
}


// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successfull execution of addSession
///
/// Expected result:
///    Session was succesfully added
TEST_F( UTServiceAccessInfo, addSessionSuccess )
{
   ServiceAccessInfo myTestAccessInfo { ServiceAccessInfo( 0x10U, 0U, 0U, 1U, { 0x01U, 0x60U }, { 5U, 6U }, 1U, 100U ) };

   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01U ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60U ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( 0x02U ) );

   myTestAccessInfo.addSession( { 0x02U } );
   myTestAccessInfo.addSession( { 0x02U } );  // check double adding
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01U ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60U ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x02U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that addSession fails when session is invalid
///
/// Expected result:
///    Session was succesfully added
TEST_F( UTServiceAccessInfo, addSessionInvalidSession )
{
   ServiceAccessInfo myTestAccessInfo { ServiceAccessInfo( 0x10, 0, 0, 1, { 0x01, 0x60 }, { 5, 6 }, 1, 100 ) };

   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01U ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60U ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( 0x00U ) );

   myTestAccessInfo.addSession( { 0x00U } );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01U ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60U ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( 0x00U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successfull execution of setSecurityLevels
///
/// Expected result:
///    Security levels are set
TEST_F( UTServiceAccessInfo, setSecurityLevelsSuccess )
{
   security::SecurityLevelConfiguration         levelConfig;
   std::shared_ptr<security::MockSecurityLevel> secLevel { new security::MockSecurityLevel( "DIA_SECURITY_LEVEL_UNIT_TEST", levelConfig ) };
   // DIA_SECURITY_LEVEL_PROJECT_01
   // DIA_SECURITY_LEVEL_UNIT_TEST
   std::list<std::shared_ptr<security::SecurityLevel>> securityLevels;

   securityLevels.push_back( secLevel );

   auto myTestAccessInfo = ServiceAccessInfo( 0x10U, 0U, 0U, 1U, { 0x01U, 0x60U }, { 5U, 6U }, 1U, 100U );

   EXPECT_EQ( false, myTestAccessInfo.checkSecurityLevels( securityLevels ) );

   myTestAccessInfo.setSecurityLevels( { security::DIA_UID_SECURITY_LEVEL_UNIT_TEST } );
   myTestAccessInfo.setSecurityLevels( { security::DIA_UID_SECURITY_LEVEL_UNIT_TEST } ); // check double setting
   EXPECT_EQ( true, myTestAccessInfo.checkSecurityLevels( securityLevels ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successfull execution of addSecurityLevel
///
/// Expected result:
///    Security level was added
TEST_F( UTServiceAccessInfo, addSecurityLevelSuccess )
{
   security::SecurityLevelConfiguration                levelConfig;
   std::shared_ptr<security::MockSecurityLevel>        secLevel { new security::MockSecurityLevel( "DIA_SECURITY_LEVEL_UNIT_TEST", levelConfig ) };
   std::list<std::shared_ptr<security::SecurityLevel>> securityLevels;

   securityLevels.push_back( secLevel );

   auto myTestAccessInfo = ServiceAccessInfo( 0x10U, 0U, 0U, 1U, { 0x01U, 0x60U }, { 5U, 6U }, 1U, 100U );

   EXPECT_EQ( false, myTestAccessInfo.checkSecurityLevels( securityLevels ) );

   myTestAccessInfo.addSecurityLevel( security::DIA_UID_SECURITY_LEVEL_UNIT_TEST );
   myTestAccessInfo.addSecurityLevel( security::DIA_UID_SECURITY_LEVEL_UNIT_TEST ); // check double adding
   EXPECT_EQ( true, myTestAccessInfo.checkSecurityLevels( securityLevels ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successfull execution of getter and setter functions
///
/// Expected result:
///    successfully set and get member values
TEST_F( UTServiceAccessInfo, getterSetterSuccess )
{
   auto myTestAccessInfo = ServiceAccessInfo( 0x10U, 0U, 0U, 1U, { 0x01U, 0x60U }, { 5U, 6U }, 1U, 100U );

   myTestAccessInfo.setServiceID( 0x01U );
   EXPECT_EQ( 0x01U, myTestAccessInfo.getServiceID() );

   myTestAccessInfo.setSubFunctionID( 0x02U );
   EXPECT_EQ( 0x02U, myTestAccessInfo.getSubFunctionID() );

   myTestAccessInfo.setSubDIDSize( 0x03U );
   EXPECT_EQ( 0x03U, myTestAccessInfo.getSubDIDSize() );

   myTestAccessInfo.setRunLevel( 0x04U );
   EXPECT_EQ( 0x04U, myTestAccessInfo.getRunLevel() );
   EXPECT_EQ( true, myTestAccessInfo.checkRunLevel( 0x04 ) );

   myTestAccessInfo.setSupportMode( 0x05U );
   EXPECT_EQ( 0x05U, myTestAccessInfo.getSupportMode() );

   myTestAccessInfo.setMinBytes( 0x06U );
   EXPECT_EQ( 0x06U, myTestAccessInfo.getMinBytes() );
   EXPECT_EQ( 0U, myTestAccessInfo.getMinRespBytes() );

   EXPECT_EQ( 0U, myTestAccessInfo.getMinBytes( 3U ) );
   EXPECT_EQ( 0U, myTestAccessInfo.getMinRespBytes( 3U ) );

   // request non-configured values
   EXPECT_EQ( 0U, myTestAccessInfo.getMinBytes( 120U ) );
   EXPECT_EQ( 0U, myTestAccessInfo.getMinRespBytes( 120U ) );
   EXPECT_EQ( std::numeric_limits<uint32_t>::max(), myTestAccessInfo.getMaxBytes( 120U ) );

   EXPECT_TRUE( myTestAccessInfo.getSecurityAccessConfigured() );

   myTestAccessInfo.setMaxBytes( 0x07U );
   EXPECT_EQ( 0x07U, myTestAccessInfo.getMaxBytes() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceAccessInfo, getSecurityAccessConfigured_emptySecLevelVector_returnsFalse )
{
   // create object with empty secLevels vector
   auto myTestAccessInfo = ServiceAccessInfo( 0x10U, 0U, 0U, 1U, { 0x01U, 0x60U }, {}, 1U, 100U );

   EXPECT_FALSE( myTestAccessInfo.getSecurityAccessConfigured() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceAccessInfo, getSecurityAccessConfigured_invalidSecLevelVectorElement_returnsFalse )
{
   // create object with empty secLevels vector
   auto myTestAccessInfo = ServiceAccessInfo( 0x10U, 0U, 0U, 1U, { 0x01U, 0x60U }, { 0U }, 1U, 100U );

   EXPECT_FALSE( myTestAccessInfo.getSecurityAccessConfigured() );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
