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
 * \copyright  (c) 2015-2019 Robert Bosch GmbH. All rights reserved.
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
   ServiceAccessInfo myTestAccessInfo = ServiceAccessInfo( 0x10, 0, 0, 1, { 0x01, 0x60 }, { 5, 6 }, 1, 100 );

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
   uint32_t                                          minLength { 1u };
   uint32_t                                          maxLength { 100u };
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> length { { 0u, { minLength, maxLength } } };

   ServiceAccessInfo myTestAccessInfo1 = ServiceAccessInfo( 0x10, 0, 0, 1, { 0x01, 0x60 }, { 5, 6 }, minLength, maxLength );

   EXPECT_NE( nullptr, &myTestAccessInfo1 );

   EXPECT_EQ( minLength, myTestAccessInfo1.getMinBytes() );
   EXPECT_EQ( maxLength, myTestAccessInfo1.getMaxBytes() );

   ServiceAccessInfo myTestAccessInfo2 = ServiceAccessInfo( 0x10, 0, { 0x01, 0x60 }, { 5, 6 }, minLength, maxLength );

   EXPECT_NE( nullptr, &myTestAccessInfo2 );

   EXPECT_EQ( minLength, myTestAccessInfo2.getMinBytes() );
   EXPECT_EQ( maxLength, myTestAccessInfo2.getMaxBytes() );

   ServiceAccessInfo myTestAccessInfo3 = ServiceAccessInfo( 0x10, 0, { 0x01, 0x60 }, { 5, 6 }, length );

   EXPECT_NE( nullptr, &myTestAccessInfo3 );

   EXPECT_EQ( minLength, myTestAccessInfo3.getMinBytes() );
   EXPECT_EQ( maxLength, myTestAccessInfo3.getMaxBytes() );

   ServiceAccessInfo myTestAccessInfo4 = ServiceAccessInfo( 0x10, 0, 0, 1, { 0x01, 0x60 }, { 5, 6 }, length );

   EXPECT_NE( nullptr, &myTestAccessInfo4 );

   EXPECT_EQ( minLength, myTestAccessInfo4.getMinBytes() );
   EXPECT_EQ( maxLength, myTestAccessInfo4.getMaxBytes() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successfull execution of setSessions
///
/// Expected result:
///    Sessions are set
TEST_F( UTServiceAccessInfo, setSessionsSuccess )
{
   ServiceAccessInfo myTestAccessInfo = ServiceAccessInfo( 0x10, 0, 0, 1, { 0x01, 0x60 }, { 5, 6 }, 1, 100 );

   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01 ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60 ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( 0x02 ) );

   myTestAccessInfo.setSessions( { 0x01, 0x02, 0x60 } );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01 ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60 ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x02 ) );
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
   ServiceAccessInfo          myTestAccessInfo = ServiceAccessInfo( 0x10, 0, 0, 1, { 0x01, 0x60 }, { 5, 6 }, 1, 100 );

   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01 ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60 ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( 0x02 ) );

   myTestAccessInfo.setSessions( myTestsessions );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01 ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60 ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( 0x02 ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that setSessions fails when Session is invalid
///
/// Expected result:
///    No change of the sessions
TEST_F( UTServiceAccessInfo, setSessionsInvalidSession )
{
   ServiceAccessInfo myTestAccessInfo = ServiceAccessInfo( 0x10, 0, 0, 1, { 0x01, 0x60 }, { 5, 6 }, 1, 100 );

   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01 ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60 ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( defsUds::DIA_C_U8_UDS_SESSION_INVALID ) );

   myTestAccessInfo.setSessions( { defsUds::DIA_C_U8_UDS_SESSION_INVALID } );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01 ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60 ) );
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
   ServiceAccessInfo myTestAccessInfo = ServiceAccessInfo( 0x10, 0, 0, 1, { 0x01, 0x60 }, { 5, 6 }, 1, 100 );

   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01 ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60 ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( 0x02 ) );

   myTestAccessInfo.addSession( { 0x02 } );
   myTestAccessInfo.addSession( { 0x02 } );  // check double adding
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01 ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60 ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x02 ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that addSession fails when session is invalid
///
/// Expected result:
///    Session was succesfully added
TEST_F( UTServiceAccessInfo, addSessionInvalidSession )
{
   ServiceAccessInfo myTestAccessInfo = ServiceAccessInfo( 0x10, 0, 0, 1, { 0x01, 0x60 }, { 5, 6 }, 1, 100 );

   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01 ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60 ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( 0x00 ) );

   myTestAccessInfo.addSession( { 0x00 } );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x01 ) );
   EXPECT_EQ( true, myTestAccessInfo.checkSession( 0x60 ) );
   EXPECT_EQ( false, myTestAccessInfo.checkSession( 0x00 ) );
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

   ServiceAccessInfo myTestAccessInfo = ServiceAccessInfo( 0x10, 0, 0, 1, { 0x01, 0x60 }, { 5, 6 }, 1, 100 );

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

   ServiceAccessInfo myTestAccessInfo = ServiceAccessInfo( 0x10, 0, 0, 1, { 0x01, 0x60 }, { 5, 6 }, 1, 100 );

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
   ServiceAccessInfo myTestAccessInfo = ServiceAccessInfo( 0x10, 0, 0, 1, { 0x01, 0x60 }, { 5, 6 }, 1, 100 );

   myTestAccessInfo.setServiceID( 0x01 );
   EXPECT_EQ( 0x01, myTestAccessInfo.getServiceID() );

   myTestAccessInfo.setSubFunctionID( 0x02 );
   EXPECT_EQ( 0x02, myTestAccessInfo.getSubFunctionID() );

   myTestAccessInfo.setSubDIDSize( 0x03 );
   EXPECT_EQ( 0x03, myTestAccessInfo.getSubDIDSize() );

   myTestAccessInfo.setRunLevel( 0x04 );
   EXPECT_EQ( 0x04, myTestAccessInfo.getRunLevel() );
   EXPECT_EQ( true, myTestAccessInfo.checkRunLevel( 0x04 ) );

   myTestAccessInfo.setSupportMode( 0x05 );
   EXPECT_EQ( 0x05, myTestAccessInfo.getSupportMode() );

   myTestAccessInfo.setMinBytes( 0x06 );
   EXPECT_EQ( 0x06, myTestAccessInfo.getMinBytes() );

   myTestAccessInfo.setMaxBytes( 0x07 );
   EXPECT_EQ( 0x07, myTestAccessInfo.getMaxBytes() );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
