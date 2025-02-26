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
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "mock/mock_types.h"
#include "gtest/gtest.h"


#include "ut_basicSetup.h"
#include "DoIP_ServerCfg.h"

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

   doIPConfigType.oTesters[1] = m_testerCfgsMap[m_testerAddress];
   doIPConfigType.bIsEIDValid();
   doIPConfigType.vTrace();
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace doip

} // namespace dia
