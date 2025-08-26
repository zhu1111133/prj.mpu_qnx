/*!
 * \file
 *
 * \brief      unit test for DoIP_ServerCfg.h
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project includes
#include "dia_UTbasicSetup.h"
#include "DoIP_ServerCfg.h"

// 3rd party includes
#include "gtest/gtest.h"

using ::testing::Return;

namespace dia {

namespace doip {

class DoIp_ServerCfg_UT
   : public ::testing::Test,
     public BasicSetup
{
protected:
   void SetUp() override
   {
      BasicSetup::init();
   }

   void TearDown() override
   {
      BasicSetup::deinit();
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify the functionality of the hexToBin when hexNibble is between 'a' to 'f'
///
/// Expected result:
///    return correct binary value
TEST_F( DoIp_ServerCfg_UT, hexToBin_hexNibble_between_a_to_f )
{
   char    hexNibble     = 'b';
   uint8_t expectedValue = 11U;

   EXPECT_EQ( expectedValue, DoIP_ConfigType::hexToBin( hexNibble ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify the functionality of the hexToBin when hexNibble is not in range
///
/// Expected result:
///    return 0
TEST_F( DoIp_ServerCfg_UT, hexToBin_hexNibble_not_in_range )
{
   char    hexNibble     = '@';
   uint8_t expectedValue = 0U;

   EXPECT_EQ( expectedValue, DoIP_ConfigType::hexToBin( hexNibble ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify the functionality of the bcd2byte when bcdNibble is not in range
///
/// Expected result:
///    display error message and return 0
TEST_F( DoIp_ServerCfg_UT, bcd2byte_Nibble_not_in_range )
{
   char            highNibble    = 'a';
   char            lowNibble     = '2';
   uint8_t         expectedValue = 0U;
   DoIP_ConfigType doIPConfigType( m_localCfg );

   EXPECT_EQ( expectedValue, doIPConfigType.bcd2byte( highNibble, lowNibble ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( DoIp_ServerCfg_UT, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   DoIP_ConfigType doIPConfigType( m_localCfg );

   doIPConfigType.m_testers[1U] = m_testerCfgsMap[m_testerAddress];
   doIPConfigType.bIsEIDValid();
   doIPConfigType.vTrace();
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for static inline uint8_t hexToBin( char hexNibble )
// for the case that hexNibble is between 'A' to 'F'
TEST_F( DoIp_ServerCfg_UT, hexToBin_hexNibble_between_A_to_F )
{
   char    hexNibble { 'C' };
   uint8_t expectedValue { 12U };

   EXPECT_EQ( expectedValue, DoIP_ConfigType::hexToBin( hexNibble ) );
}
// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of bool bIsGIDValid() const
TEST_F( DoIp_ServerCfg_UT, bIsGIDValid )
{
   DoIP_ConfigType doIPConfigType( m_localCfg );

   EXPECT_FALSE( doIPConfigType.bIsGIDValid() );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of uint8_t u8VehicleIdentification_GetGIDVINStatusByte() const
// for the case that bIsVINValid() returns false and bIsGIDValid() returns false
TEST_F( DoIp_ServerCfg_UT, u8VehicleIdentification_GetGIDVINStatusByte_bIsVINValid_false_bIsGIDValid_false )
{
   DoIP_ConfigType doIPConfigType( m_localCfg );

   EXPECT_EQ( DOIP_VIN_GID_NOT_SYNCHRONIZED, doIPConfigType.u8VehicleIdentification_GetGIDVINStatusByte() );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of uint8_t u8VehicleIdentification_GetFurtherActionByte( void ) const
// for the case that oTesters contains at least one element.
// The expected result is DOIP_ROUTEACTIVE_NO_FURTHER_ACTION because oRouteActCfg is not valid.
TEST_F( DoIp_ServerCfg_UT, u8VehicleIdentification_GetFurtherActionByte_oTesters_contains_at_least_one_element )
{
   DoIP_ConfigType doIPConfigType( m_localCfg );

   doIPConfigType.m_testers[1U] = m_testerCfgsMap[m_testerAddress];
   EXPECT_EQ( DOIP_ROUTEACTIVE_NO_FURTHER_ACTION, doIPConfigType.u8VehicleIdentification_GetFurtherActionByte() );
}

// This test is for coverage of uint8_t u8VehicleIdentification_GetFurtherActionByte( void ) const
// for the case that oTesters contains at least one element.
// The expected result is DOIP_ROUTENOTACTIVE_INIT_CENTRAL_SECURITY because oRouteActCfg is configured with DOIP_CENTRAL_SECURITY_ID
TEST_F( DoIp_ServerCfg_UT, u8VehicleIdentification_GetFurtherActionByte_oTesters_contains_at_least_one_element_oRouteActCfg_is_configured_with_DOIP_CENTRAL_SECURITY_ID )
{
   DoIP_ConfigType doIPConfigType( m_localCfg );

   doIPConfigType.m_testers[1U]                                        = DoIP_TesterCfg();
   doIPConfigType.m_testers[1U].oRouteActCfg[DOIP_CENTRAL_SECURITY_ID] = DoIP_RoutingActivationCfg();
   EXPECT_EQ( DOIP_ROUTENOTACTIVE_INIT_CENTRAL_SECURITY, doIPConfigType.u8VehicleIdentification_GetFurtherActionByte() );
}

} // namespace doip

} // namespace dia
