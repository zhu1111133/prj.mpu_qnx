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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_SHA1.h"
#include <gtest/gtest.h>

#include <limits.h>
#include <fstream>
#include <iostream>

using namespace ::testing;

namespace dia {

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
   int                  m_rc = DIA_SUCCESS;
};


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
   tDiaResult m_rc = DIA_SUCCESS;
   SHA1       testObj;


   m_rc = testObj.init();
   EXPECT_EQ( DIA_SUCCESS, m_rc );

   m_rc = testObj.update( (uint8_t const*) m_input1.c_str(), static_cast<uint32_t>( m_input1.size() ) );
   EXPECT_EQ( DIA_SUCCESS, m_rc );

   m_rc = testObj.finish( m_resHash );
   EXPECT_EQ( DIA_SUCCESS, m_rc );

   EXPECT_EQ( m_hash1, m_resHash );
}


TEST_F( UTSHA1, Test_Stepwise_2 )
{
   tDiaResult m_rc = DIA_SUCCESS;
   SHA1       testObj;


   m_rc = testObj.init();
   EXPECT_EQ( DIA_SUCCESS, m_rc );

   m_rc = testObj.update( (uint8_t const*) m_input2.c_str(), static_cast<uint32_t>( m_input2.size() ) );
   EXPECT_EQ( DIA_SUCCESS, m_rc );

   m_rc = testObj.finish( m_resHash );
   EXPECT_EQ( DIA_SUCCESS, m_rc );

   EXPECT_EQ( m_hash2, m_resHash );
}

TEST_F( UTSHA1, Test_Stepwise_3_20000 )
{
   tDiaResult m_rc = DIA_SUCCESS;
   SHA1       testObj;


   m_rc = testObj.init();
   EXPECT_EQ( DIA_SUCCESS, m_rc );

   for( int i = 0; i < 20000; ++i )
   {
      m_rc = testObj.update( (uint8_t const*) m_input3.c_str(), static_cast<uint32_t>( m_input3.size() ) );
      EXPECT_EQ( DIA_SUCCESS, m_rc );
   }

   m_rc = testObj.finish( m_resHash );
   EXPECT_EQ( DIA_SUCCESS, m_rc );

   EXPECT_EQ( m_hash3, m_resHash );
}

TEST_F( UTSHA1, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   tDiaResult m_rc = DIA_SUCCESS;
   SHA1       testObj;

   m_rc = testObj.init();
   EXPECT_EQ( DIA_SUCCESS, m_rc );

   m_rc = testObj.update( (uint8_t const*) m_input3.c_str(), 0U );
   EXPECT_EQ( DIA_FAILED, m_rc );

   m_rc = testObj.update( (uint8_t const*) m_input3.c_str(), 64U );
   EXPECT_EQ( DIA_SUCCESS, m_rc );

   m_rc = SHA1::generateHash( (uint8_t const*) m_input1.c_str(), 0U, m_resHash );
   EXPECT_EQ( DIA_FAILED, m_rc );
}

TEST_F( UTSHA1, Test_AllInOne_1 )
{
   tDiaResult m_rc = DIA_SUCCESS;

   m_rc = SHA1::generateHash( (uint8_t const*) m_input1.c_str(), static_cast<uint32_t>( m_input1.size() ), m_resHash );
   EXPECT_EQ( DIA_SUCCESS, m_rc );
   EXPECT_EQ( m_hash1, m_resHash );
}

TEST_F( UTSHA1, Test_AllInOne_2 )
{
   tDiaResult m_rc = DIA_SUCCESS;

   m_rc = SHA1::generateHash( (uint8_t const*) m_input2.c_str(), static_cast<uint32_t>( m_input2.size() ), m_resHash );
   EXPECT_EQ( DIA_SUCCESS, m_rc );
   EXPECT_EQ( m_hash2, m_resHash );
}

}
