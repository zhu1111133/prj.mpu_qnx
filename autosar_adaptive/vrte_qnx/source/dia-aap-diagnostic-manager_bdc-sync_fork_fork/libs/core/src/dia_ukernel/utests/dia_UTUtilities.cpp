/*!
 * \file
 *
 * \brief      UT Utilities Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_utilities.h>
#include <dia_APIPosix.h>
#include <dia_MockAPIPosix.h>
#include <dia_MockFactory.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers
#include <array>
#include <chrono>
#include <thread>
#include <time.h>


using ::testing::ContainerEq;

namespace dia {

namespace ukernel {

namespace utils {

class UTUtilities
   : public ::testing::Test
{
public:

   int                   m_nOfCalls;
   std::vector<uint32_t> m_remainingTimes;

   int fakeMultipleNanosleepCalls( const struct timespec* /*f_req*/, struct timespec* f_rem )
   {
      int ret { 0 };

      f_rem->tv_sec  = 0;
      f_rem->tv_nsec = m_remainingTimes.at( m_nOfCalls );
      ( f_rem->tv_nsec == 0 ) ? ( ret = 0 ) : ( ret = -1 );

      ++m_nOfCalls;

      return ret;
   }

   int fakeMultipleClockNanosleepCalls( clockid_t f_clock_id, int f_flags, const struct timespec* f_req_p, struct timespec* f_rem_p )
   {
      (void) f_clock_id;
      (void) f_flags;
      (void) f_req_p;

      int ret { 0 };

      if( nullptr != f_rem_p )
      {
         f_rem_p->tv_sec  = 0;
         f_rem_p->tv_nsec = m_remainingTimes.at( m_nOfCalls );

         if( 0 != f_rem_p->tv_nsec )
         {
            ret = -1;
         }

         ++m_nOfCalls;
      }

      return ret;
   }

protected:

   ukernel::MockAPIPosix* m_posixApi_p { nullptr };

   void SetUp() override
   {
      m_posixApi_p = new ukernel::MockAPIPosix();
      ASSERT_NE( nullptr, m_posixApi_p );
      m_nOfCalls = 0;
   };

   void TearDown() override
   {
      ukernel::MockAPIPosix::deleteInstance();
   };
};

// ----------------------------------------------------------------------------------------------------------------- //
/// Description:
///    test if the clock_nanosleep function is called
///
/// Expected result:
///    clock_nanosleep has to be called once

TEST_F( UTUtilities, testUSleepSimpleCall )
{
   ukernel::MockAPIPosix::setInstance( m_posixApi_p );
   EXPECT_CALL( *m_posixApi_p, clock_nanosleep( An<clockid_t>(), An<int>(), An<const struct timespec*>(), An<struct timespec*>() ) ).Times( 1 );
   ukernel::utils::usleep( 100000U );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    test if the clock_nanosleep function is called the second time if a remaining time exists
///
/// Expected result:
///    clock_nanosleep has to be called a second time with the remaining time from the first call.
///    Expect call catches the clock_nanosleep call and invokes the fakeMultipleClockNanosleepCalls function which
///    simulates the behaviour of the real clock_nanosleep function for the case that it was interrupted.

TEST_F( UTUtilities, testUSleepCallWithRemainingTime )
{
   m_remainingTimes = { ( 100U * 1000U ), ( 10U * 1000U ), 0U };

   ukernel::MockAPIPosix::setInstance( m_posixApi_p );
   {
      InSequence s;
      EXPECT_CALL( *m_posixApi_p, clock_nanosleep( An<clockid_t>(), An<int>(), An<const struct timespec*>(), An<struct timespec*>() ) ).WillOnce( Invoke( this, &UTUtilities::fakeMultipleClockNanosleepCalls ) );
      EXPECT_CALL( *m_posixApi_p, clock_nanosleep( CLOCK_MONOTONIC, 0, Field( &timespec::tv_nsec, 100000 ), _ ) ).WillOnce( Invoke( this, &UTUtilities::fakeMultipleClockNanosleepCalls ) );
      EXPECT_CALL( *m_posixApi_p, clock_nanosleep( CLOCK_MONOTONIC, 0, Field( &timespec::tv_nsec, 10000 ), _ ) ).WillOnce( Invoke( this, &UTUtilities::fakeMultipleClockNanosleepCalls ) );
   }
   ukernel::utils::usleep( 100000U );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, test_U8_2_U16 )
{
   EXPECT_EQ( 0x00FF, U8_2_U16( 0x00, 0xFF ) );
   EXPECT_EQ( 0xFF00, U8_2_U16( 0xFF, 0x00 ) );
}

TEST_F( UTUtilities, test_U16_BYTE1 )
{
   EXPECT_EQ( 0xFF, U16_BYTE1( 0xFFAA ) );
   EXPECT_EQ( 0xAA, U16_BYTE1( 0xAAFF ) );
}

TEST_F( UTUtilities, test_U16_BYTE2 )
{
   EXPECT_EQ( 0xAA, U16_BYTE2( 0xFFAA ) );
   EXPECT_EQ( 0xFF, U16_BYTE2( 0xAAFF ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, bin2hexstr_OK )
{
   char          hexStr[100];
   uint8_t const byte0 = (uint8_t) ( rand() % 0x100 );
   uint8_t const byte1 = (uint8_t) ( rand() % 0x100 );
   uint8_t const byte2 = (uint8_t) ( rand() % 0x100 );

   std::vector<uint8_t> vec = { byte0, byte1, byte2 };

   snprintf( hexStr, sizeof( hexStr ), "%02x%02x%02x", byte0, byte1, byte2 );

   EXPECT_STREQ( hexStr, ( ukernel::utils::bin2hexstr( vec ) ).c_str() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, bin2hexstr_hexPrefix )
{
   char          hexStr[100];
   uint8_t const byte0 = (uint8_t) ( rand() % 0x100 );
   uint8_t const byte1 = (uint8_t) ( rand() % 0x100 );

   std::vector<uint8_t> vec = { byte0, byte1 };

   snprintf( hexStr, sizeof( hexStr ), "0x%02x%02x", byte0, byte1 );

   EXPECT_STREQ( hexStr, ( ukernel::utils::bin2hexstr( vec, true ) ).c_str() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, bin2hexstr_complementary_to_hexstr2bin )
{
   uint8_t const byte0 = (uint8_t) ( rand() % 0x100 );
   uint8_t const byte1 = (uint8_t) ( rand() % 0x100 );
   uint8_t const byte2 = (uint8_t) ( rand() % 0x100 );

   std::vector<uint8_t> vec = { byte0, byte1, byte2 };

   DIA_TR_INF( "byte0 == 0x%02X", byte0 );
   DIA_TR_INF( "byte1 == 0x%02X", byte1 );
   DIA_TR_INF( "byte2 == 0x%02X", byte2 );

   std::vector<uint8_t> vecConverted;

   ASSERT_EQ( DIA_SUCCESS, ukernel::utils::hexstr2bin( ukernel::utils::bin2hexstr( vec ), vecConverted ) ) <<
      "bin2hexstr is not complementary to hexstr2bin";
   ASSERT_EQ( vec.size(), vecConverted.size() );
   EXPECT_EQ( vec, vecConverted );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, hexstr2bin_capitalLetter )
{
   std::vector<uint8_t> vec = { 0xaa, 0xbb, 0xcc };
   std::vector<uint8_t> vecConverted;

   ASSERT_EQ( DIA_SUCCESS, ukernel::utils::hexstr2bin( "AABBCC", vecConverted ) );
   ASSERT_EQ( vec.size(), vecConverted.size() );
   EXPECT_EQ( vec, vecConverted );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, hexstr2bin_smallLetter )
{
   std::vector<uint8_t> vec = { 0xaa, 0xbb, 0xcc };
   std::vector<uint8_t> vecConverted;

   ASSERT_EQ( DIA_SUCCESS, ukernel::utils::hexstr2bin( "aabbcc", vecConverted ) );
   ASSERT_EQ( vec.size(), vecConverted.size() );
   EXPECT_EQ( vec, vecConverted );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, hexstr2bin_oddNumber )
{
   std::vector<uint8_t> vec = { 0xaa, 0xbb, 0xcc };
   std::vector<uint8_t> vecConverted;

   ASSERT_EQ( DIA_FAILED, ukernel::utils::hexstr2bin( "aabbc", vecConverted ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, bin2hexstr_char_OK )
{
   char hexStr[100];

   uint8_t const byte0 = (uint8_t) ( rand() % 0x100 );
   uint8_t const byte1 = (uint8_t) ( rand() % 0x100 );
   uint8_t const byte2 = (uint8_t) ( rand() % 0x100 );

   std::vector<uint8_t> vec = { byte0, byte1, byte2 };

   // copy vector to char array
   unsigned char* inputHex = new unsigned char[vec.size()];

   std::copy( vec.begin(), vec.end(), inputHex );

   // result we want to see
   snprintf( hexStr, sizeof( hexStr ), "%02x%02x%02x", byte0, byte1, byte2 );

   EXPECT_STREQ( hexStr, ( ukernel::utils::bin2hexstr( inputHex, 3 ) ).c_str() );

   delete []inputHex;
   inputHex = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, bin2hexstr_char_hexPrefix )
{
   char          hexStr[100];
   uint8_t const byte0 { (uint8_t) ( rand() % 0x100 ) };
   uint8_t const byte1 { (uint8_t) ( rand() % 0x100 ) };

   std::vector<uint8_t> vec = { byte0, byte1 };

   // copy vector to char array
   unsigned char* inputHex = new unsigned char[vec.size()];

   std::copy( vec.begin(), vec.end(), inputHex );

   snprintf( hexStr, sizeof( hexStr ), "0x%02x%02x", byte0, byte1 );

   EXPECT_STREQ( hexStr, ( ukernel::utils::bin2hexstr( inputHex, 2, true ) ).c_str() );

   delete []inputHex;
   inputHex = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, byte2hexstr_OK )
{
   char          hexStr[100];
   uint8_t const byte0 { (uint8_t) ( rand() % 0x100 ) };

   // result we want to see
   snprintf( hexStr, sizeof( hexStr ), "%02x", byte0 );

   EXPECT_STREQ( hexStr, ( ukernel::utils::byte2hexstr( byte0, false ) ).c_str() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, byte2hexstr_Prefix_OK )
{
   char          hexStr[100];
   uint8_t const byte0 { (uint8_t) ( rand() % 0x100 ) };

   // result we want to see
   snprintf( hexStr, sizeof( hexStr ), "0x%02x", byte0 );

   EXPECT_STREQ( hexStr, ( ukernel::utils::byte2hexstr( byte0, true ) ).c_str() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, byte2hexstr_NOK )
{
   char          hexStr[100];
   uint8_t const byte0 { (uint8_t) ( rand() % 0x100 ) };
   uint8_t       byte1 { (uint8_t) ( rand() % 0x100 ) };

   if( byte0 == byte1 )
   {
      ++byte1;
   }

   // result we want to see
   snprintf( hexStr, sizeof( hexStr ), "%02x", byte1 );

   EXPECT_STRNE( hexStr, ( ukernel::utils::byte2hexstr( byte0, false ) ).c_str() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, hexstr2byte_OK )
{
   std::string   hexStr { "0x23" };
   uint8_t const hexVal { 35U };

   EXPECT_EQ( hexVal, ukernel::utils::hexstr2byte( hexStr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, hexstr2byte_NOK )
{
   std::string   hexStr { "0x23" };
   uint8_t const hexVal { 42U };

   EXPECT_NE( hexVal, ukernel::utils::hexstr2byte( hexStr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, hexstr2word_OK )
{
   std::string    hexStr { "0x23" };
   uint16_t const hexVal { 35U };

   EXPECT_EQ( hexVal, ukernel::utils::hexstr2word( hexStr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, hexstr2word_NOK )
{
   std::string    hexStr { "0x23" };
   uint16_t const hexVal { 42U };

   EXPECT_NE( hexVal, ukernel::utils::hexstr2word( hexStr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, hexstr2word_WrongLength_NOK )
{
   std::string hexStr { "0xFFFFF" };

   EXPECT_EQ( 0U, ukernel::utils::hexstr2word( hexStr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, hexstr2bin_OK_1 )
{
   char          hexStr[100];
   uint8_t const byte0 { (uint8_t) ( rand() % 0x100 ) };
   uint8_t const byte1 { (uint8_t) ( rand() % 0x100 ) };

   uint8_t const binarySize { 2U };
   uint8_t       binaryOut[binarySize];

   DIA_TR_INF( "byte0 == 0x%02X", byte0 );
   DIA_TR_INF( "byte1 == 0x%02X", byte1 );

   // result we want to see
   snprintf( hexStr, sizeof( hexStr ), "%02x%02x", byte0, byte1 );
   std::cout << "hexStr == " << hexStr << std::endl;

   EXPECT_EQ( DIA_SUCCESS, ukernel::utils::hexstr2bin( hexStr, binaryOut, binarySize ) );
   EXPECT_EQ( byte0, binaryOut[0] );
   EXPECT_EQ( byte1, binaryOut[1] );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, hexstr2bin_OK_2 )
{
   char hexStr[] = { "AA\0" };

   uint8_t const binarySize { 2U };
   uint8_t       binaryOut[binarySize];

   EXPECT_EQ( DIA_FAILED, ukernel::utils::hexstr2bin( hexStr, binaryOut, binarySize ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, hexstr2bin_StrNullptr_NOK )
{
   char* hexStr { nullptr };

   uint8_t const binarySize { 1U };
   uint8_t       binaryOut[binarySize];

   EXPECT_EQ( DIA_FAILED, ukernel::utils::hexstr2bin( hexStr, binaryOut, binarySize ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, hexstr2bin_MismatchLengthStrBin_NOK )
{
   char          hexStr[100];
   uint8_t const byte0 { (uint8_t) ( rand() % 0x100 ) };
   uint8_t const byte1 { (uint8_t) ( rand() % 0x100 ) };
   uint8_t const byte2 { (uint8_t) ( rand() % 0x100 ) };

   uint8_t const binarySize { 2U };
   uint8_t       binaryOut[binarySize];

   DIA_TR_INF( "byte0 == 0x%02X", byte0 );
   DIA_TR_INF( "byte1 == 0x%02X", byte1 );
   DIA_TR_INF( "byte2 == 0x%02X", byte2 );

   // result we want to see
   snprintf( hexStr, sizeof( hexStr ), "%02x%02x%02x", byte0, byte1, byte2 );
   std::cout << "hexStr == " << hexStr << std::endl;

   EXPECT_EQ( DIA_FAILED, ukernel::utils::hexstr2bin( hexStr, binaryOut, binarySize ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, hexstr2bin_NotEvenString_NOK )
{
   char hexStr[] = { "a\0" };

   uint8_t const binarySize { 2U };
   uint8_t       binaryOut[binarySize];

   EXPECT_EQ( DIA_FAILED, ukernel::utils::hexstr2bin( hexStr, binaryOut, binarySize ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, getU16_OK )
{
   // reinterpret array of uint8 as uint16
   uint8_t inVal1[] = { 0U, 1U, 2U };
   uint8_t inVal2[] = { 0U, 2U };

   uint16_t const retVal1 { ukernel::utils::getU16( inVal1 ) };
   uint16_t const retVal2 { ukernel::utils::getU16( inVal2 ) };

   EXPECT_EQ( static_cast<uint16_t>( 1U ), retVal1 );
   EXPECT_EQ( static_cast<uint16_t>( 2U ), retVal2 );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, getU32_OK )
{
   // reinterpret array of uint8 as uint32
   uint8_t inVal1[] = { 0U, 0U, 0U, 1U };
   uint8_t inVal2[] = { 255U, 255U, 255U, 255U };

   uint32_t const retVal1 { ukernel::utils::getU32( inVal1 ) };
   uint32_t const retVal2 { ukernel::utils::getU32( inVal2 ) };

   EXPECT_EQ( static_cast<uint32_t>( 1U ), retVal1 );
   EXPECT_EQ( static_cast<uint32_t>( 4294967295U ), retVal2 );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, stopWatch )
{
   auto l_StopWatch = std::make_shared<ukernel::utils::StopWatch>( "TEST" );

   l_StopWatch->start();
   l_StopWatch->stop();
   EXPECT_LT( 0.0, l_StopWatch->getElapsedMs() );

   l_StopWatch->restart();
   l_StopWatch->stop();
}

// ----------------------------------------------------------------------------------------------------------------- //
/// Description:
///    isDecimal: positive and negative test
///
/// Expected result:
///    strings containing decimal number are correctly recognized
TEST_F( UTUtilities, isDecimal )
{
   EXPECT_FALSE( isDecimal( "" ) );
   EXPECT_FALSE( isDecimal( "123a" ) );
   EXPECT_TRUE( isDecimal( "123" ) );
}

// ----------------------------------------------------------------------------------------------------------------- //
/// Description:
///    isHex: positive and negative test
///
/// Expected result:
///    strings containing hexa-decimal number are correctly recognized
TEST_F( UTUtilities, isHex )
{
   EXPECT_FALSE( isHex( "" ) );
   EXPECT_FALSE( isHex( "g" ) );
   EXPECT_FALSE( isHex( "1x" ) );
   EXPECT_FALSE( isHex( "0x" ) );
   EXPECT_FALSE( isHex( "0X" ) );
   EXPECT_FALSE( isHex( "0Xg" ) );

   EXPECT_TRUE( isHex( "01abff" ) );
   EXPECT_TRUE( isHex( "0x01abff" ) );
   EXPECT_TRUE( isHex( "0X01abff" ) );
}

// ----------------------------------------------------------------------------------------------------------------- //
/// Description:
///    strToU64: positive and negative test
///
/// Expected result:
///    strings containing numbers are correctly recognized and converted
TEST_F( UTUtilities, strToU64 )
{
   uint64_t val { 0 };

   EXPECT_FALSE( strToU64( "", val ) );
   EXPECT_FALSE( strToU64( "123g", val ) );

   EXPECT_TRUE( strToU64( "1", val ) );
   EXPECT_EQ( 1u, val );
   EXPECT_TRUE( strToU64( "1ba", val ) );
   EXPECT_EQ( 0x1bau, val );
   EXPECT_TRUE( strToU64( "0x1baa", val ) );
   EXPECT_EQ( 0x1baau, val );
   EXPECT_TRUE( strToU64( "0X1baaff", val ) );
   EXPECT_EQ( 0x1baaffu, val );
}

/// Description:
///    test getUxx function
///
/// Expected result:
///    properly get big endian data from buffers
TEST_F( UTUtilities, getUxx )
{
   uint8_t buffer[8U] = { 0x12U, 0x34U, 0x56U, 0x78U, 0x9aU, 0xbcU, 0xdeU, 0xffU };

   EXPECT_EQ( 0U, getUxx( buffer, 0U ) ); // Only >0 and <=8 bytes are supported
   EXPECT_EQ( 0x12U, getUxx( buffer, 1U ) );
   EXPECT_EQ( 0x1234U, getUxx( buffer, 2U ) );
   EXPECT_EQ( 0x1234U, getU16( buffer ) );
   EXPECT_EQ( 0x123456U, getUxx( buffer, 3U ) );
   EXPECT_EQ( 0x12345678U, getUxx( buffer, 4U ) );
   EXPECT_EQ( 0x12345678U, getU32( buffer ) );
   EXPECT_EQ( 0x123456789abcdeffLLU, getUxx( buffer, 8U ) );
   EXPECT_EQ( 0U, getUxx( buffer, 9U ) ); // Only >0 and <=8 bytes are supported
}

/// Description:
///    test getUxx_LE function
///
/// Expected result:
///    properly get little endian data from buffers
TEST_F( UTUtilities, getUxx_LE )
{
   uint8_t buffer[8U] = { 0x12U, 0x34U, 0x56U, 0x78U, 0x9aU, 0xbcU, 0xdeU, 0xffU };

   EXPECT_EQ( 0U, getUxx_LE( buffer, 0U ) ); // Only >0 and <=8 bytes are supported
   EXPECT_EQ( 0x12U, getUxx_LE( buffer, 1U ) );
   EXPECT_EQ( 0x3412U, getUxx_LE( buffer, 2U ) );
   EXPECT_EQ( 0x3412U, getU16_LE( buffer ) );
   EXPECT_EQ( 0x563412U, getUxx_LE( buffer, 3U ) );
   EXPECT_EQ( 0x78563412U, getUxx_LE( buffer, 4U ) );
   EXPECT_EQ( 0x78563412U, getU32_LE( buffer ) );
   EXPECT_EQ( 0xffdebc9a78563412LLU, getUxx_LE( buffer, 8U ) );
   EXPECT_EQ( 0U, getUxx_LE( buffer, 9U ) ); // Only >0 and <=8 bytes are supported
}

/// Description:
///    test setUxx function
///
/// Expected result:
///    set the data correctly.
TEST_F( UTUtilities, setUxx )
{
   uint64_t               val      = 0xFFEEDDCCBBAA9988;
   uint8_t                numBytes = 1;
   std::array<uint8_t, 8> returnArray {};

   setUxx( val, numBytes, returnArray.data() );
   std::array<uint8_t, 8> expectedArray1 { { 0x88, 00, 00, 00, 00, 00, 00, 00 } };

   EXPECT_THAT( returnArray, ::testing::ContainerEq( expectedArray1 ) );
   numBytes    = 2;
   returnArray = {};
   setUxx( val, numBytes, returnArray.data() );
   std::array<uint8_t, 8> expectedArray2 { { 0x99, 0x88, 00, 00, 00, 00, 00, 00 } };

   EXPECT_THAT( returnArray, ::testing::ContainerEq( expectedArray2 ) );

   //make f_pReturnArray to be nullptr in order to reach the error path for the coverage
   setUxx( val, numBytes, nullptr );
}

/// Description:
///    test setUxx_LE function
///
/// Expected result:
///    set the data correctly.
TEST_F( UTUtilities, setUxx_LE )
{
   std::array<uint8_t, 8U> returnArray {};

   returnArray.fill( 0U );
   setUxx_LE( 0x12U, 1U, returnArray.data() );
   std::array<uint8_t, 8U> expectedArray1 { { 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U } };

   EXPECT_THAT( returnArray, ::testing::ContainerEq( expectedArray1 ) );

   returnArray.fill( 0U );
   setUxx_LE( 0x1234U, 2U, returnArray.data() );
   std::array<uint8_t, 8U> expectedArray2 { { 0x34U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U } };

   EXPECT_THAT( returnArray, ::testing::ContainerEq( expectedArray2 ) );

   returnArray.fill( 0U );
   setUxx_LE( 0x12345678U, 4U, returnArray.data() );
   std::array<uint8_t, 8U> expectedArray3 { { 0x78U, 0x56U, 0x34U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U } };

   EXPECT_THAT( returnArray, ::testing::ContainerEq( expectedArray3 ) );

   returnArray.fill( 0U );
   setUxx_LE( 0x123456789abcdefU, 4U, returnArray.data() );
   std::array<uint8_t, 8U> expectedArray4 { { 0xEFU, 0xCDU, 0xABU, 0x89U, 0x00U, 0x00U, 0x00U, 0x00U } };

   EXPECT_THAT( returnArray, ::testing::ContainerEq( expectedArray4 ) );

   returnArray.fill( 0U );
   setUxx_LE( 0x123456789abcdeffLL, 8U, returnArray.data() );
   std::array<uint8_t, 8U> expectedArray5 { { 0xffU, 0xdeU, 0xbcU, 0x9aU, 0x78U, 0x56U, 0x34U, 0x12U } };

   EXPECT_THAT( returnArray, ::testing::ContainerEq( expectedArray5 ) );

   returnArray.fill( 0U );
   setUxx_LE( 0x12U, 0U, returnArray.data() );
   std::array<uint8_t, 8U> expectedArrayEmpty { { 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U } };

   EXPECT_THAT( returnArray, ::testing::ContainerEq( expectedArrayEmpty ) );
   setUxx_LE( 0x12U, 9U, returnArray.data() );
   EXPECT_THAT( returnArray, ::testing::ContainerEq( expectedArrayEmpty ) );
}

/// Description:
///    test addUxx function
///
/// Expected result:
///    add the data correctly.
TEST_F( UTUtilities, addUxx )
{
   uint64_t             val      = 0xFFEEDDCCBBAA9988U;
   uint8_t              numBytes = 1U;
   std::vector<uint8_t> returnVector;
   std::vector<uint8_t> expectedVector1 { 0x88U };

   addUxx( val, numBytes, returnVector );
   EXPECT_THAT( returnVector, ::testing::ContainerEq( expectedVector1 ) );

   // set numBytes to be 0U in order to reach the error path for the coverage
   numBytes = 0U;
   addUxx( val, numBytes, returnVector );
}

/// Description:
///    test addUxx_LE function
///
/// Expected result:
///    set the data correctly.
TEST_F( UTUtilities, addUxx_LE )
{
   std::vector<uint8_t> returnVector {};

   returnVector.clear();
   addUxx_LE( 0x12U, 1U, returnVector );
   std::vector<uint8_t> expectedArray1 { { 0x12U } };

   EXPECT_THAT( returnVector, ::testing::ContainerEq( expectedArray1 ) );

   returnVector.clear();
   addUxx_LE( 0x1234U, 2U, returnVector );
   std::vector<uint8_t> expectedArray2 { { 0x34U, 0x12U } };

   EXPECT_THAT( returnVector, ::testing::ContainerEq( expectedArray2 ) );

   returnVector.clear();
   addUxx_LE( 0x12345678U, 4U, returnVector );
   std::vector<uint8_t> expectedArray3 { { 0x78U, 0x56U, 0x34U, 0x12U } };

   EXPECT_THAT( returnVector, ::testing::ContainerEq( expectedArray3 ) );

   returnVector.clear();
   addUxx_LE( 0x123456789abcdeffLLU, 8U, returnVector );
   std::vector<uint8_t> expectedArray4 { { 0xffU, 0xdeU, 0xbcU, 0x9aU, 0x78U, 0x56U, 0x34U, 0x12U } };

   EXPECT_THAT( returnVector, ::testing::ContainerEq( expectedArray4 ) );

   returnVector.clear();
   addUxx_LE( 0x12345678U, 4U, returnVector );
   EXPECT_THAT( returnVector, ::testing::ContainerEq( expectedArray3 ) );
   addUxx_LE( 0xABCDEF42U, 4U, returnVector );
   std::vector<uint8_t> expectedArray5 { { 0x78U, 0x56U, 0x34U, 0x12U, 0x42U, 0xEFU, 0xCDU, 0xABU } };

   EXPECT_THAT( returnVector, ::testing::ContainerEq( expectedArray5 ) );

   returnVector.clear();
   addUxx_LE( 0x12U, 0U, returnVector );
   std::vector<uint8_t> expectedArrayEmpty {};

   EXPECT_THAT( returnVector, ::testing::ContainerEq( expectedArrayEmpty ) );
   addUxx_LE( 0x12U, 9U, returnVector );
   EXPECT_THAT( returnVector, ::testing::ContainerEq( expectedArrayEmpty ) );
}

/// Description:
///    test function isElapsed without setting StartTime  .
///
/// Expected result:
///    return false
TEST_F( UTUtilities, isElapsed_StartTime_Not_Set )
{
   auto l_StopWatch = ukernel::utils::StopWatch( "TEST" );

   l_StopWatch.isElapsed();
}

/// Description:
///    test function isElapsed with setting StartTime.
///
/// Expected result:
///    return false when elapse time is less then Alarm Threshold, otherwise return true
TEST_F( UTUtilities, isElapsed_StartTime_Set )
{
   auto l_StopWatch = ukernel::utils::StopWatch( "TEST" );

   l_StopWatch.start();
   EXPECT_EQ( false, l_StopWatch.isElapsed() );
   std::this_thread::sleep_for( std::chrono::milliseconds( 2 ) );
   EXPECT_EQ( true, l_StopWatch.isElapsed() );
   l_StopWatch.stop();
}

#ifdef DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT
/// Description:
///    test function getValues  .
///
/// Expected result:
///    get correct values
TEST_F( UTUtilities, getValues )
{
   uint8_t                           l_rfService   = 1;
   uint32_t                          l_rfPeakValue = 1;;
   ukernel::utils::P2PeakMeasurement l_p2 {};

   l_p2.reset();
   l_p2.getValues( l_rfService, l_rfPeakValue );
   EXPECT_EQ( 0, l_rfService );
   EXPECT_EQ( 0, l_rfPeakValue );
}
#endif // DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTUtilities, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   auto        stopWatch = ukernel::utils::StopWatch( "TEST" );
   char const* text_p { "Test" };

   stopWatch.trace( text_p );
   stopWatch.start();
   stopWatch.trace( text_p );
}

/// Description:
///    Call ConvertTime() several times and write a
///    trace of the string.
///
/// Expected result:
///    No automatic check possible because the function
///    makes usage of the realtime clock and the result is
///    always different. Test is for coverage and manual
///    check of the traces.
TEST_F( UTUtilities, ConvertTime )
{
   DIA_TR_INF( "Timestamp = %s", ConvertTime().c_str() );
   std::this_thread::sleep_for( std::chrono::milliseconds( 400 ) );
   DIA_TR_INF( "Timestamp = %s", ConvertTime().c_str() );
   std::this_thread::sleep_for( std::chrono::milliseconds( 400 ) );
   DIA_TR_INF( "Timestamp = %s", ConvertTime().c_str() );
   std::this_thread::sleep_for( std::chrono::milliseconds( 400 ) );
   DIA_TR_INF( "Timestamp = %s", ConvertTime().c_str() );
}


/// Description:
///    test correct result of toString for different types.
///
/// Expected result:
///    Correct string-format for given input
TEST_F( UTUtilities, toString )
{
   EXPECT_EQ( std::string( "42" ), ukernel::utils::toString( uint8_t{ 42U } ) );
   EXPECT_EQ( std::string( "c" ), ukernel::utils::toString( int8_t{ 'c' } ) );
   EXPECT_EQ( std::string( "16" ), ukernel::utils::toString( uint16_t{ 16U } ) );
   EXPECT_EQ( std::string( "-16" ), ukernel::utils::toString( int16_t{ -16 } ) );
   EXPECT_EQ( std::string( "-500" ), ukernel::utils::toString( int32_t{ -500 } ) );
   EXPECT_EQ( std::string( "1337" ), ukernel::utils::toString( int32_t{ 1337U } ) );
   EXPECT_EQ( std::string( "00abff" ), ukernel::utils::toString( std::vector<uint8_t>{ 0x00U, 0xabU, 0xffU } ) );
}

/// Description:
///    test correct result of vector2string. Convert from string to vector and back to string.
///
/// Expected result:
///    Correct string-format for given input
TEST_F( UTUtilities, vector2string )
{
   std::string          testString { "12345" };
   std::vector<uint8_t> testStringVec { ukernel::utils::string2vector( testString ) };

   EXPECT_EQ( testString, ukernel::utils::vector2string( testStringVec ) );
}

/// Description:
///    test correct result of vector2string. Convert from string to vector and back to string.
///
/// Expected result:
///    Correct string-format for given input
TEST( Vector2String, vectorOfstrings2string )
{
   std::string              testString { "hi there" };
   std::vector<std::string> testStringVec { "hi", "there" };

   EXPECT_EQ( testString, ukernel::utils::vector2string( testStringVec ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST( String2Vector, CommandEmpty_ExpectEmptyArgv )
{
   std::string command { "" };

   std::vector<std::string> expectedArgv {};

   std::vector<std::string> arguments { utils::string2VectorOfStrings( command ) };

   EXPECT_EQ( expectedArgv, arguments );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST( String2Vector, CommandWithoutArgs_ExpectPathArgv )
{
   std::string command { "/this/is/a/command.py" };

   std::vector<std::string> expectedArgv { "/this/is/a/command.py" };

   std::vector<std::string> arguments { utils::string2VectorOfStrings( command ) };

   EXPECT_EQ( expectedArgv, arguments );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST( String2Vector, CommandWithOneArg_ExpectOneArg )
{
   std::string command { "command -OneArg" };

   std::vector<std::string> expectedArgv { "command", "-OneArg" };

   std::vector<std::string> arguments { utils::string2VectorOfStrings( command ) };

   EXPECT_EQ( expectedArgv, arguments );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST( String2Vector, CommandMultipleArgs_ExpectMultipleArgs )
{
   std::string command { "This is a 5 Arg Command" };

   std::vector<std::string> expectedArgv { "This", "is", "a", "5", "Arg", "Command" };

   std::vector<std::string> arguments { utils::string2VectorOfStrings( command ) };

   EXPECT_EQ( expectedArgv, arguments );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST( String2Vector, CommandSpecialCharacterArgs_ExpectCorrectArgs )
{
   std::string command { "(0mmanD << � // _ : }" };

   std::vector<std::string> expectedArgv { "(0mmanD", "<<", "�", "//", "_", ":", "}" };

   std::vector<std::string> arguments { utils::string2VectorOfStrings( command ) };

   EXPECT_EQ( expectedArgv, arguments );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST( String2Vector, CommandWithManySpacesArgs_ExpectCorrectArgs )
{
   std::string command { "        asd/.py/command.sh    ggg        assss:)/Q�$)($_ :     " };

   std::vector<std::string> expectedArgv { "asd/.py/command.sh", "ggg", "assss:)/Q�$)($_", ":" };

   std::vector<std::string> arguments { utils::string2VectorOfStrings( command ) };

   EXPECT_EQ( expectedArgv, arguments );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, strEqualCaseInsensitive_sameStrings )
{
   const std::string str1 { "hello" };
   const std::string str2 { "hello" };

   EXPECT_TRUE( strEqualCaseInsensitive( str1, str2 ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, strEqualCaseInsensitive_sameStringsDifferinCase )
{
   const std::string str1 { "HEllo" };
   const std::string str2 { "hello" };

   EXPECT_TRUE( strEqualCaseInsensitive( str1, str2 ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, strEqualCaseInsensitive_unequalStringSizes )
{
   const std::string str1 { "123" };
   const std::string str2 { "hello" };

   EXPECT_FALSE( strEqualCaseInsensitive( str1, str2 ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, strEqualCaseInsensitive_randomStrings )
{
   const std::string str1 { "123" };
   const std::string str2 { "abc" };

   EXPECT_FALSE( strEqualCaseInsensitive( str1, str2 ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, strEqualCaseInsensitive_compareStringObjects )
{
   EXPECT_TRUE( strEqualCaseInsensitive( std::string( "hi" ), std::string( "Hi" ) ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, test_clearPtrContainer )
{
   std::vector<int*> ptrContainer;

   ptrContainer.push_back( new int (1) );
   ptrContainer.push_back( new int (2) );
   ptrContainer.push_back( new int (3) );
   ptrContainer.push_back( new int (4) );
   ptrContainer.push_back( new int (5) );

   clearPtrContainer( ptrContainer );

   EXPECT_EQ( 0U, ptrContainer.size() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, test_appendContainer )
{
   std::vector<int> container1 { 1, 2, 3 };
   std::vector<int> container2 { 4, 5, 6 };

   appendContainer( container1, container2 );

   std::vector<int> expectedContainer { 1, 2, 3, 4, 5, 6 };

   EXPECT_EQ( expectedContainer, container1 );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTUtilities, test_PointerContainer )
{
   class MyClass
   {
public:
      MyClass( int f_value )
         : m_value( f_value )
      {
      }

      int getValue() const
      {
         return m_value;
      }

private:
      int m_value;
   };

   PointerContainer<std::vector<MyClass*>> container;

   container.add( new MyClass( 1 ) );
   container.add( new MyClass( 2 ) );
   container.add( new MyClass( 3 ) );

   ASSERT_EQ( 3U, container.mContainer.size() );

   EXPECT_EQ( 1, container.mContainer[0]->getValue() );
   EXPECT_EQ( 2, container.mContainer[1]->getValue() );
   EXPECT_EQ( 3, container.mContainer[2]->getValue() );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of P2PeakMeasurement::setP2Elapsed() for the case that m_bFirstElapsedTimeSet is true.
TEST_F( UTUtilities, P2PeakMeasurement_setP2Elapsed )
{
   ukernel::utils::P2PeakMeasurement myPeakMeasurement {};

   myPeakMeasurement.setP2Elapsed( 0U );
   myPeakMeasurement.setP2Elapsed( 0U );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of P2PeakMeasurement::setP2Elapsed()
TEST_F( UTUtilities, P2PeakMeasurement_setP2Elapsed2 )
{
   class P2PeakMeasurementAdapter
      : public ukernel::utils::P2PeakMeasurement
   {
public:
      P2PeakMeasurementAdapter()
         : ukernel::utils::P2PeakMeasurement()
      {
      }

      void stop()
      {
         m_StopWatch.stop();
      }

      double getElapsedMs()
      {
         return m_StopWatch.getElapsedMs();
      }

      void setPeakValue( uint32_t f_peakValue )
      {
         m_PeakValue = f_peakValue;
      }
   } myPeakMeasurement {};

   myPeakMeasurement.stop();

   myPeakMeasurement.setPeakValue( static_cast<uint32_t>( myPeakMeasurement.getElapsedMs() + 100.0 ) );
   myPeakMeasurement.setP2Elapsed( 0U );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is to cover string2vector() for the case that f_addNullTerminator is true
TEST_F( UTUtilities, string2vector_addNullTerminator )
{
   std::string str { "123" };

   std::vector<uint8_t> expectedVector { 0x31U, 0x32U, 0x33U, 0x00U };

   EXPECT_EQ( expectedVector, ukernel::utils::string2vector( str, true ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is to cover string2vector() for the case that f_data is empty
TEST_F( UTUtilities, string2vector_emptyString )
{
   std::string str {};

   std::vector<uint8_t> expectedVector {};

   EXPECT_EQ( expectedVector, ukernel::utils::string2vector( str ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is to cover string2vector() for the case that f_data is empty and f_addNullTerminator is true
TEST_F( UTUtilities, string2vector_emptyString_addNullTerminator )
{
   std::string str {};

   std::vector<uint8_t> expectedVector { 0x00U };

   EXPECT_EQ( expectedVector, ukernel::utils::string2vector( str, true ) );
}

} // namespace utils

} // namespace ukernel

} // namespace dia
