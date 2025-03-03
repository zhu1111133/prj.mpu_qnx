/*!
 * \file
 *
 * \brief      UT SHA1 argorithm
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "dia_SHA1.h"
#include <gtest/gtest.h>

#include <limits.h>
#include <fstream>
#include <iostream>

using namespace ::testing;

namespace dia {

class SHA1Adapter
   : public SHA1
{
public:
   void set_m_total_bytes_Lo( uint32_t const f_value )
   {
      m_total_bytes_Lo = f_value;
   }

   void set_m_total_bytes_Hi( uint32_t const f_value )
   {
      m_total_bytes_Hi = f_value;
   }

   uint32_t get_m_total_bytes_Lo() const
   {
      return m_total_bytes_Lo;
   }

   uint32_t get_m_total_bytes_Hi() const
   {
      return m_total_bytes_Hi;
   }
};

//-----------------------------------------------------------------------------

class UTSHA1
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:

   std::string          m_input1;
   std::string          m_input2;
   std::string          m_input3;
   std::vector<uint8_t> m_hash1;
   std::vector<uint8_t> m_hash2;
   std::vector<uint8_t> m_hash3;
   std::vector<uint8_t> m_resHash;
};

//-----------------------------------------------------------------------------

void UTSHA1::SetUp()
{
   DIA_TR_INF( "UTSHA1::SetUp" );
   // FIPS-180-1 Test Vectors
   m_input1 = "abc";
   m_hash1  = { 0xA9, 0x99, 0x3E, 0x36, 0x47, 0x06, 0x81, 0x6A, 0xBA, 0x3E, 0x25, 0x71, 0x78, 0x50, 0xC2, 0x6C, 0x9C, 0xD0, 0xD8, 0x9D };

   m_input2 = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
   m_hash2  = { 0x84, 0x98, 0x3E, 0x44, 0x1C, 0x3B, 0xD2, 0x6E, 0xBA, 0xAE, 0x4A, 0xA1, 0xF9, 0x51, 0x29, 0xE5, 0xE5, 0x46, 0x70, 0xF1 };
   m_input3 = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
   // 1 mio a's -> 50 a's loop 20000 times
   m_hash3 = { 0x34, 0xAA, 0x97, 0x3C, 0xD4, 0xC4, 0xDA, 0xA4, 0xF6, 0x1E, 0xEB, 0x2B, 0xDB, 0xAD, 0x27, 0x31, 0x65, 0x34, 0x01, 0x6F };

   m_resHash.clear();
}

//-----------------------------------------------------------------------------

void UTSHA1::TearDown()
{
   DIA_TR_INF( "UTSHA1::TearDown" );
}

//-----------------------------------------------------------------------------
//  Test implementation
//-----------------------------------------------------------------------------

TEST_F( UTSHA1, Test_Stepwise_1 )
{
   SHA1 testObj;

   testObj.init();

   auto retValue = testObj.update( (uint8_t const*) m_input1.c_str(), static_cast<uint32_t>( m_input1.size() ) );

   EXPECT_EQ( DIA_SUCCESS, retValue );

   retValue = testObj.finish( m_resHash );
   EXPECT_EQ( DIA_SUCCESS, retValue );

   EXPECT_EQ( m_hash1, m_resHash );
}

//-----------------------------------------------------------------------------

TEST_F( UTSHA1, Test_Stepwise_2 )
{
   SHA1 testObj;

   testObj.init();

   auto retValue = testObj.update( (uint8_t const*) m_input2.c_str(), static_cast<uint32_t>( m_input2.size() ) );

   EXPECT_EQ( DIA_SUCCESS, retValue );

   retValue = testObj.finish( m_resHash );
   EXPECT_EQ( DIA_SUCCESS, retValue );

   EXPECT_EQ( m_hash2, m_resHash );
}

//-----------------------------------------------------------------------------

TEST_F( UTSHA1, Test_Stepwise_3_20000 )
{
   tDiaResult retValue { DIA_SUCCESS };
   SHA1       testObj;

   testObj.init();

   for( int i = 0; i < 20000; ++i )
   {
      retValue = testObj.update( (uint8_t const*) m_input3.c_str(), static_cast<uint32_t>( m_input3.size() ) );
      EXPECT_EQ( DIA_SUCCESS, retValue );
   }

   retValue = testObj.finish( m_resHash );
   EXPECT_EQ( DIA_SUCCESS, retValue );

   EXPECT_EQ( m_hash3, m_resHash );
}

//-----------------------------------------------------------------------------

TEST_F( UTSHA1, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   SHA1 testObj;

   testObj.init();

   auto retValue = testObj.update( (uint8_t const*) m_input3.c_str(), 0U );

   EXPECT_EQ( DIA_FAILED, retValue );

   retValue = testObj.update( (uint8_t const*) m_input3.c_str(), 64U );
   EXPECT_EQ( DIA_SUCCESS, retValue );

   retValue = SHA1::generateHash( (uint8_t const*) m_input1.c_str(), 0U, m_resHash );
   EXPECT_EQ( DIA_FAILED, retValue );
}

//-----------------------------------------------------------------------------

TEST_F( UTSHA1, Test_AllInOne_1 )
{
   tDiaResult retValue { DIA_SUCCESS };

   retValue = SHA1::generateHash( (uint8_t const*) m_input1.c_str(), static_cast<uint32_t>( m_input1.size() ), m_resHash );
   EXPECT_EQ( DIA_SUCCESS, retValue );
   EXPECT_EQ( m_hash1, m_resHash );
}

//-----------------------------------------------------------------------------

TEST_F( UTSHA1, Test_AllInOne_2 )
{
   tDiaResult retValue { DIA_SUCCESS };

   retValue = SHA1::generateHash( (uint8_t const*) m_input2.c_str(), static_cast<uint32_t>( m_input2.size() ), m_resHash );
   EXPECT_EQ( DIA_SUCCESS, retValue );
   EXPECT_EQ( m_hash2, m_resHash );
}

//-----------------------------------------------------------------------------

// this test is to cover the update(std::vector<uint8_t> const& data) method
TEST_F( UTSHA1, test_update )
{
   SHA1 testObj;

   testObj.init();

   std::vector<uint8_t> data { 0x61U, 0x62U, 0x63U };

   auto retValue = testObj.update( data );

   EXPECT_EQ( DIA_SUCCESS, retValue );

   retValue = testObj.finish( m_resHash );
   EXPECT_EQ( DIA_SUCCESS, retValue );

   EXPECT_EQ( m_hash1, m_resHash );
}

// In this test case, an instance of the SHA1 class is created and initialized with a total number of 2^32 - 1 bytes.
// Then the update function is called with 1000 bytes of data.
// Since the total number of bytes processed so far is 23^2 - 1 and the length of the new data is 1000 bytes, the condition if( m_total_bytes_Lo < data_len ) is met
// and the total number of bytes processed so far is correctly updated. Finally, it is checked whether the hash was successfully updated.
TEST_F( UTSHA1, test_update_2 )
{
   tDiaResult retValue { DIA_SUCCESS };

   SHA1Adapter testObject;
   uint8_t     data[1000U] {};              // Data with a length of 1000 bytes
   uint32_t    data_len { 1000U };
   uint32_t    total_bytes { 0xFFFFFFFFU }; // Total number of bytes processed so far is 2^32 - 1

   // Set the total number of bytes processed so far to 2^32 - 1
   testObject.set_m_total_bytes_Lo( total_bytes );
   testObject.set_m_total_bytes_Hi( 0U );

   auto result = testObject.update( data, data_len );

   ASSERT_EQ( 1U, testObject.get_m_total_bytes_Hi() );

   // Check if the hash was successfully updated
   ASSERT_EQ( retValue, result );
}

} // namespace dia
